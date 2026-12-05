TML_MODULE("compiler")

//! # Test Command Argument Table
//!
//! The option table of `tml test`, the parser and the help printer. See
//! `cmd_test_args.hpp` for the contract.

#include "cmd_test_args.hpp"

#include "global_options.hpp"

#include <charconv>
#include <ostream>
#include <string_view>
#include <system_error>

namespace tml::cli {

namespace {

using Out = TestArgsResult;

constexpr std::string_view kHelpHint = " See 'tml test --help'.";

/// Parses a non-negative decimal integer that fills the whole of `value`.
bool set_int(const std::string& value, int& target, std::string& error) {
    int parsed = 0;
    const char* first = value.data();
    const char* last = first + value.size();
    auto [ptr, ec] = std::from_chars(first, last, parsed);
    if (ec != std::errc{} || ptr != last || parsed < 0) {
        error = "'" + value + "' is not a non-negative integer";
        return false;
    }
    target = parsed;
    return true;
}

// clang-format off
const TestOptionSpec kSpecs[] = {
    // ---- Output and logging ------------------------------------------------
    {{"--help", "-h"}, TestOptionValue::None, nullptr, nullptr,
     "Print this usage and run nothing",
     [](Out&, const std::string&, std::string&) { return true; }},
    {{"--verbose", "-v"}, TestOptionValue::None, nullptr, nullptr,
     "Verbose output and a JSON log of the run",
     [](Out& r, const std::string&, std::string&) { r.options.verbose = true; return true; }},
    {{"--quiet", "-q"}, TestOptionValue::None, nullptr, nullptr,
     "Minimal output: no terminal report",
     [](Out& r, const std::string&, std::string&) { r.options.quiet = true; return true; }},
    {{"--no-color"}, TestOptionValue::None, nullptr, nullptr,
     "Disable colored output",
     [](Out& r, const std::string&, std::string&) { r.options.no_color = true; return true; }},
    {{"--log"}, TestOptionValue::Inline, "FILE", "run.json",
     "Write the JSON log to FILE (implies --verbose)",
     [](Out& r, const std::string& v, std::string&) {
         r.options.log_path = v;
         r.options.verbose = true;
         return true;
     }},
    {{"--output"}, TestOptionValue::Inline, "FORMAT:PATH", "json:out.json",
     "Also write a report; FORMAT is json or junit",
     [](Out& r, const std::string& v, std::string& error) {
         auto colon = v.find(':');
         std::string format = colon == std::string::npos ? v : v.substr(0, colon);
         if (colon == std::string::npos || colon + 1 == v.size() ||
             (format != "json" && format != "junit")) {
             error = "expected json:<path> or junit:<path>";
             return false;
         }
         r.options.output_dir = v;
         return true;
     }},
    {{"--profile"}, TestOptionValue::None, nullptr, nullptr,
     "Show detailed phase timings",
     [](Out& r, const std::string&, std::string&) { r.options.profile = true; return true; }},
    {{"--list-suites"}, TestOptionValue::None, nullptr, nullptr,
     "Print the discovered suites and exit",
     [](Out& r, const std::string&, std::string&) { r.options.list_suites = true; return true; }},

    // ---- Selection ---------------------------------------------------------
    {{"--suite", "--group"}, TestOptionValue::InlineOrNext, "GROUP", "core/str",
     "Run one suite group, for example core/str or compiler/borrow (repeatable)",
     [](Out& r, const std::string& v, std::string&) {
         r.options.suite_filters.push_back(v);
         return true;
     }},
    {{"--filter"}, TestOptionValue::InlineOrNext, "PATTERN", "str",
     "Run test files whose path contains PATTERN (repeatable)",
     [](Out& r, const std::string& v, std::string&) {
         r.options.patterns.push_back(v);
         return true;
     }},

    // ---- Execution ---------------------------------------------------------
    {{"--fail-fast", "-x"}, TestOptionValue::None, nullptr, nullptr,
     "Stop at the first failure (default)",
     [](Out& r, const std::string&, std::string&) { r.options.fail_fast = true; return true; }},
    {{"--no-fail-fast"}, TestOptionValue::None, nullptr, nullptr,
     "Run every test even after a failure",
     [](Out& r, const std::string&, std::string&) { r.options.fail_fast = false; return true; }},
    {{"--test-threads"}, TestOptionValue::Inline, "N", "4",
     "Parallel compile workers (0 = automatic)",
     [](Out& r, const std::string& v, std::string& e) { return set_int(v, r.options.test_threads, e); }},
    {{"--timeout"}, TestOptionValue::Inline, "N", "30",
     "Timeout of one suite process in seconds",
     [](Out& r, const std::string& v, std::string& e) { return set_int(v, r.options.timeout_seconds, e); }},
    {{"--per-test-timeout"}, TestOptionValue::Inline, "N", "10000",
     "Timeout of one test in milliseconds",
     [](Out& r, const std::string& v, std::string& e) { return set_int(v, r.options.per_test_timeout_ms, e); }},
    {{"--max-compile"}, TestOptionValue::Inline, "N", "10",
     "Compile at most N suites per run (0 = unlimited)",
     [](Out& r, const std::string& v, std::string& e) { return set_int(v, r.options.max_compile_suites, e); }},
    {{"--suite-mode"}, TestOptionValue::None, nullptr, nullptr,
     "Aggregate several test files per executable (default)",
     [](Out& r, const std::string&, std::string&) { r.options.suite_mode = true; return true; }},
    {{"--no-suite"}, TestOptionValue::None, nullptr, nullptr,
     "One executable per test file",
     [](Out& r, const std::string&, std::string&) { r.options.suite_mode = false; return true; }},
    {{"--unified"}, TestOptionValue::None, nullptr, nullptr,
     "Compile all tests into one binary",
     [](Out& r, const std::string&, std::string&) { r.options.unified_binary = true; return true; }},

    // ---- Caching -----------------------------------------------------------
    {{"--no-cache", "--no-cache!", "--force-no-cache"}, TestOptionValue::None, nullptr, nullptr,
     "Force a real recompile: ignore the result cache, the incremental cache and the object cache",
     [](Out& r, const std::string&, std::string&) { r.options.no_cache = true; return true; }},

    // ---- Build -------------------------------------------------------------
    {{"--release"}, TestOptionValue::None, nullptr, nullptr,
     "Compile with optimizations (O3)",
     [](Out& r, const std::string&, std::string&) { r.options.release = true; return true; }},
    {{"--polonius"}, TestOptionValue::None, nullptr, nullptr,
     "Use the Polonius borrow checker",
     [](Out& r, const std::string&, std::string&) { r.polonius = true; return true; }},
    {{"--stage"}, TestOptionValue::Inline, "NAME:IMPL", "parser:cpp",
     "Select the implementation of a pipeline stage; IMPL is tml or cpp",
     [](Out& r, const std::string& v, std::string& error) {
         auto colon = v.find(':');
         if (colon == std::string::npos || colon == 0) {
             error = "expected <stage>:<tml|cpp>";
             return false;
         }
         std::string impl = v.substr(colon + 1);
         if (impl != "tml" && impl != "cpp") {
             error = "implementation must be tml or cpp";
             return false;
         }
         r.options.stage_overrides[v.substr(0, colon)] = impl;
         return true;
     }},
    {{"--check-leaks"}, TestOptionValue::None, nullptr, nullptr,
     "Detect memory leaks (default)",
     [](Out& r, const std::string&, std::string&) { r.options.check_leaks = true; return true; }},
    {{"--no-check-leaks"}, TestOptionValue::None, nullptr, nullptr,
     "Do not detect memory leaks",
     [](Out& r, const std::string&, std::string&) { r.options.check_leaks = false; return true; }},
    {{"--debug-layers"}, TestOptionValue::None, nullptr, nullptr,
     "Emit HIR, MIR and LLVM IR diagnostics for a failing test",
     [](Out& r, const std::string&, std::string&) { r.options.debug_layers = true; return true; }},

    // ---- Coverage ----------------------------------------------------------
    {{"--coverage"}, TestOptionValue::None, nullptr, nullptr,
     "Collect function coverage",
     [](Out& r, const std::string&, std::string&) { r.options.coverage = true; return true; }},
    {{"--coverage-output"}, TestOptionValue::Inline, "FILE", "coverage.html",
     "Coverage report file (implies --coverage)",
     [](Out& r, const std::string& v, std::string&) {
         r.options.coverage_output = v;
         r.options.coverage = true;
         return true;
     }},
    {{"--coverage-source"}, TestOptionValue::None, nullptr, nullptr,
     "Collect LLVM source coverage",
     [](Out& r, const std::string&, std::string&) { r.options.coverage_source = true; return true; }},
    {{"--coverage-source-dir"}, TestOptionValue::Inline, "DIR", "cov",
     "Directory for source coverage reports (implies --coverage-source)",
     [](Out& r, const std::string& v, std::string&) {
         r.options.coverage_source_dir = v;
         r.options.coverage_source = true;
         return true;
     }},
};
// clang-format on

/// A table row matched against one argument.
struct Match {
    const TestOptionSpec* spec = nullptr;
    const char* spelling = nullptr;
    bool has_inline = false;
    std::string inline_value;
};

/// Finds the row whose spelling is `arg` (or `arg` is `spelling=VALUE`).
Match find_option(const std::string& arg) {
    Match match;
    for (const auto& spec : kSpecs) {
        for (const char* const* sp = spec.spellings; *sp != nullptr; ++sp) {
            std::string spelling = *sp;
            if (arg == spelling) {
                return {&spec, *sp, false, {}};
            }
            if (spec.value != TestOptionValue::None && arg.starts_with(spelling + "=")) {
                return {&spec, *sp, true, arg.substr(spelling.size() + 1)};
            }
        }
    }
    return match;
}

/// Width of the left column of the help.
constexpr std::size_t kHelpWidth = 38;

/// Prints one help line: left column, padding, description.
void print_help_line(std::ostream& out, const std::string& left, const char* help) {
    out << "  " << left;
    if (left.size() >= kHelpWidth) {
        out << "\n  " << std::string(kHelpWidth, ' ');
    } else {
        out << std::string(kHelpWidth - left.size(), ' ');
    }
    out << "  " << help << "\n";
}

/// Builds the left column of one help line (spellings and value placeholder).
std::string help_left_column(const TestOptionSpec& spec) {
    std::string left;
    for (const char* const* sp = spec.spellings; *sp != nullptr; ++sp) {
        if (!left.empty()) {
            left += ", ";
        }
        left += *sp;
        if (sp == spec.spellings && spec.value != TestOptionValue::None) {
            left += std::string("=") + spec.value_name;
        }
    }
    if (spec.value == TestOptionValue::InlineOrNext) {
        left += std::string(", ") + spec.spellings[0] + " " + spec.value_name;
    }
    return left;
}

} // namespace

std::span<const TestOptionSpec> test_option_specs() {
    return std::span<const TestOptionSpec>(kSpecs);
}

TestArgsResult parse_test_args(const std::vector<std::string>& args) {
    TestArgsResult result;

    // Help wins over every other problem, so `tml test --typo --help` still
    // prints the usage.
    for (const auto& arg : args) {
        if (arg == "--help" || arg == "-h") {
            result.show_help = true;
            return result;
        }
    }

    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& arg = args[i];

        if (arg.empty()) {
            result.error = "Empty argument." + std::string(kHelpHint);
            return result;
        }
        if (!arg.starts_with('-')) {
            result.options.patterns.push_back(arg);
            continue;
        }

        Match match = find_option(arg);
        if (match.spec == nullptr) {
            if (is_global_option(arg)) {
                continue; // read before the command started
            }
            result.error = "Unknown option '" + arg + "'." + std::string(kHelpHint);
            return result;
        }

        std::string value;
        if (match.spec->value == TestOptionValue::Inline && !match.has_inline) {
            result.error = std::string("Option '") + match.spelling + "' needs a value: " +
                           match.spelling + "=" + match.spec->value_name + "." +
                           std::string(kHelpHint);
            return result;
        }
        if (match.has_inline) {
            value = match.inline_value;
        } else if (match.spec->value == TestOptionValue::InlineOrNext) {
            if (i + 1 >= args.size()) {
                result.error = std::string("Option '") + match.spelling + "' needs a value: " +
                               match.spelling + " " + match.spec->value_name + "." +
                               std::string(kHelpHint);
                return result;
            }
            value = args[++i];
        }
        if (match.spec->value != TestOptionValue::None && value.empty()) {
            result.error = std::string("Option '") + match.spelling + "' needs a non-empty value." +
                           std::string(kHelpHint);
            return result;
        }

        std::string reason;
        if (!match.spec->apply(result, value, reason)) {
            result.error = std::string("Invalid value for '") + match.spelling + "': " + reason +
                           "." + std::string(kHelpHint);
            return result;
        }
    }

    return result;
}

void print_test_help(std::ostream& out) {
    out << "Usage: tml test [PATTERN...] [OPTIONS]\n"
        << "\n"
        << "Runs the tests found under the current directory. A PATTERN is a part of a\n"
        << "test file path; an argument that starts with '-' must be one of the options\n"
        << "below, anything else is an error.\n"
        << "\n"
        << "Options:\n";
    for (const auto& spec : kSpecs) {
        print_help_line(out, help_left_column(spec), spec.help);
    }
    out << "\n"
        << "Global options (read before the command starts, accepted by every command):\n";
    for (const auto& spec : global_option_specs()) {
        std::string left = spec.spelling;
        if (spec.takes_value) {
            left += "=VALUE";
        }
        print_help_line(out, left, spec.help);
    }
}

} // namespace tml::cli
