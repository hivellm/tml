TML_MODULE("compiler")

//! # Test Command Implementation
//!
//! Single entry point for `tml test`. Uses the coordinator-based test runner
//! with EXE subprocess execution. No legacy dependencies.

#include "cmd_test.hpp"

#include "cmd_test_args.hpp"
#include "common.hpp"
#include "log/log.hpp"
#include "testing/testing_coordinator.hpp"
#include "testing/testing_reporter.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace fs = std::filesystem;

namespace tml::cli {

// ============================================================================
// ANSI Color Support
// ============================================================================

static void enable_ansi_colors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

// Simple ANSI color wrapper
struct Colors {
    bool enabled;
    Colors(bool use_color) : enabled(use_color) {}
    const char* reset() const {
        return enabled ? "\033[0m" : "";
    }
    const char* bold() const {
        return enabled ? "\033[1m" : "";
    }
    const char* dim() const {
        return enabled ? "\033[2m" : "";
    }
    const char* red() const {
        return enabled ? "\033[31m" : "";
    }
    const char* green() const {
        return enabled ? "\033[32m" : "";
    }
    const char* yellow() const {
        return enabled ? "\033[33m" : "";
    }
    const char* cyan() const {
        return enabled ? "\033[36m" : "";
    }
};

// ============================================================================
// Test Command Entry Point
// ============================================================================

int run_test(int argc, char* argv[], bool verbose) {
    enable_ansi_colors();

    // The option table (cmd_test_args.cpp) is the single source of the parser
    // and the help text. Help and errors return here, before any logging
    // setup, discovery or cache access.
    std::vector<std::string> args;
    for (int i = 2; i < argc; ++i) {
        args.emplace_back(argv[i]);
    }
    TestArgsResult parsed = parse_test_args(args);
    if (parsed.show_help) {
        print_test_help(std::cout);
        return 0;
    }
    if (!parsed.error.empty()) {
        std::cerr << "error: " << parsed.error << "\n";
        return 1;
    }
    if (parsed.polonius) {
        CompilerOptions::polonius = true;
    }

    TestOptions opts = std::move(parsed.options);
    opts.verbose = opts.verbose || verbose;

    // Don't propagate verbose to compiler debug output
    tml::CompilerOptions::verbose = false;

    // Set coverage options
    tml::CompilerOptions::coverage = opts.coverage;
    if (!opts.coverage_output.empty()) {
        tml::CompilerOptions::coverage_output = opts.coverage_output;
    } else if (opts.coverage) {
        fs::path coverage_dir = fs::path("build") / "coverage";
        fs::create_directories(coverage_dir);
        tml::CompilerOptions::coverage_output = (coverage_dir / "coverage.html").string();
    }

    tml::CompilerOptions::coverage_source = opts.coverage_source;
    if (!opts.coverage_source_dir.empty()) {
        tml::CompilerOptions::coverage_source_dir = opts.coverage_source_dir;
    }

    tml::CompilerOptions::check_leaks = opts.check_leaks;

    // Determine log path (timestamped per-run file)
    fs::path log_path;
    if (opts.verbose) {
        if (!opts.log_path.empty()) {
            log_path = fs::path(opts.log_path);
            fs::create_directories(log_path.parent_path());
        } else {
            fs::path logs_dir = fs::path("build") / "debug" / "logs";
            fs::create_directories(logs_dir);
            // Timestamped filename: test_YYYYMMDD_HHMMSS.json
            auto now = std::chrono::system_clock::now();
            auto tt = std::chrono::system_clock::to_time_t(now);
            std::tm tm{};
#ifdef _WIN32
            localtime_s(&tm, &tt);
#else
            localtime_r(&tt, &tm);
#endif
            char ts[32];
            std::strftime(ts, sizeof(ts), "%Y%m%d_%H%M%S", &tm);
            log_path = logs_dir / (std::string("test_") + ts + ".json");
        }
    }

    // When --verbose is active, add a filtered JSON file sink to the logger
    if (opts.verbose) {
        class TestLogSink : public tml::log::LogSink {
        public:
            TestLogSink(const std::string& path) : inner_(path, /*append=*/false) {
                inner_.set_format(tml::log::LogFormat::JSON);
            }
            void write(const tml::log::LogRecord& record) override {
                if (record.module == "test" || record.module == "build" ||
                    record.level >= tml::log::LogLevel::Error) {
                    inner_.write(record);
                }
            }
            void flush() override {
                inner_.flush();
            }

        private:
            tml::log::FileSink inner_;
        };

        tml::log::Logger::instance().add_sink(std::make_unique<TestLogSink>(log_path.string()));
    }

    Colors c(!opts.no_color);

    // ======================================================================
    // Coordinator-based test runner
    // ======================================================================
    testing::TestConfig tc;
    tc.patterns = opts.patterns;
    tc.suite_filters = opts.suite_filters;
    // Aggregated suites are the default (phase41a, F-005): 25 test files per EXE
    // cuts full-run link steps ~12x (2066 -> ~176). Coverage forces 1 per EXE
    // (internal-linkage stdlib + vtable references break multi-obj coverage
    // links), and --no-suite restores the per-file mode explicitly.
    tc.max_per_suite = (opts.coverage || !opts.suite_mode) ? 1 : 25;
    tc.compile_threads = opts.test_threads;
    // In coverage mode, limit to 2 concurrent test processes to avoid
    // resource exhaustion crashes (each EXE loads ~100MB of runtime DLLs).
    tc.exec_concurrent = opts.coverage ? 2 : 0; // 2 for coverage, auto otherwise
    tc.timeout_seconds = opts.timeout_seconds;
    tc.per_test_timeout_us = static_cast<int64_t>(opts.per_test_timeout_ms) * 1000;
    tc.no_cache = opts.no_cache;
    tc.verbose = opts.verbose;
    tc.profile = opts.profile;
    tc.coverage = opts.coverage;
    tc.fail_fast = opts.coverage ? false : opts.fail_fast;
    tc.max_compile_suites = opts.max_compile_suites;
    tc.list_suites = opts.list_suites;
    tc.debug_layers = opts.debug_layers;
    tc.use_unified_binary = opts.unified_binary;
    tc.stage_overrides = opts.stage_overrides;
    tc.optimization_level = opts.release ? 3 : 0;

    auto result = testing::run_tests(tc);

    // Build reporter pipeline
    if (!opts.quiet) {
        auto multi_reporter = std::make_unique<testing::MultiReporter>();

        // Always add terminal reporter (unless quiet mode)
        multi_reporter->add(testing::make_terminal_reporter(!opts.no_color));

        // Parse and add optional reporters from --output=format:path
        if (!opts.output_dir.empty()) {
            size_t colon_pos = opts.output_dir.find(':');
            if (colon_pos != std::string::npos) {
                std::string format = opts.output_dir.substr(0, colon_pos);
                std::string path = opts.output_dir.substr(colon_pos + 1);

                if (format == "json") {
                    multi_reporter->add(testing::make_json_reporter(path));
                } else if (format == "junit") {
                    multi_reporter->add(testing::make_junit_reporter(path));
                } else {
                    TML_LOG_ERROR("test", "Unknown output format: " << format);
                }
            }
        }

        // Call reporter on the completed run
        multi_reporter->on_run_start(tc);
        multi_reporter->on_run_end(result);

        // Coverage report if available
        if (opts.coverage && result.covered_functions_count > 0) {
            multi_reporter->on_coverage_report(result.covered_functions_count,
                                               result.covered_functions_count +
                                                   100, // Simplified count
                                               CompilerOptions::coverage_output);
        }

        multi_reporter->flush();
    }

    // Flush log
    if (opts.verbose) {
        tml::log::Logger::instance().flush();
        TML_LOG_INFO("test", c.dim() << "Test log: " << c.reset() << log_path.string());

        // Copy timestamped log to test_log.json as "latest" pointer
        fs::path latest = fs::path("build") / "debug" / "test_log.json";
        std::error_code cp_ec;
        fs::copy_file(log_path, latest, fs::copy_options::overwrite_existing, cp_ec);
    }

    return (result.failed > 0 || result.crashed > 0 || result.compilation_errors > 0) ? 1 : 0;
}

} // namespace tml::cli
