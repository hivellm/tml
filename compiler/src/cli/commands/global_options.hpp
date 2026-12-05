//! # Global Command-Line Options
//!
//! The options that are read BEFORE a subcommand starts, so every subcommand
//! must let them pass.
//!
//! Where they are really read:
//! - `compiler/src/cli/dispatcher.cpp`, `tml_main`: the pre-pass at the top reads
//!   `--no-color` and `--non-interactive` (terminal mode) and `--verbose` / `-v`
//!   (global verbose flag).
//! - `compiler/src/log/log_init.cpp`, `parse_log_options`: reads `--log-level=`,
//!   `--log-filter=`, `--log-file=`, `--log-format=`, `-q`, `--quiet`,
//!   `--verbose`, `-v`, `-vv` and `-vvv` over the whole command line.
//!
//! Those two passes stay separate chains. This list is what a subcommand asks
//! when its own parser meets an option it does not handle: if
//! `is_global_option` is true the option is not an error, because it was
//! already consumed. Keep the list equal to what the two places above read.

#pragma once

#include <span>
#include <string>
#include <string_view>

namespace tml::cli {

/// One option read before the subcommand starts.
struct GlobalOptionSpec {
    const char* spelling;
    bool takes_value; ///< Written as `spelling=VALUE`
    const char* help; ///< One-line description
};

/// Every global option, in the order the help prints them.
[[nodiscard]] std::span<const GlobalOptionSpec> global_option_specs();

/// True when `arg` is a global option (`--no-color`, `--log-level=debug`, ...).
[[nodiscard]] bool is_global_option(std::string_view arg);

/// Message for an argument that a subcommand's parser did not handle.
///
/// `arg` that starts with `-` gives "Unknown option '<arg>' for 'tml <command>'";
/// anything else gives "Unexpected argument '<arg>' for 'tml <command>'". Both
/// end with `how_to_see_options`.
[[nodiscard]] std::string unexpected_argument_message(std::string_view command,
                                                      std::string_view arg,
                                                      std::string_view how_to_see_options);

} // namespace tml::cli
