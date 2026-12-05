//! # Test Command Argument Table
//!
//! One table describes every option of `tml test`. The parser and the help
//! text are both generated from it, so they cannot drift apart.
//!
//! ## Behaviour
//!
//! | Input                          | Result                                         |
//! |--------------------------------|------------------------------------------------|
//! | Known option                   | Applied to `TestOptions`                       |
//! | `--help`, `-h` (anywhere)      | `show_help` is set, nothing else is reported   |
//! | Unknown option (starts with -) | `error` names the option and points to --help  |
//! | Missing or invalid value       | `error` names the option, never an exception   |
//! | Argument not starting with `-` | Test path pattern                              |
//!
//! Options read before the command starts (`global_options.hpp`) are accepted
//! and ignored.
//!
//! The parser has no side effects: it prints nothing, does not exit and does
//! not touch process-wide state, so it can be called from a unit test.

#pragma once

#include "cmd_test.hpp"

#include <iosfwd>
#include <span>
#include <string>
#include <vector>

namespace tml::cli {

/// How an option takes its value.
enum class TestOptionValue {
    None,         ///< Flag: `--name`
    Inline,       ///< `--name=VALUE`
    InlineOrNext, ///< `--name=VALUE` or `--name VALUE`
};

/// Outcome of parsing the arguments after `tml test`.
struct TestArgsResult {
    TestOptions options;
    bool polonius = false;  ///< `--polonius` was given (applied by the caller, not the parser)
    bool show_help = false; ///< `--help` or `-h` was given: print the usage and run nothing
    std::string error;      ///< Non-empty when parsing failed; includes a pointer to `--help`

    /// True when the arguments were valid and no help was requested.
    [[nodiscard]] bool ok() const {
        return error.empty() && !show_help;
    }
};

/// One row of the option table.
struct TestOptionSpec {
    /// Accepted spellings, first is the primary one; terminated by `nullptr`.
    const char* spellings[4];
    TestOptionValue value;
    const char* value_name; ///< Placeholder shown in the help (`nullptr` for flags)
    const char* example;    ///< A valid value (`nullptr` for flags); used by the tests
    const char* help;       ///< One-line description
    /// Applies the option. `value` is empty for flags. Returns false and sets
    /// `error` (a short reason) when the value is invalid.
    bool (*apply)(TestArgsResult& out, const std::string& value, std::string& error);
};

/// Every option accepted by `tml test`, in the order the help prints them.
[[nodiscard]] std::span<const TestOptionSpec> test_option_specs();

/// Parses the arguments that follow `tml test` (not including `tml test`).
[[nodiscard]] TestArgsResult parse_test_args(const std::vector<std::string>& args);

/// Prints the usage, one line per option, and the global options; all
/// generated from the tables.
void print_test_help(std::ostream& out);

} // namespace tml::cli
