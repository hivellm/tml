TML_MODULE("compiler")

//! # Global Command-Line Options
//!
//! The list of options read before a subcommand starts. See
//! `global_options.hpp` for where they are consumed.

#include "global_options.hpp"

namespace tml::cli {

namespace {

const GlobalOptionSpec kGlobalOptions[] = {
    {"--verbose", false, "Verbose output"},
    {"-v", false, "Verbose output"},
    {"-vv", false, "Debug log level"},
    {"-vvv", false, "Trace log level"},
    {"-q", false, "Only log errors"},
    {"--quiet", false, "Only log errors"},
    {"--no-color", false, "Disable colored output"},
    {"--non-interactive", false, "Never prompt or redraw the terminal"},
    {"--log-level", true, "Log level: error, warn, info, debug or trace"},
    {"--log-filter", true, "Per-module log filter, for example test=debug"},
    {"--log-file", true, "Write the log to a file"},
    {"--log-format", true, "Log format: json or text"},
};

} // namespace

std::span<const GlobalOptionSpec> global_option_specs() {
    return std::span<const GlobalOptionSpec>(kGlobalOptions);
}

bool is_global_option(std::string_view arg) {
    // The logger (log_init.cpp) accepts any run of `v` after one dash: -v, -vv, -vvv, -vvvv...
    if (arg.size() >= 2 && arg[0] == '-' &&
        arg.find_first_not_of('v', 1) == std::string_view::npos) {
        return true;
    }
    for (const auto& spec : kGlobalOptions) {
        std::string_view spelling = spec.spelling;
        if (!spec.takes_value) {
            if (arg == spelling) {
                return true;
            }
        } else if (arg.size() > spelling.size() + 1 && arg.starts_with(spelling) &&
                   arg[spelling.size()] == '=') {
            return true;
        }
    }
    return false;
}

std::string unexpected_argument_message(std::string_view command, std::string_view arg,
                                        std::string_view how_to_see_options) {
    std::string message = arg.starts_with('-') ? "Unknown option '" : "Unexpected argument '";
    message += arg;
    message += "' for 'tml ";
    message += command;
    message += "'. ";
    message += how_to_see_options;
    return message;
}

} // namespace tml::cli
