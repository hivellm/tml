// Tests for the `tml test` option table and parser.
// Covers: cli/commands/cmd_test_args.cpp (parse_test_args, print_test_help)
//
// Regression: `tml test` used to drop every option it did not know, so
// `tml test --help` started the full run (review G-086). The parser must refuse
// unknown options, answer --help without side effects, and never throw.

#include "cli/commands/cmd_test_args.hpp"
#include "cli/commands/global_options.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <string>
#include <vector>

using tml::cli::parse_test_args;
using tml::cli::print_test_help;
using tml::cli::test_option_specs;
using tml::cli::TestArgsResult;
using tml::cli::TestOptionSpec;
using tml::cli::TestOptionValue;

namespace {

/// Parses an argument list.
TestArgsResult parse(const std::vector<std::string>& args) {
    return parse_test_args(args);
}

/// The text printed by `tml test --help`.
std::string help_text() {
    std::ostringstream out;
    print_test_help(out);
    return out.str();
}

/// Builds the argument list that passes `spelling` to `spec` with a valid value.
std::vector<std::string> args_for(const TestOptionSpec& spec, const char* spelling) {
    switch (spec.value) {
    case TestOptionValue::None:
        return {spelling};
    case TestOptionValue::Inline:
        return {std::string(spelling) + "=" + spec.example};
    case TestOptionValue::InlineOrNext:
        return {spelling, spec.example};
    }
    return {};
}

} // namespace

// ---------------------------------------------------------------------------
// Refusing unknown input
// ---------------------------------------------------------------------------

TEST(TestArgs, UnknownLongOptionIsAnErrorNamingTheOption) {
    auto r = parse({"--bogus"});
    EXPECT_FALSE(r.ok());
    EXPECT_FALSE(r.show_help);
    EXPECT_NE(r.error.find("'--bogus'"), std::string::npos) << r.error;
    EXPECT_NE(r.error.find("--help"), std::string::npos) << r.error;
}

TEST(TestArgs, UnknownShortOptionIsAnError) {
    auto r = parse({"-z"});
    EXPECT_NE(r.error.find("'-z'"), std::string::npos) << r.error;
}

TEST(TestArgs, LoneDashIsAnError) {
    EXPECT_FALSE(parse({"-"}).ok());
}

TEST(TestArgs, UnknownOptionWithValueIsAnError) {
    auto r = parse({"--bogus=1"});
    EXPECT_NE(r.error.find("'--bogus=1'"), std::string::npos) << r.error;
}

TEST(TestArgs, PrefixOfAKnownOptionIsAnError) {
    EXPECT_FALSE(parse({"--cover"}).ok());
    EXPECT_FALSE(parse({"--no-cach"}).ok());
}

TEST(TestArgs, FlagWithAValueIsAnError) {
    EXPECT_FALSE(parse({"--no-cache=1"}).ok());
}

TEST(TestArgs, EmptyArgumentIsAnError) {
    EXPECT_FALSE(parse({""}).ok());
}

TEST(TestArgs, UnknownOptionStopsAtTheFirstError) {
    auto r = parse({"--no-cache", "--bogus", "--coverage"});
    EXPECT_FALSE(r.ok());
    EXPECT_NE(r.error.find("'--bogus'"), std::string::npos);
}

// ---------------------------------------------------------------------------
// --help
// ---------------------------------------------------------------------------

TEST(TestArgs, HelpIsRecognized) {
    for (const char* spelling : {"--help", "-h"}) {
        auto r = parse({spelling});
        EXPECT_TRUE(r.show_help) << spelling;
        EXPECT_TRUE(r.error.empty()) << spelling;
        EXPECT_FALSE(r.ok()) << spelling;
    }
}

TEST(TestArgs, HelpWinsOverAnUnknownOption) {
    auto r = parse({"--bogus", "--help"});
    EXPECT_TRUE(r.show_help);
    EXPECT_TRUE(r.error.empty());
}

TEST(TestArgs, HelpWinsOverOtherOptionsAndPatterns) {
    auto r = parse({"core/str", "--no-cache", "-h"});
    EXPECT_TRUE(r.show_help);
    EXPECT_TRUE(r.error.empty());
}

TEST(TestArgs, HelpTextListsEverySpellingOfTheTable) {
    std::string text = help_text();
    for (const auto& spec : test_option_specs()) {
        for (const char* const* sp = spec.spellings; *sp != nullptr; ++sp) {
            EXPECT_NE(text.find(*sp), std::string::npos) << *sp;
        }
        EXPECT_NE(text.find(spec.help), std::string::npos) << spec.help;
    }
}

TEST(TestArgs, HelpTextStartsWithUsage) {
    EXPECT_EQ(help_text().rfind("Usage: tml test", 0), 0u);
}

// ---------------------------------------------------------------------------
// Positional patterns
// ---------------------------------------------------------------------------

TEST(TestArgs, NoArgumentsGivesDefaults) {
    auto r = parse({});
    EXPECT_TRUE(r.ok());
    EXPECT_TRUE(r.options.patterns.empty());
    EXPECT_EQ(r.options.timeout_seconds, 30);
    EXPECT_TRUE(r.options.fail_fast);
    EXPECT_TRUE(r.options.suite_mode);
    EXPECT_FALSE(r.options.no_cache);
}

TEST(TestArgs, PositionalArgumentsArePatterns) {
    auto r = parse({"lib/core/tests", "compiler/tests/borrow", "--no-cache", "str"});
    EXPECT_TRUE(r.ok());
    ASSERT_EQ(r.options.patterns.size(), 3u);
    EXPECT_EQ(r.options.patterns[0], "lib/core/tests");
    EXPECT_EQ(r.options.patterns[1], "compiler/tests/borrow");
    EXPECT_EQ(r.options.patterns[2], "str");
    EXPECT_TRUE(r.options.no_cache);
}

// ---------------------------------------------------------------------------
// Every option of the table
// ---------------------------------------------------------------------------

TEST(TestArgs, EverySpellingOfEveryRowParses) {
    for (const auto& spec : test_option_specs()) {
        for (const char* const* sp = spec.spellings; *sp != nullptr; ++sp) {
            auto r = parse(args_for(spec, *sp));
            if (std::string(spec.spellings[0]) == "--help") {
                // The help row is not an option to apply: it asks for the usage.
                EXPECT_TRUE(r.show_help) << *sp;
                EXPECT_TRUE(r.error.empty()) << *sp << ": " << r.error;
            } else {
                EXPECT_TRUE(r.ok()) << *sp << ": " << r.error;
            }
        }
    }
}

TEST(TestArgs, OptionsNothingReadsAreRefused) {
    // Their fields had no reader (cmd_test.cpp never used them), so accepting
    // them was the silent drop this task removes.
    for (const char* option :
         {"--nocapture", "--bench", "--fuzz", "--fuzz-duration=5", "--fuzz-max-len=5", "--corpus=c",
          "--crashes=c", "--save-baseline=b", "--compare=b", "--new-runner", "--backend=llvm",
          "--feature=x"}) {
        auto r = parse({option});
        EXPECT_FALSE(r.ok()) << option;
        EXPECT_NE(r.error.find("Unknown option"), std::string::npos) << option << ": " << r.error;
    }
}

TEST(TestArgs, EveryValuedOptionRefusesAMissingOrEmptyValue) {
    for (const auto& spec : test_option_specs()) {
        if (spec.value == TestOptionValue::None) {
            continue;
        }
        std::string name = spec.spellings[0];
        EXPECT_FALSE(parse({name}).ok()) << name << " without a value";
        EXPECT_FALSE(parse({name + "="}).ok()) << name << "= with an empty value";
    }
}

TEST(TestArgs, EveryNumericOptionRefusesBadNumbersWithoutThrowing) {
    for (const auto& spec : test_option_specs()) {
        if (spec.value != TestOptionValue::Inline || std::string(spec.value_name) != "N") {
            continue;
        }
        std::string name = spec.spellings[0];
        for (const char* bad : {"abc", "-1", "1x", "99999999999999999999", " 5"}) {
            TestArgsResult r;
            EXPECT_NO_THROW(r = parse({name + "=" + bad})) << name << "=" << bad;
            EXPECT_FALSE(r.ok()) << name << "=" << bad;
            EXPECT_NE(r.error.find(name), std::string::npos) << r.error;
        }
    }
}

TEST(TestArgs, FlagsSetTheirFields) {
    auto r = parse({"--verbose", "--quiet", "--release", "--no-color", "--coverage",
                    "--coverage-source", "--no-check-leaks", "--profile", "--no-fail-fast",
                    "--list-suites", "--no-suite", "--unified", "--debug-layers"});
    ASSERT_TRUE(r.ok()) << r.error;
    const auto& o = r.options;
    EXPECT_TRUE(o.verbose);
    EXPECT_TRUE(o.quiet);
    EXPECT_TRUE(o.release);
    EXPECT_TRUE(o.no_color);
    EXPECT_TRUE(o.coverage);
    EXPECT_TRUE(o.coverage_source);
    EXPECT_FALSE(o.check_leaks);
    EXPECT_TRUE(o.profile);
    EXPECT_FALSE(o.fail_fast);
    EXPECT_TRUE(o.list_suites);
    EXPECT_FALSE(o.suite_mode);
    EXPECT_TRUE(o.unified_binary);
    EXPECT_TRUE(o.debug_layers);
}

TEST(TestArgs, ShortSpellingsMatchTheLongOnes) {
    EXPECT_TRUE(parse({"-v"}).options.verbose);
    EXPECT_TRUE(parse({"-q"}).options.quiet);
    EXPECT_TRUE(parse({"-x"}).options.fail_fast);
}

TEST(TestArgs, NoCacheSpellings) {
    for (const char* spelling : {"--no-cache", "--no-cache!", "--force-no-cache"}) {
        EXPECT_TRUE(parse({spelling}).options.no_cache) << spelling;
    }
}

TEST(TestArgs, SuiteModeCanBeSetBackAndForth) {
    EXPECT_TRUE(parse({"--no-suite", "--suite-mode"}).options.suite_mode);
    EXPECT_FALSE(parse({"--suite-mode", "--no-suite"}).options.suite_mode);
}

TEST(TestArgs, ValuedOptionsSetTheirFields) {
    auto r = parse({"--coverage-output=cov.html", "--coverage-source-dir=covdir",
                    "--log=run.json", "--test-threads=3", "--timeout=45",
                    "--per-test-timeout=2500", "--max-compile=7", "--output=junit:r.xml"});
    ASSERT_TRUE(r.ok()) << r.error;
    const auto& o = r.options;
    EXPECT_EQ(o.coverage_output, "cov.html");
    EXPECT_EQ(o.coverage_source_dir, "covdir");
    EXPECT_EQ(o.log_path, "run.json");
    EXPECT_EQ(o.test_threads, 3);
    EXPECT_EQ(o.timeout_seconds, 45);
    EXPECT_EQ(o.per_test_timeout_ms, 2500);
    EXPECT_EQ(o.max_compile_suites, 7);
    EXPECT_EQ(o.output_dir, "junit:r.xml");
}

TEST(TestArgs, ImpliedOptions) {
    auto cov = parse({"--coverage-output=x.html"});
    EXPECT_TRUE(cov.options.coverage);

    auto src = parse({"--coverage-source-dir=d"});
    EXPECT_TRUE(src.options.coverage_source);

    auto log = parse({"--log=x.json"});
    EXPECT_TRUE(log.options.verbose);
}

TEST(TestArgs, SuiteGroupAndFilterAreRepeatable) {
    auto r = parse({"--suite=core/str", "--group=std/json", "--filter=a", "--filter", "b"});
    ASSERT_TRUE(r.ok()) << r.error;
    ASSERT_EQ(r.options.suite_filters.size(), 2u);
    EXPECT_EQ(r.options.suite_filters[0], "core/str");
    EXPECT_EQ(r.options.suite_filters[1], "std/json");
    ASSERT_EQ(r.options.patterns.size(), 2u);
    EXPECT_EQ(r.options.patterns[0], "a");
    EXPECT_EQ(r.options.patterns[1], "b");
}

TEST(TestArgs, SuiteAndGroupTakeAnInlineOrNextValue) {
    // Agents call `tml test --suite core/str`.
    auto r = parse({"--suite", "core/str", "--group", "std/json"});
    ASSERT_TRUE(r.ok()) << r.error;
    ASSERT_EQ(r.options.suite_filters.size(), 2u);
    EXPECT_EQ(r.options.suite_filters[0], "core/str");
    EXPECT_EQ(r.options.suite_filters[1], "std/json");
    EXPECT_TRUE(r.options.patterns.empty());
}

TEST(TestArgs, FilterOrSuiteWithoutAValueAtTheEndIsAnError) {
    auto filter = parse({"--filter"});
    EXPECT_FALSE(filter.ok());
    EXPECT_NE(filter.error.find("--filter"), std::string::npos);
    EXPECT_FALSE(parse({"--no-cache", "--suite"}).ok());
}

TEST(TestArgs, StageOverrides) {
    auto r = parse({"--stage=parser:cpp", "--stage=lexer:tml"});
    ASSERT_TRUE(r.ok()) << r.error;
    EXPECT_EQ(r.options.stage_overrides.at("parser"), "cpp");
    EXPECT_EQ(r.options.stage_overrides.at("lexer"), "tml");
}

TEST(TestArgs, InvalidStageIsAnError) {
    EXPECT_FALSE(parse({"--stage=parser"}).ok());
    EXPECT_FALSE(parse({"--stage=parser:rust"}).ok());
    EXPECT_FALSE(parse({"--stage=:cpp"}).ok());
}

TEST(TestArgs, InvalidOutputIsAnError) {
    EXPECT_FALSE(parse({"--output=xml:r.xml"}).ok());
    EXPECT_FALSE(parse({"--output=json"}).ok());
    EXPECT_FALSE(parse({"--output=json:"}).ok());
}

TEST(TestArgs, PoloniusIsReportedNotApplied) {
    EXPECT_TRUE(parse({"--polonius"}).polonius);
    EXPECT_FALSE(parse({}).polonius);
}

// ---------------------------------------------------------------------------
// Options read before the command starts
// ---------------------------------------------------------------------------

TEST(TestArgs, GlobalOptionsAreAcceptedAndChangeNothing) {
    auto r = parse({"--non-interactive", "-vv", "-vvv", "--log-level=debug",
                    "--log-filter=test=debug", "--log-file=l.txt", "--log-format=json"});
    ASSERT_TRUE(r.ok()) << r.error;
    EXPECT_TRUE(r.options.patterns.empty());
    EXPECT_FALSE(r.options.verbose);
    EXPECT_EQ(r.options.log_path, "");
}

TEST(TestArgs, EveryGlobalOptionIsAcceptedByTheTestParser) {
    for (const auto& spec : tml::cli::global_option_specs()) {
        std::string arg = spec.spelling;
        if (spec.takes_value) {
            arg += "=x";
        }
        auto r = parse({arg});
        EXPECT_TRUE(r.ok()) << arg << ": " << r.error;
    }
}

TEST(TestArgs, HelpTextListsTheGlobalOptions) {
    std::string text = help_text();
    EXPECT_NE(text.find("Global options"), std::string::npos);
    for (const auto& spec : tml::cli::global_option_specs()) {
        EXPECT_NE(text.find(spec.spelling), std::string::npos) << spec.spelling;
        EXPECT_NE(text.find(spec.help), std::string::npos) << spec.help;
    }
}

// ---------------------------------------------------------------------------
// Global options (global_options.hpp)
// ---------------------------------------------------------------------------

TEST(GlobalOptions, FlagsMatchExactlyAndValuedOptionsNeedAValue) {
    EXPECT_TRUE(tml::cli::is_global_option("--no-color"));
    EXPECT_TRUE(tml::cli::is_global_option("-vv"));
    EXPECT_TRUE(tml::cli::is_global_option("--log-level=debug"));
    EXPECT_FALSE(tml::cli::is_global_option("--log-level"));
    EXPECT_FALSE(tml::cli::is_global_option("--log-level="));
    EXPECT_FALSE(tml::cli::is_global_option("--no-color=1"));
    EXPECT_FALSE(tml::cli::is_global_option("--bogus"));
    EXPECT_FALSE(tml::cli::is_global_option("-vx"));
    EXPECT_TRUE(tml::cli::is_global_option("-vvvv")); // the logger accepts any run of v
    EXPECT_TRUE(tml::cli::is_global_option("-vvvvvvvv"));
    EXPECT_FALSE(tml::cli::is_global_option("-"));
    EXPECT_FALSE(tml::cli::is_global_option("-V"));
    EXPECT_FALSE(tml::cli::is_global_option(""));
    EXPECT_FALSE(tml::cli::is_global_option("file.tml"));
}

TEST(GlobalOptions, ListMatchesWhatTheDispatcherAndLoggerRead) {
    // The options read in dispatcher.cpp (tml_main) and log_init.cpp.
    for (const char* option : {"--verbose", "-v", "-vv", "-vvv", "-q", "--quiet", "--no-color",
                               "--non-interactive", "--log-level=a", "--log-filter=a",
                               "--log-file=a", "--log-format=a"}) {
        EXPECT_TRUE(tml::cli::is_global_option(option)) << option;
    }
}

TEST(GlobalOptions, UnexpectedArgumentMessageNamesTheArgumentAndTheCommand) {
    auto option = tml::cli::unexpected_argument_message("fmt", "--bogus", "See the usage.");
    EXPECT_NE(option.find("Unknown option '--bogus'"), std::string::npos) << option;
    EXPECT_NE(option.find("'tml fmt'"), std::string::npos) << option;
    EXPECT_NE(option.find("See the usage."), std::string::npos) << option;

    auto positional = tml::cli::unexpected_argument_message("check", "b.tml", "Usage.");
    EXPECT_NE(positional.find("Unexpected argument 'b.tml'"), std::string::npos) << positional;
}

// ---------------------------------------------------------------------------
// The callers found in the repository (task phase0p, item 1.1)
// ---------------------------------------------------------------------------

TEST(TestArgs, TheMcpTestToolCommandLineParses) {
    auto r = parse({"lib/core/tests", "--filter=str", "--suite=core/str", "--release", "--coverage",
                    "--profile", "--verbose", "--no-cache", "--no-fail-fast", "--debug-layers"});
    EXPECT_TRUE(r.ok()) << r.error;
}

TEST(TestArgs, TheShellTestCommandLinesParse) {
    EXPECT_TRUE(parse({"--suite=compiler/dispfix", "--no-cache", "--no-fail-fast", "--no-color",
                       "--output=json:out.jsonl", "--no-suite"})
                    .ok());
    EXPECT_TRUE(parse({"--suite=compiler/borrow", "--list-suites", "--no-color", "--coverage"}).ok());
    EXPECT_TRUE(parse({"compiler/tests/determinism", "--no-suite"}).ok());
}
