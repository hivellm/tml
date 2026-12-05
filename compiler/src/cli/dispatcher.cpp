TML_MODULE("compiler")

//! # CLI Command Dispatcher
//!
//! This file implements the main entry point for the TML compiler CLI.
//! It parses command-line arguments and routes to the appropriate command handler.
//!
//! ## Architecture
//!
//! ```text
//! tml_main()
//!   ├─ --help, -h     → print_usage()
//!   ├─ --version, -V  → print_version()
//!   ├─ lex            → run_lex()
//!   ├─ parse          → run_parse()
//!   ├─ check          → run_check()
//!   ├─ build          → run_build() / run_build_ex()
//!   ├─ run            → run_run()
//!   ├─ test           → run_test()
//!   ├─ fmt            → run_fmt()
//!   ├─ lint           → run_lint()
//!   ├─ init           → run_init()
//!   ├─ rlib           → run_rlib()
//!   ├─ cache          → run_cache()
//!   ├─ build-all      → run_parallel_build()
//!   ├─ mcp            → cmd_mcp()
//!   ├─ demangle       → run_demangle()
//!   └─ add/update/rm  → package management
//! ```
//!
//! ## Command Categories
//!
//! | Category       | Commands                    | Description                    |
//! |----------------|-----------------------------|--------------------------------|
//! | Compilation    | lex, parse, check, build    | Compile TML source code        |
//! | Execution      | run, test                   | Build and run programs         |
//! | Tooling        | fmt, lint                   | Code formatting and linting    |
//! | Project        | init, rlib, cache           | Project and library management |
//! | Dependencies   | add, update, rm, deps       | Package management             |
//!
//! ## Global Flags
//!
//! These flags are available for all commands:
//! - `--verbose` / `-v`: Enable verbose output
//! - `--help` / `-h`: Show usage information
//! - `--version` / `-V`: Show compiler version

#include "builder/build_config.hpp"
#include "builder/parallel_build.hpp"
#include "commands/cmd_build.hpp"
#include "commands/cmd_cache.hpp"
#include "commands/cmd_cc.hpp"
#include "commands/cmd_coverage.hpp"
#include "commands/cmd_daemon.hpp"
#include "commands/cmd_debug.hpp"
#include "commands/cmd_doc.hpp"
#include "commands/cmd_explain.hpp"
#include "commands/cmd_format.hpp"
#include "commands/cmd_init.hpp"
#include "commands/cmd_inspect.hpp"
#include "commands/cmd_install.hpp"
#include "commands/cmd_lint.hpp"
#include "commands/cmd_mcp.hpp"
#include "commands/cmd_pkg.hpp"
#include "commands/cmd_profile.hpp"
#include "commands/cmd_rlib.hpp"
#include "commands/cmd_test.hpp"
#include "commands/global_options.hpp"
#include "common.hpp"
#include "log/log.hpp"
#include "package/package_registry.hpp"
#include "query/query_context.hpp"
#include "tty_output.hpp"
#include "utils.hpp"

#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace tml::cli {

/// What tml.toml decides for one target of `tml build` run without a file.
struct ManifestBuildTarget {
    std::string name;     ///< Output name ([[bin]].name, [lib].name or the package name)
    BuildOutputType type; ///< Output type (executable or library kind)
};

/// Prints the options of `tml build`.
static void print_build_usage(std::ostream& out) {
    out << "Usage: tml build <file.tml> [options]\n"
           "       tml build [options]       (builds all [[bin]] + [lib] from tml.toml in CWD)\n"
           "       tml build --bin <name>    (only the named [[bin]] target; no file)\n"
           "       tml build --lib           (only the [lib] target; no file)\n"
           "Options:\n"
           "  --help, -h          Print this usage\n"
           "  --emit-ir           Emit LLVM IR instead of executable\n"
           "  --emit-mir          Emit MIR (Mid-level IR) for debugging\n"
           "  --emit-header       Generate C header for FFI\n"
           "  --emit-pipeline[=<dir>]  Dump all pipeline stages to <dir> (default: "
           ".sandbox/pipeline/)\n"
           "  --verbose, -v       Show detailed output\n"
           "  --no-cache          Disable build cache\n"
           "  --release           Build with optimizations (-O3)\n"
           "  --debug, -g         Include debug info (DWARF, equivalent to -g2)\n"
           "  -g0, -g1, -g2, -g3  Set debug info level (0=none, 1=minimal, "
           "2=standard, 3=full)\n"
           "  --time              Show detailed compiler phase timings\n"
           "  --debug-codegen-timing  Print per-function MIR->LLVM lowering time\n"
           "  --dump-dead-functions  Print functions kept/removed by "
           "dead_function_elimination\n"
           "  --lto               Enable Link-Time Optimization\n"
           "  -O0...-O3           Set optimization level\n"
           "  -Os, -Oz            Optimize for size\n"
           "  --lib-type=<type>   Output type: bin, lib, dylib, rlib (file form only)\n"
           "  --backend=<name>    Codegen backend: llvm (default), cranelift\n"
           "  --polonius          Use Polonius borrow checker (more permissive)\n"
           "  --stage=<name>:<impl>  Pipeline stage implementation; parser:cpp is the "
           "default (the compiler's own parser), parser:tml uses the TML frontend executable\n"
           "  --legacy            Use the legacy (non-query) build pipeline\n"
           "  --target=<triple>   Target triple (e.g., x86_64-unknown-linux-gnu)\n"
           "  --sysroot=<path>    Sysroot path for cross-compilation\n"
           "  --out-dir=<dir>     Output directory\n"
           "  -o <file>, --output=<file>  Output file: its name (without extension) "
           "names the result, its directory is the output directory (file form only)\n"
           "  -Wnone              Disable all warnings\n"
           "  -Wextra             Enable extra warnings\n"
           "  -Wall               Enable all warnings\n"
           "  -Wpedantic          Enable pedantic warnings\n"
           "  -Werror             Treat warnings as errors\n"
           "  --error-format=json Output diagnostics as JSON\n"
           "  --no-check-leaks    Disable memory leak detection (enabled by default)\n"
           "  --profile-generate  Generate profile data for PGO\n"
           "  --profile-use=<file> Use profile data for PGO\n"
           "  --use-external-tools Force use of clang/system linker\n";
}

/// Builds one source file with the options in `argv[first_arg..argc)`.
///
/// Used by both forms of `tml build`: a file (`target` is null: the output name
/// and type come from the options and tml.toml's [lib] default) and the
/// manifest form (`target` carries what tml.toml decides for that target; `-o`
/// and `--lib-type=` are then refused, `--bin <name>` and `--lib` are skipped
/// because the caller already used them).
static int build_one_source(const std::string& source, int argc, char* argv[], int first_arg,
                            bool verbose, const ManifestBuildTarget* target) {
    // Load manifest for default settings
    auto manifest_result = Manifest::read_from_current_dir();
    if (manifest_result.error) {
        std::cerr << manifest_result.error->format() << "\n";
        return 1;
    }
    auto& manifest_opt = manifest_result.manifest;

    // Initialize with defaults (manifest values if available, otherwise hardcoded defaults)
    bool emit_ir_only = manifest_opt ? manifest_opt->build.emit_ir : false;
    bool emit_mir = false;
    bool emit_hir = false;
    bool emit_header = manifest_opt ? manifest_opt->build.emit_header : false;
    bool no_cache = manifest_opt ? !manifest_opt->build.cache : false;
    bool debug_info = false;
    int debug_level = 0;
    int opt_level = manifest_opt ? manifest_opt->build.optimization_level : 0;
    BuildOutputType output_type = BuildOutputType::Executable;
    std::string output_dir = "";    // Empty means use default (build/debug)
    std::string output_name;        // Empty means the source file name (-o sets it)
    std::string target_triple = ""; // Empty means use host target
    std::string sysroot = "";       // Empty means use system default

    if (target != nullptr) {
        // Manifest form: the name and the type are decided by tml.toml.
        output_type = target->type;
        output_name = target->name;
    } else if (manifest_opt && manifest_opt->lib) {
        // File form: if the manifest has a [lib] section, default to library output
        if (!manifest_opt->lib->lib_types.empty()) {
            const auto& lib_type = manifest_opt->lib->lib_types[0];
            if (lib_type == "rlib") {
                output_type = BuildOutputType::RlibLib;
            } else if (lib_type == "lib") {
                output_type = BuildOutputType::StaticLib;
            } else if (lib_type == "dylib") {
                output_type = BuildOutputType::DynamicLib;
            }
        }
    }

    // Additional options for extended build
    bool show_timings = false;
    bool lto = false;
    bool use_legacy = false;          // Use legacy (non-query) build pipeline
    std::vector<std::string> defines; // Preprocessor defines (-D)

    // PGO options
    bool profile_generate = false;
    std::string profile_use;

    // Backend selection
    std::string backend = "llvm";
    bool polonius = false; // Use Polonius borrow checker

    // Pipeline dump
    bool emit_pipeline = false;
    std::string pipeline_output_dir;

    // Bundle: copy all runtime DLLs alongside output
    bool bundle = false;
    std::string bundle_dir;

    // Hybrid pipeline (phase12f): --stage=<name>:<impl> stage overrides.
    // Default: empty, so the compiler's own (C++) parser is used, the same one
    // `tml test` uses. --stage=parser:tml selects the separate TML frontend
    // executable; --stage=parser:cpp names the default.
    std::map<std::string, std::string> stage_overrides;

    // Parse command-line arguments (override manifest settings)
    for (int i = first_arg; i < argc; ++i) {
        std::string arg = argv[i];
        if (target != nullptr && (arg == "--lib" || arg == "--bin")) {
            // Target selection of the manifest form, already used by the caller.
            if (arg == "--bin") {
                ++i; // skip the target name
            }
        } else if (target != nullptr && (arg == "-o" || arg.starts_with("--output=") ||
                                         arg.starts_with("--lib-type="))) {
            std::cerr << "error: Option '" << arg
                      << "' is not accepted by 'tml build' without a file: the output name and "
                         "type come from tml.toml (use --out-dir=<dir> for the directory).\n";
            return 1;
        } else if (arg == "--emit-ir" || arg == "--emit-c") {
            emit_ir_only = true;
        } else if (arg == "--emit-mir") {
            emit_mir = true;
        } else if (arg == "--emit-hir") {
            emit_hir = true;
        } else if (arg == "--emit-header") {
            emit_header = true;
        } else if (arg == "--no-cache") {
            no_cache = true;
        } else if (arg == "--release") {
            opt_level = 3;
            // Disable leak checking in release mode for performance
            tml::CompilerOptions::check_leaks = false;
        } else if (arg == "--debug" || arg == "-g") {
            debug_info = true;
            debug_level = 2; // -g is equivalent to -g2
        } else if (arg == "-g0") {
            debug_info = false;
            debug_level = 0;
        } else if (arg == "-g1") {
            debug_info = true;
            debug_level = 1; // Minimal: function names and line numbers only
        } else if (arg == "-g2") {
            debug_info = true;
            debug_level = 2; // Standard: includes local variables
        } else if (arg == "-g3") {
            debug_info = true;
            debug_level = 3; // Full: includes all debug info
        } else if (arg == "--time") {
            show_timings = true;
        } else if (arg == "--lto") {
            lto = true;
        } else if (arg == "-O0") {
            opt_level = 0;
        } else if (arg == "-O1") {
            opt_level = 1;
        } else if (arg == "-O2") {
            opt_level = 2;
        } else if (arg == "-O3") {
            opt_level = 3;
        } else if (arg == "-Os") {
            opt_level = 4; // Optimize for size
        } else if (arg == "-Oz") {
            opt_level = 5; // Optimize for size (aggressive)
        } else if (arg.starts_with("--lib-type=")) {
            std::string lib_type = arg.substr(11);
            if (lib_type == "bin") {
                output_type = BuildOutputType::Executable;
            } else if (lib_type == "lib" || lib_type == "staticlib") {
                output_type = BuildOutputType::StaticLib;
            } else if (lib_type == "dylib" || lib_type == "cdylib") {
                output_type = BuildOutputType::DynamicLib;
            } else if (lib_type == "rlib") {
                output_type = BuildOutputType::RlibLib;
            } else {
                TML_LOG_ERROR("build", "Unknown lib type '"
                                           << lib_type << "'. Valid types: bin, lib, dylib, rlib");
                return 1;
            }
        } else if (arg == "-o" || arg.starts_with("--output=")) {
            // -o <file> / --output=<file>: the file name without extension is
            // the output name; a parent directory, when present, is the output
            // directory (same effect as --out-dir=, which creates a missing
            // directory in build.cpp; the later option wins).
            std::string out_file;
            if (arg == "-o") {
                if (i + 1 >= argc) {
                    TML_LOG_ERROR("build", "Option '-o' needs a file name: -o <file>");
                    return 1;
                }
                out_file = argv[++i];
            } else {
                out_file = arg.substr(9);
            }
            fs::path out_path(out_file);
            std::string file_name = out_path.filename().string();
            if (file_name.empty() || file_name == "." || file_name == "..") {
                TML_LOG_ERROR("build", "Option '" << arg << "' needs a file name, got '"
                                                  << out_file << "'");
                return 1;
            }
            output_name = out_path.stem().string();
            if (out_path.has_parent_path()) {
                output_dir = out_path.parent_path().string();
            }
        } else if (arg.starts_with("--out-dir=")) {
            output_dir = arg.substr(10);
        } else if (arg.starts_with("--target=")) {
            target_triple = arg.substr(9);
        } else if (arg.starts_with("--sysroot=")) {
            sysroot = arg.substr(10);
        } else if (arg == "-Wnone") {
            tml::CompilerOptions::warning_level = tml::WarningLevel::None;
        } else if (arg == "-Wextra") {
            tml::CompilerOptions::warning_level = tml::WarningLevel::Extra;
        } else if (arg == "-Wall") {
            tml::CompilerOptions::warning_level = tml::WarningLevel::All;
        } else if (arg == "-Wpedantic") {
            tml::CompilerOptions::warning_level = tml::WarningLevel::Pedantic;
        } else if (arg == "-Werror") {
            tml::CompilerOptions::warnings_as_errors = true;
        } else if (arg == "--error-format=json") {
            tml::CompilerOptions::diagnostic_format = tml::DiagnosticFormat::JSON;
        } else if (arg == "--coverage") {
            tml::CompilerOptions::coverage = true;
        } else if (arg.starts_with("--coverage-output=")) {
            tml::CompilerOptions::coverage_output = arg.substr(18);
            tml::CompilerOptions::coverage = true; // Implicitly enable coverage
        } else if (arg == "--check-leaks") {
            tml::CompilerOptions::check_leaks = true;
        } else if (arg == "--no-check-leaks") {
            tml::CompilerOptions::check_leaks = false;
        } else if (arg == "--backtrace") {
            tml::CompilerOptions::backtrace = true;
        } else if (arg.starts_with("-D")) {
            // Preprocessor define: -DSYMBOL or -DSYMBOL=VALUE
            if (arg.length() > 2) {
                defines.push_back(arg.substr(2));
            }
        } else if (arg.starts_with("--define=")) {
            // Preprocessor define: --define=SYMBOL or --define=SYMBOL=VALUE
            defines.push_back(arg.substr(9));
        } else if (arg == "--profile-generate") {
            profile_generate = true;
        } else if (arg.starts_with("--profile-use=")) {
            profile_use = arg.substr(14);
        } else if (arg == "--use-external-tools") {
            tml::CompilerOptions::use_external_tools = true;
        } else if (arg == "--legacy") {
            use_legacy = true;
        } else if (arg.starts_with("--backend=")) {
            backend = arg.substr(10);
            if (backend != "llvm" && backend != "cranelift") {
                TML_LOG_ERROR("build",
                              "Unknown backend '" << backend << "'. Valid: llvm, cranelift");
                return 1;
            }
        } else if (arg == "--polonius") {
            polonius = true;
        } else if (arg == "--emit-pipeline") {
            emit_pipeline = true;
        } else if (arg.starts_with("--emit-pipeline=")) {
            emit_pipeline = true;
            pipeline_output_dir = arg.substr(16);
        } else if (arg == "--checked-math") {
            tml::CompilerOptions::checked_math = true;
        } else if (arg == "--no-checked-math") {
            tml::CompilerOptions::checked_math = false;
        } else if (arg == "--debug-codegen-timing") {
            // Print per-function MIR→LLVM lowering time to stderr.
            // Used to diagnose codegen timeouts caused by pathological
            // functions (e.g., phase0p C1/C5 blockers).
            tml::CompilerOptions::debug_codegen_timing = true;
        } else if (arg == "--dump-dead-functions") {
            // Print the functions kept and removed by
            // dead_function_elimination. Used to diagnose why an
            // unused function is still being lowered into a test
            // binary (e.g., phase0p C5 blocker).
            tml::CompilerOptions::dump_dead_functions = true;
        } else if (arg == "--bundle") {
            bundle = true;
        } else if (arg.starts_with("--bundle=")) {
            bundle = true;
            bundle_dir = arg.substr(9);
        } else if (arg.starts_with("--stage=")) {
            // phase12f hybrid pipeline: --stage=<name>:<impl>
            // impl="tml"  → use the separate TML frontend executable
            // impl="cpp"  → the compiler's own parser (the default)
            std::string spec = arg.substr(8);
            auto colon = spec.find(':');
            if (colon == std::string::npos) {
                TML_LOG_ERROR("build",
                              "Invalid --stage flag '"
                                  << arg << "'. Expected --stage=<name>:<impl> where "
                                  << "<name> is one of: " << tml::query::valid_stage_names_csv()
                                  << " and <impl> is 'tml' or 'cpp'");
                return 1;
            }
            std::string stage_name = spec.substr(0, colon);
            std::string impl = spec.substr(colon + 1);
            if (!tml::query::is_valid_stage_name(stage_name)) {
                TML_LOG_ERROR("build", "Unknown stage '"
                                           << stage_name << "'. Valid stages: "
                                           << tml::query::valid_stage_names_csv());
                return 1;
            }
            if (impl != "tml" && impl != "cpp") {
                TML_LOG_ERROR("build", "Unknown stage implementation '"
                                           << impl << "' for stage '" << stage_name
                                           << "'. Valid values: 'cpp' (the compiler's own"
                                           << " implementation, the default) or 'tml' (the TML"
                                           << " implementation; for the parser, the separate"
                                           << " frontend executable).");
                return 1;
            }
            stage_overrides[stage_name] = impl;
        } else if (!is_global_option(arg)) {
            // No branch above handled it, and it was not read before the command started.
            std::cerr << "error: "
                      << unexpected_argument_message("build", arg,
                                                     "See 'tml build --help' for the options.")
                      << "\n";
            return 1;
        }
    }

    // Default checked_math: enabled at O0 (debug), disabled at O1+ (release)
    // This can be overridden by explicit --checked-math / --no-checked-math flags above
    // Only set default if the user didn't explicitly pass either flag
    {
        bool explicit_checked_math = false;
        for (int i = first_arg; i < argc; ++i) {
            std::string a = argv[i];
            if (a == "--checked-math" || a == "--no-checked-math") {
                explicit_checked_math = true;
                break;
            }
        }
        if (!explicit_checked_math) {
            tml::CompilerOptions::checked_math = (opt_level == 0);
        }
    }

    // Set default coverage output if not specified
    if (tml::CompilerOptions::coverage && tml::CompilerOptions::coverage_output.empty()) {
        fs::path coverage_dir = fs::path("build") / "coverage";
        fs::create_directories(coverage_dir);
        tml::CompilerOptions::coverage_output = (coverage_dir / "coverage.html").string();
    }

    // Store optimization settings in global options for use by build
    tml::CompilerOptions::optimization_level = opt_level;
    tml::CompilerOptions::debug_info = debug_info;
    tml::CompilerOptions::debug_level = debug_level;
    tml::CompilerOptions::target_triple = target_triple;
    tml::CompilerOptions::sysroot = sysroot;

    // Build options (shared by both query and legacy paths)
    BuildOptions opts;
    opts.verbose = verbose;
    opts.emit_ir_only = emit_ir_only;
    opts.emit_mir = emit_mir;
    opts.emit_hir = emit_hir;
    opts.no_cache = no_cache;
    opts.emit_header = emit_header;
    opts.show_timings = show_timings;
    opts.lto = lto;
    opts.output_type = output_type;
    opts.output_dir = output_dir;
    opts.output_name = output_name;
    opts.debug = debug_info;
    opts.release = (opt_level >= 2);
    opts.optimization_level = opt_level;
    opts.target = target_triple;
    opts.defines = std::move(defines);
    opts.profile_generate = profile_generate;
    opts.profile_use = std::move(profile_use);
    opts.backend = std::move(backend);
    opts.polonius = polonius;
    tml::CompilerOptions::polonius = polonius;
    opts.emit_pipeline = emit_pipeline;
    opts.pipeline_output_dir = std::move(pipeline_output_dir);
    opts.bundle = bundle;
    opts.bundle_dir = std::move(bundle_dir);
    opts.stage_overrides = std::move(stage_overrides);

    // Default: query-based build (demand-driven with incremental compilation)
    // Use --legacy to fall back to the traditional pipeline
    if (use_legacy) {
        return run_build_ex(source, opts);
    }
    return run_build_with_queries(source, opts);
}

/// Main entry point for the TML compiler CLI.
///
/// Parses command-line arguments and dispatches to the appropriate
/// command handler based on the first argument.
///
/// ## Return Codes
///
/// | Code | Meaning                              |
/// |------|--------------------------------------|
/// | 0    | Success                              |
/// | 1    | Error (compilation, runtime, etc.)   |
///
/// ## Examples
///
/// ```bash
/// tml build main.tml              # Compile to executable
/// tml build main.tml --release    # Compile with optimizations
/// tml run main.tml                # Build and run
/// tml test                        # Run all tests
/// tml fmt src/*.tml               # Format source files
/// ```
int tml_main(int argc, char* argv[]) {
    // Detect TTY and wire line buffering + atexit flush BEFORE anything emits
    // output. This is what prevents `tml check file.tml > out.txt` from
    // deadlocking on the 64 KB Windows pipe buffer (reported by UzDB/MCP).
    {
        bool force_no_color = false;
        bool force_non_interactive = false;
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--no-color") force_no_color = true;
            else if (arg == "--non-interactive") force_non_interactive = true;
        }
        tty::init_runtime_mode(force_no_color, force_non_interactive);
    }

    if (argc < 2) {
        print_usage();
        return 0;
    }

    std::string command = argv[1];
    bool verbose = false;

    for (int i = 2; i < argc; ++i) {
        if (std::string(argv[i]) == "--verbose" || std::string(argv[i]) == "-v") {
            verbose = true;
        }
    }

    // Set global verbose flag for debug output (backward compat)
    tml::CompilerOptions::verbose = verbose;

    // Initialize unified logging system from CLI flags and TML_LOG env var
    auto log_config = tml::log::parse_log_options(argc, argv);
    // If only the old --verbose/-v flag was used (no new --log-level),
    // map verbose=true to Info level for backward compatibility
    if (verbose && log_config.level > tml::log::LogLevel::Info) {
        log_config.level = tml::log::LogLevel::Info;
    }

    // For test commands: suppress metadata module logging unless explicitly verbose
    if (command == "test" && !verbose && log_config.filter_spec.empty()) {
        log_config.filter_spec = "meta=off";
    }

    tml::log::Logger::init(log_config);

    if (command == "--help" || command == "-h") {
        print_usage();
        return 0;
    }

    if (command == "--version" || command == "-V") {
        print_version();
        return 0;
    }

    if (command == "lex") {
        if (argc < 3) {
            std::cerr << "Usage: tml lex <file.tml> [--verbose]\n";
            return 1;
        }
        return run_lex(argv[2], verbose);
    }

    if (command == "parse") {
        if (argc < 3) {
            std::cerr << "Usage: tml parse <file.tml> [--verbose]\n";
            return 1;
        }
        return run_parse(argv[2], verbose);
    }

    // Daemon forwarding: if TML_DAEMON=1 is set and a daemon is running for
    // this project directory, forward build/run/check requests to it.
    // Falls through to direct compilation if no daemon is reachable.
    // NOTE: this must run BEFORE the `check` handler below — it previously sat
    // after it, which made daemon forwarding for `check` unreachable (phase40a).
    if ((command == "build" || command == "run" || command == "check") &&
        std::getenv("TML_DAEMON") != nullptr &&
        std::string(std::getenv("TML_DAEMON")) == "1") {
        int result = try_daemon_forward(argc, argv);
        if (result >= 0) return result;
        // Daemon not reachable — fall through to direct compilation
    }

    // A workspace manifest (root or member) that exists but cannot be read stops
    // the command with file, line, column and reason; it is never treated as "no
    // workspace". A command may skip this check only if it never reads a
    // manifest or reports the read error itself with the same text:
    // - lex, parse, explain, demangle: no manifest involved.
    // - init: creates the manifest.
    // - mcp, daemon, __daemon_server: servers; each request they run goes
    //   through this check again (the daemon re-reads after an error).
    // - add, rm/remove, update, deps, install, cv/coverage: read the manifest of
    //   the current directory and report its error themselves.
    const bool reports_manifest_errors_itself =
        command == "lex" || command == "parse" || command == "explain" || command == "demangle" ||
        command == "init" || command == "mcp" || command == "daemon" ||
        command == "__daemon_server" || command == "add" || command == "remove" ||
        command == "rm" || command == "update" || command == "deps" || command == "install" ||
        command == "cv" || command == "coverage";
    // `--help` / `-h` must work even when tml.toml is broken: the help text does
    // not read the manifest.
    bool help_requested = false;
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            help_requested = true;
        }
    }
    if (!reports_manifest_errors_itself && !help_requested) {
        std::string manifest_error = tml::pkg::PackageRegistry::instance().manifest_error();
        if (!manifest_error.empty()) {
            std::cerr << manifest_error << "\n";
            return 1;
        }
    }

    if (command == "check") {
        for (int i = 2; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--help" || arg == "-h") {
                std::cout << "Usage: tml check <file.tml> [--verbose] [--error-format=json]\n"
                             "Options:\n"
                             "  --help, -h           Print this usage\n"
                             "  --error-format=json  Output diagnostics as JSON\n"
                             "  --verbose, -v        Show detailed output\n"
                             "Global options (-v, -q, --no-color, --log-level=, ...): see "
                             "'tml test --help'.\n";
                return 0;
            }
        }
        if (argc < 3) {
            std::cerr << "Usage: tml check <file.tml> [--verbose]\n";
            return 1;
        }
        // After the file only the global options (--verbose / -v, ...) and
        // --error-format=json are allowed. The diagnostics of `check` are printed
        // by the shared emitter (diagnostic.cpp), which reads diagnostic_format.
        for (int i = 3; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--error-format=json") {
                tml::CompilerOptions::diagnostic_format = tml::DiagnosticFormat::JSON;
            } else if (!is_global_option(arg)) {
                std::cerr << "error: "
                          << unexpected_argument_message(
                                 "check", arg,
                                 "Usage: tml check <file.tml> [--verbose] [--error-format=json]")
                          << "\n";
                return 1;
            }
        }
        return run_check(argv[2], verbose);
    }

    if (command == "explain") {
        if (argc < 3) {
            std::cerr << "Usage: tml explain <error-code>\n";
            std::cerr << "Example: tml explain T001\n";
            return 1;
        }
        return run_explain(argv[2], verbose);
    }

    if (command == "build") {
        for (int i = 2; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--help" || arg == "-h") {
                print_build_usage(std::cout);
                return 0;
            }
        }

        // Manifest-driven form: `tml build` with no path loads tml.toml from
        // CWD and builds every [[bin]] target (+ [lib] if present). Targets
        // are named after [[bin]].name / [lib].name, not the source stem.
        // `--bin <name>` / `--lib` filter to a single target; every other
        // option is the same as in the file form (build_one_source).
        if (argc < 3 || std::string(argv[2]).starts_with("-")) {
            auto manifest_result = Manifest::read_from_current_dir();
            if (manifest_result.error) {
                std::cerr << manifest_result.error->format() << "\n";
                return 1;
            }
            auto& manifest_opt = manifest_result.manifest;
            if (!manifest_opt) {
                print_build_usage(std::cerr);
                std::cerr << "\nNo path given and no tml.toml found in current directory.\n";
                return 1;
            }

            // Target selection
            std::string only_bin;
            bool only_lib = false;
            for (int i = 2; i < argc; ++i) {
                std::string arg = argv[i];
                if (arg == "--bin") {
                    if (i + 1 >= argc) {
                        std::cerr << "error: Option '--bin' needs a target name: --bin <name>\n";
                        return 1;
                    }
                    only_bin = argv[++i];
                } else if (arg == "--lib") {
                    only_lib = true;
                }
            }

            const auto& manifest = *manifest_opt;
            int last_rc = 0;
            int built = 0;

            // Build [[bin]] targets
            if (!only_lib) {
                for (const auto& bin : manifest.bins) {
                    if (!only_bin.empty() && bin.name != only_bin) {
                        continue;
                    }
                    if (bin.path.empty()) {
                        TML_LOG_ERROR("build",
                                      "[[bin]] entry '" << bin.name << "' missing required 'path'");
                        return 1;
                    }
                    ManifestBuildTarget bin_target{bin.name, BuildOutputType::Executable};
                    TML_LOG_INFO("build", "Building bin '" << bin.name << "' from " << bin.path);
                    int rc = build_one_source(bin.path, argc, argv, 2, verbose, &bin_target);
                    if (rc != 0) {
                        return rc;
                    }
                    last_rc = rc;
                    ++built;
                }
            }

            // Build [lib] target
            if (!only_bin.empty() && built == 0) {
                TML_LOG_ERROR("build", "No [[bin]] named '" << only_bin << "' in tml.toml");
                return 1;
            }
            if (only_bin.empty() && manifest.lib) {
                const auto& lib = *manifest.lib;
                ManifestBuildTarget lib_target{
                    lib.name.empty() ? manifest.package.name : lib.name,
                    BuildOutputType::RlibLib};
                // Default lib type: first entry from manifest (rlib/lib/dylib)
                if (!lib.lib_types.empty()) {
                    const auto& ct = lib.lib_types[0];
                    if (ct == "rlib") {
                        lib_target.type = BuildOutputType::RlibLib;
                    } else if (ct == "dylib") {
                        lib_target.type = BuildOutputType::DynamicLib;
                    } else {
                        lib_target.type = BuildOutputType::StaticLib;
                    }
                }
                TML_LOG_INFO("build",
                             "Building lib '" << lib_target.name << "' from " << lib.path);
                int rc = build_one_source(lib.path, argc, argv, 2, verbose, &lib_target);
                if (rc != 0) {
                    return rc;
                }
                last_rc = rc;
                ++built;
            }

            if (built == 0) {
                TML_LOG_ERROR("build", "tml.toml has no [[bin]] or [lib] targets to build");
                return 1;
            }
            return last_rc;
        }

        return build_one_source(argv[2], argc, argv, 3, verbose, nullptr);
    }

    if (command == "fmt" || command == "format") {
        bool check_only = false;
        std::string fmt_path = "."; // Default: current directory

        // Parse arguments — path is the first non-flag argument after "fmt"
        bool path_set = false;
        for (int i = 2; i < argc; ++i) {
            std::string arg(argv[i]);
            if (arg == "--check") {
                check_only = true;
            } else if (is_global_option(arg)) {
                // Already handled above (--verbose, -v, --no-color, --log-level=, ...)
            } else if (arg.starts_with("-") || path_set) {
                // An unknown option, or a second path.
                std::cerr << "error: "
                          << unexpected_argument_message(
                                 "fmt", arg, "Usage: tml fmt [path] [--check] [--verbose]")
                          << "\n";
                return 1;
            } else {
                fmt_path = arg;
                path_set = true;
            }
        }

        return run_fmt(fmt_path, check_only, verbose);
    }

    if (command == "script") {
        if (argc < 3) {
            std::cerr << "Usage: tml script <file.tml> [args...] [--no-cache] [--backtrace]\n";
            std::cerr << "\nExecutes a TML file using JIT compilation (no object files or "
                         "linking).\n";
            std::cerr << "\nOptions:\n";
            std::cerr << "  --no-cache      Force recompilation (disable incremental cache)\n";
            std::cerr << "  --backtrace     Print stack trace on panic\n";
            return 1;
        }
        RunOptions opts;
        opts.verbose = verbose;
        opts.jit = true; // script always uses JIT
        for (int i = 3; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--verbose" || arg == "-v") {
                // Already handled
            } else if (arg == "--no-cache") {
                opts.no_cache = true;
            } else if (arg == "--backtrace") {
                CompilerOptions::backtrace = true;
            } else {
                opts.args.push_back(arg);
            }
        }
        return run_run_ex(argv[2], opts);
    }

    if (command == "run") {
        if (argc < 3) {
            std::cerr
                << "Usage: tml run <file.tml> [args...] [--verbose] [--no-cache] [--jit] "
                   "[--coverage] [--coverage-output=<file>] [--profile[=<file>]] [--backtrace]\n";
            std::cerr << "\nProfiling options:\n";
            std::cerr << "  --profile           Enable runtime profiling (output: "
                         "build/debug/profile.cpuprofile)\n";
            std::cerr << "  --profile=<file>    Enable profiling with custom output path\n";
            std::cerr << "\nDebugging options:\n";
            std::cerr << "  --backtrace         Print stack trace on panic\n";
            std::cerr << "\nInspector options (Chrome DevTools Protocol):\n";
            std::cerr << "  --inspect           Enable Chrome DevTools inspector on port 9229\n";
            std::cerr << "  --inspect-brk       Enable inspector and break before user code\n";
            std::cerr << "  --inspect-port=PORT Set inspector port (default: 9229)\n";
            std::cerr << "\nThe .cpuprofile file can be loaded in Chrome DevTools or VS Code.\n";
            return 1;
        }
        RunOptions opts;
        opts.verbose = verbose;
        for (int i = 3; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--verbose" || arg == "-v") {
                // Already handled
            } else if (arg == "--release") {
                // Enable release mode optimizations
                CompilerOptions::optimization_level = 3;
                CompilerOptions::check_leaks = false;
            } else if (arg == "--no-cache") {
                opts.no_cache = true;
            } else if (arg == "--coverage") {
                opts.coverage = true;
            } else if (arg.starts_with("--coverage-output=")) {
                CompilerOptions::coverage_output = arg.substr(18);
                opts.coverage = true; // Implicitly enable coverage
            } else if (arg == "--profile") {
                opts.profile = true;
                opts.profile_output = "build/debug/profile.cpuprofile";
            } else if (arg.starts_with("--profile=")) {
                opts.profile = true;
                opts.profile_output = arg.substr(10);
                if (opts.profile_output.empty()) {
                    opts.profile_output = "build/debug/profile.cpuprofile";
                }
            } else if (arg == "--backtrace") {
                CompilerOptions::backtrace = true;
            } else if (arg == "--jit") {
                opts.jit = true;
            } else if (arg.starts_with("--backend=")) {
                opts.backend = arg.substr(10);
                if (opts.backend != "llvm" && opts.backend != "cranelift") {
                    TML_LOG_ERROR("run", "Unknown backend '" << opts.backend
                                                             << "'. Valid: llvm, cranelift");
                    return 1;
                }
            } else if (arg == "--checked-math") {
                CompilerOptions::checked_math = true;
            } else if (arg == "--no-checked-math") {
                CompilerOptions::checked_math = false;
            } else if (arg == "--debug-codegen-timing") {
                // Print per-function MIR→LLVM lowering time to stderr.
                // Used to diagnose codegen timeouts caused by pathological
                // functions (e.g., phase0p C1/C5 blockers).
                CompilerOptions::debug_codegen_timing = true;
            } else if (arg == "--dump-dead-functions") {
                // Print the functions kept and removed by
                // dead_function_elimination. Used to diagnose why an
                // unused function is still being lowered into a test
                // binary (e.g., phase0p C5 blocker).
                CompilerOptions::dump_dead_functions = true;
            } else if (arg == "--emit-pipeline") {
                opts.emit_pipeline = true;
            } else if (arg.starts_with("--emit-pipeline=")) {
                opts.emit_pipeline = true;
                opts.pipeline_output_dir = arg.substr(16);
            } else if (arg.starts_with("--stage=")) {
                // phase12f hybrid pipeline: --stage=<name>:<impl>
                // impl="tml"  → use the separate TML frontend executable
                // impl="cpp"  → the compiler's own parser (the default)
                std::string spec = arg.substr(8);
                auto colon = spec.find(':');
                if (colon == std::string::npos) {
                    TML_LOG_ERROR("run",
                                  "Invalid --stage flag '"
                                      << arg << "'. Expected --stage=<name>:<impl> where "
                                      << "<name> is one of: " << tml::query::valid_stage_names_csv()
                                      << " and <impl> is 'tml' or 'cpp'");
                    return 1;
                }
                std::string stage_name = spec.substr(0, colon);
                std::string impl = spec.substr(colon + 1);
                if (!tml::query::is_valid_stage_name(stage_name)) {
                    TML_LOG_ERROR("run", "Unknown stage '" << stage_name << "'. Valid stages: "
                                                           << tml::query::valid_stage_names_csv());
                    return 1;
                }
                if (impl != "tml" && impl != "cpp") {
                    TML_LOG_ERROR("run", "Unknown stage implementation '"
                                             << impl << "' for stage '" << stage_name
                                             << "'. Valid values: 'cpp' (the compiler's own"
                                             << " implementation, the default) or 'tml' (the TML"
                                             << " implementation; for the parser, the separate"
                                             << " frontend executable).");
                    return 1;
                }
                opts.stage_overrides[stage_name] = impl;
            } else if (arg == "--inspect") {
                opts.inspect = true;
            } else if (arg == "--inspect-brk") {
                opts.inspect = true;
                opts.inspect_brk = true;
            } else if (arg.starts_with("--inspect-port=")) {
                opts.inspect_port = std::stoi(arg.substr(15));
                opts.inspect = true;
            } else if (arg.starts_with("-D")) {
                // Preprocessor define: -DSYMBOL or -DSYMBOL=VALUE
                if (arg.length() > 2) {
                    opts.defines.push_back(arg.substr(2));
                }
            } else if (arg.starts_with("--define=")) {
                // Preprocessor define: --define=SYMBOL or --define=SYMBOL=VALUE
                opts.defines.push_back(arg.substr(9));
            } else {
                opts.args.push_back(arg);
            }
        }

        // Default checked_math for run: enabled at O0, disabled at O1+
        {
            bool explicit_checked_math = false;
            for (int i = 3; i < argc; ++i) {
                std::string a = argv[i];
                if (a == "--checked-math" || a == "--no-checked-math") {
                    explicit_checked_math = true;
                    break;
                }
            }
            if (!explicit_checked_math) {
                CompilerOptions::checked_math = (CompilerOptions::optimization_level == 0);
            }
        }

        // Set default coverage output if not specified
        if (opts.coverage && CompilerOptions::coverage_output.empty()) {
            fs::path coverage_dir = fs::path("build") / "coverage";
            fs::create_directories(coverage_dir);
            CompilerOptions::coverage_output = (coverage_dir / "coverage.html").string();
        }
        // Set global coverage flag for runtime linking
        CompilerOptions::coverage = opts.coverage;
        // Set global profiling flag
        CompilerOptions::profile = opts.profile;
        CompilerOptions::profile_output = opts.profile_output;
        return run_run_ex(argv[2], opts);
    }

    if (command == "test") {
        return run_test(argc, argv, verbose);
    }

    if (command == "cache") {
        return run_cache(argc, argv);
    }

    if (command == "build-all") {
        // Parallel build of all .tml files in current directory
        std::vector<std::string> args;
        for (int i = 2; i < argc; ++i) {
            args.push_back(argv[i]);
        }
        return run_parallel_build(args, verbose);
    }

    if (command == "rlib") {
        return run_rlib(argc, argv);
    }

    if (command == "init") {
        return run_init(argc, argv);
    }

    if (command == "lint") {
        return run_lint(argc, argv);
    }

    if (command == "doc") {
        auto options = parse_doc_args(argc, argv);
        options.verbose = verbose;
        return run_doc(options);
    }

    if (command == "add") {
        return run_add(argc, argv);
    }

    if (command == "update") {
        return run_update(argc, argv);
    }

    if (command == "remove" || command == "rm") {
        return run_remove(argc, argv);
    }

    if (command == "deps") {
        return run_deps(argc, argv);
    }

    if (command == "install") {
        return run_install(argc, argv);
    }

    if (command == "publish") {
        return run_publish(argc, argv);
    }

    if (command == "cv" || command == "coverage") {
        return run_coverage(argc, argv, verbose);
    }

    if (command == "cc") {
        return run_cc(argc, argv, verbose);
    }

    if (command == "profile") {
        return run_profile(argc, argv, verbose);
    }

    if (command == "inspect") {
        if (argc < 3) {
            std::cerr << "Usage: tml inspect <file.tml> [--port=PORT] [--verbose]\n";
            std::cerr << "\nLaunches the target program with --inspect-brk and connects a\n";
            std::cerr << "terminal debugger over the TML WebSocket inspector.\n";
            std::cerr << "\nOptions:\n";
            std::cerr << "  --port=PORT    Inspector WebSocket port (default: 9229)\n";
            std::cerr << "  --verbose, -v  Enable verbose output\n";
            std::cerr << "\nREPL commands: break, continue, step, next, out,\n";
            std::cerr << "               backtrace, print, locals, heap, profile, quit\n";
            return 1;
        }
        int inspect_port = 9229;
        std::vector<std::string> inspect_args;
        for (int i = 3; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg.starts_with("--port=")) {
                try {
                    inspect_port = std::stoi(arg.substr(7));
                } catch (...) {
                    std::cerr << "Error: invalid port value in '" << arg << "'\n";
                    return 1;
                }
            } else if (arg == "--verbose" || arg == "-v") {
                // Already captured in the global `verbose` flag above
            } else {
                inspect_args.push_back(arg);
            }
        }
        return cli::run_inspect(argv[2], inspect_port, verbose, inspect_args);
    }

    if (command == "mcp") {
        std::vector<std::string> args;
        for (int i = 2; i < argc; ++i) {
            args.push_back(argv[i]);
        }
        return cmd_mcp(args);
    }

    if (command == "daemon") {
        std::vector<std::string> args;
        for (int i = 2; i < argc; ++i) {
            args.push_back(argv[i]);
        }
        return cmd_daemon(args);
    }

    // Hidden internal command: the daemon server spawns itself with this.
    if (command == "__daemon_server") {
        std::vector<std::string> args;
        for (int i = 2; i < argc; ++i) {
            args.push_back(argv[i]);
        }
        return cmd_daemon_server(args);
    }

    if (command == "demangle") {
        if (argc < 3) {
            std::cerr << "Usage: tml demangle <symbol>\n";
            std::cerr << "Example: tml demangle N4core3str3lenE_S\n";
            return 1;
        }
        std::string symbol = argv[2];
        // Strip @tml_ prefix if present
        if (symbol.starts_with("@tml_"))
            symbol = symbol.substr(5);
        else if (symbol.starts_with("tml_"))
            symbol = symbol.substr(4);
        else if (symbol.starts_with("@"))
            symbol = symbol.substr(1);

        // Decode N...E hierarchical path
        if (symbol.starts_with("N")) {
            std::string result;
            size_t pos = 1; // skip 'N'
            bool first = true;
            while (pos < symbol.size() && symbol[pos] != 'E') {
                // Read length
                size_t len_start = pos;
                while (pos < symbol.size() && std::isdigit(static_cast<unsigned char>(symbol[pos])))
                    pos++;
                if (pos == len_start)
                    break; // no digits found
                size_t seg_len = std::stoul(symbol.substr(len_start, pos - len_start));
                if (pos + seg_len > symbol.size())
                    break;
                if (!first)
                    result += "::";
                result += symbol.substr(pos, seg_len);
                pos += seg_len;
                first = false;
            }
            // Skip 'E'
            if (pos < symbol.size() && symbol[pos] == 'E')
                pos++;
            // Append type suffix if present
            if (pos < symbol.size()) {
                result += " [suffix: " + symbol.substr(pos) + "]";
            }
            std::cout << result << "\n";
        } else {
            // Not mangled (local function or @no_mangle)
            // Strip generic hash suffix if present
            auto hash_pos = symbol.rfind("_h");
            auto dunder = symbol.find("__");
            if (dunder != std::string::npos) {
                std::string name = symbol.substr(0, dunder);
                std::string type_args = symbol.substr(dunder + 2);
                if (hash_pos != std::string::npos && hash_pos > dunder)
                    type_args = type_args.substr(0, hash_pos - dunder - 2);
                std::cout << name << "[" << type_args << "]\n";
            } else {
                std::cout << symbol << "\n";
            }
        }
        return 0;
    }

    TML_LOG_ERROR("cli",
                  "Unknown command '" << command << "'. Run 'tml --help' for usage information.");
    return 1;
}

} // namespace tml::cli

// Entry point wrapper (outside namespace)
int tml_main(int argc, char* argv[]) {
    return tml::cli::tml_main(argc, argv);
}
