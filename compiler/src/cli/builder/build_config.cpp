TML_MODULE("compiler")

//! # Build Configuration and Manifest Parsing
//!
//! This file implements tml.toml manifest parsing and validation.
//!
//! ## Manifest Structure
//!
//! ```toml
//! [package]
//! name = "myproject"
//! version = "1.0.0"
//! edition = "2024"
//!
//! [lib]
//! path = "src/lib.tml"
//! lib-type = ["rlib"]
//!
//! [[bin]]
//! name = "myapp"
//! path = "src/main.tml"
//!
//! [dependencies]
//! mylib = { path = "../mylib" }
//!
//! [build]
//! optimization-level = 3
//! ```
//!
//! ## TOML Parser
//!
//! `SimpleTomlParser` is a lightweight TOML parser supporting:
//! - Section headers: `[package]`, `[[bin]]`
//! - Key-value pairs: `name = "value"`
//! - String arrays: `["item1", "item2"]`
//! - Inline tables: `{ key = "value" }`
//! - Comments: `# comment`

#include "build_config.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <fstream>
#include <regex>
#include <sstream>

namespace tml::cli {

// ============================================================================
// Validation Functions
// ============================================================================

bool is_valid_semver(const std::string& version) {
    // Simple semver validation: MAJOR.MINOR.PATCH
    std::regex semver_regex(R"(^\d+\.\d+\.\d+(-[0-9A-Za-z-]+)?(\+[0-9A-Za-z-]+)?$)");
    return std::regex_match(version, semver_regex);
}

bool is_valid_package_name(const std::string& name) {
    if (name.empty())
        return false;

    // Must start with lowercase letter
    if (!std::islower(name[0]))
        return false;

    // Can contain lowercase, digits, hyphens, underscores
    for (char c : name) {
        if (!std::islower(c) && !std::isdigit(c) && c != '-' && c != '_') {
            return false;
        }
    }

    return true;
}

// ============================================================================
// PackageInfo
// ============================================================================

bool PackageInfo::validate() const {
    if (name.empty())
        return false;
    if (!is_valid_package_name(name))
        return false;
    if (version.empty())
        return false;
    if (!is_valid_semver(version))
        return false;
    if (edition != "2024")
        return false; // Only 2024 supported currently
    return true;
}

// ============================================================================
// LibConfig
// ============================================================================

bool LibConfig::validate() const {
    if (path.empty())
        return false;

    // Validate lib types
    for (const auto& type : lib_types) {
        if (type != "rlib" && type != "lib" && type != "dylib") {
            return false;
        }
    }

    return true;
}

// ============================================================================
// BinConfig
// ============================================================================

bool BinConfig::validate() const {
    return !name.empty() && !path.empty();
}

// ============================================================================
// Dependency
// ============================================================================

bool Dependency::validate() const {
    if (name.empty())
        return false;

    // Must be exactly one of: version, path, or git
    int count = 0;
    if (!version.empty())
        count++;
    if (!path.empty())
        count++;
    if (!git.empty())
        count++;

    if (count != 1)
        return false;

    // If version dependency, validate semver constraint
    if (!version.empty()) {
        // Allow semver constraints: ^1.2.0, ~1.2.3, >=1.0.0, <2.0.0, 1.2.3
        // For now, just check it's not empty (full validation complex)
        return !version.empty();
    }

    return true;
}

// ============================================================================
// BuildSettings
// ============================================================================

bool BuildSettings::validate() const {
    // 0-3: O0-O3, 4: Os, 5: Oz
    return optimization_level >= 0 && optimization_level <= 5;
}

// ============================================================================
// ProfileConfig
// ============================================================================

bool ProfileConfig::validate() const {
    if (name != "debug" && name != "release")
        return false;
    return settings.validate();
}

// ============================================================================
// Manifest
// ============================================================================

bool Manifest::validate() const {
    if (!package.validate())
        return false;

    if (lib && !lib->validate())
        return false;

    for (const auto& bin : bins) {
        if (!bin.validate())
            return false;
    }

    for (const auto& [name, dep] : dependencies) {
        if (!dep.validate())
            return false;
    }

    if (!build.validate())
        return false;

    for (const auto& [name, profile] : profiles) {
        if (!profile.validate())
            return false;
    }

    return true;
}

BuildSettings Manifest::get_build_settings(const std::string& profile_name) const {
    auto it = profiles.find(profile_name);
    if (it != profiles.end()) {
        return it->second.settings;
    }
    return build;
}

std::string ManifestError::format() const {
    std::string text = "error: " + path.string();
    if (line > 0) {
        text += ":" + std::to_string(line) + ":" + std::to_string(column);
    }
    return text + ": " + message;
}

ManifestLoadResult Manifest::from_text(const std::string& content, const fs::path& path) {
    SimpleTomlParser parser(content);
    ManifestLoadResult result;
    result.manifest = parser.parse();
    if (!result.manifest) {
        ManifestError error = parser.error().value_or(ManifestError{{}, 0, 0, "invalid manifest"});
        error.path = path;
        result.error = std::move(error);
    }
    return result;
}

ManifestLoadResult Manifest::read(const fs::path& path) {
    std::error_code ec;
    bool exists = fs::exists(path, ec);
    if (ec) {
        return {std::nullopt, ManifestError{path, 0, 0, "cannot access file: " + ec.message()}};
    }
    if (!exists) {
        return {};
    }

    std::ifstream file(path);
    if (!file) {
        return {std::nullopt, ManifestError{path, 0, 0, "cannot open file"}};
    }

    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (file.bad()) {
        return {std::nullopt, ManifestError{path, 0, 0, "cannot read file"}};
    }

    return from_text(content, path);
}

ManifestLoadResult Manifest::read_from_current_dir() {
    return read(fs::current_path() / "tml.toml");
}

// ============================================================================
// SimpleTomlParser
// ============================================================================

SimpleTomlParser::SimpleTomlParser(const std::string& content)
    : content_(content), pos_(0), line_start_(0), line_(1) {
    // A UTF-8 byte order mark is not part of the text.
    if (content_.compare(0, 3, "\xEF\xBB\xBF") == 0) {
        pos_ = 3;
        line_start_ = 3;
    }
}

void SimpleTomlParser::skip_whitespace() {
    // The cast keeps bytes above 127 (UTF-8 text) valid arguments of isspace.
    while (!is_eof() && std::isspace(static_cast<unsigned char>(peek()))) {
        advance();
    }
}

void SimpleTomlParser::skip_trivia() {
    skip_whitespace();
    skip_comment();
}

void SimpleTomlParser::skip_comment() {
    // A comment runs to the end of its line. Consume every consecutive comment
    // line and the whitespace between them: callers pair skip_whitespace() with
    // skip_comment() and expect to land on the next token, however many comment
    // lines precede it.
    while (peek() == '#') {
        while (!is_eof() && peek() != '\n') {
            advance();
        }
        skip_whitespace();
    }
}

char SimpleTomlParser::advance() {
    if (is_eof())
        return '\0';
    // The only place the cursor moves, so line and column stay right even for
    // newlines inside strings.
    char c = content_[pos_++];
    if (c == '\n') {
        line_++;
        line_start_ = pos_;
    }
    return c;
}

std::string SimpleTomlParser::parse_identifier() {
    std::string result;
    while (!is_eof() && (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_' ||
                         peek() == '-')) {
        result += advance();
    }
    return result;
}

std::optional<std::string> SimpleTomlParser::parse_key_equals(const std::string& context) {
    Position key_position = here();
    std::string key = parse_identifier();
    if (key.empty()) {
        set_empty_key_error(key_position);
        return std::nullopt;
    }

    Position after_key = here();
    skip_whitespace();
    if (peek() != '=') {
        // Reported at the end of the key, not where skip_whitespace() stopped,
        // which can be on a later line.
        set_error_at(after_key, "Expected '=' after key '" + key + "' in " + context);
        return std::nullopt;
    }
    advance();
    skip_whitespace();
    return key;
}

void SimpleTomlParser::skip_value(ValueContext context) {
    char c = peek();
    if (c == '"' || c == '\'') {
        parse_string();
    } else if (c == '[' || c == '{') {
        skip_balanced();
    } else if (context == ValueContext::InlineTable) {
        // Bare value (true, 3, 3.5): ends at a separator, a comment or whitespace.
        Position start = here();
        while (!is_eof() && !std::isspace(static_cast<unsigned char>(peek())) && peek() != ',' &&
               peek() != '}' && peek() != ']' && peek() != '#') {
            advance();
        }
        if (here().column == start.column && here().line == start.line) {
            set_error_at(start, "Expected a value");
        }
    } else {
        // Bare value on a line: skip to the end of the line.
        while (!is_eof() && peek() != '\n' && peek() != '\r') {
            advance();
        }
    }
}

void SimpleTomlParser::skip_balanced() {
    const Position opener = here();
    const bool is_array = peek() == '[';
    std::string closers; // the closing bracket each open bracket still waits for

    while (!is_eof()) {
        char c = peek();
        if (c == '"' || c == '\'') {
            parse_string();
            if (error_)
                return;
            continue;
        }
        if (c == '#') {
            while (!is_eof() && peek() != '\n') {
                advance();
            }
            continue;
        }
        if (c == '[' || c == '{') {
            closers.push_back(c == '[' ? ']' : '}');
        } else if (c == ']' || c == '}') {
            if (closers.empty() || closers.back() != c) {
                set_error(std::string("Unexpected '") + c + "'");
                return;
            }
            closers.pop_back();
            advance();
            if (closers.empty())
                return;
            continue;
        }
        advance();
    }
    set_error_at(opener, is_array ? "Unterminated array" : "Unterminated inline table");
}

bool SimpleTomlParser::parse_inline_table(const std::function<void(const std::string&)>& on_key) {
    const Position open = here();
    advance(); // Skip '{'
    skip_trivia();

    while (true) {
        if (is_eof() || peek() == '[') {
            // End of file, or the next section header: the table never closed.
            set_error_at(open, "Unterminated inline table");
            return false;
        }
        if (peek() == '}') {
            advance();
            return true;
        }

        Position key_position = here();
        std::string key = parse_identifier();
        if (key.empty()) {
            set_empty_key_error(key_position);
            return false;
        }
        skip_whitespace();
        if (peek() != '=') {
            set_error_at(key_position, "Expected '=' after key '" + key + "' in inline table");
            return false;
        }
        advance();
        skip_whitespace();

        on_key(key);
        if (error_)
            return false;

        skip_trivia();
        if (peek() == ',') {
            advance();
            skip_trivia();
        } else if (peek() != '}') {
            set_error_at(open, "Unterminated inline table: expected ',' or '}' after a value");
            return false;
        }
    }
}

void SimpleTomlParser::skip_unknown_key_value() {
    Position key_position = here();
    std::string key;
    Position after_key = key_position;
    while (true) {
        Position part_position = here();
        if (peek() == '"' || peek() == '\'') {
            key += parse_string();
            if (error_)
                return;
        } else {
            std::string part = parse_identifier();
            if (part.empty()) {
                set_empty_key_error(part_position);
                return;
            }
            key += part;
        }
        after_key = here();
        skip_whitespace();
        if (peek() == '.') {
            key += '.';
            advance();
            skip_whitespace();
            continue;
        }
        break;
    }
    if (peek() != '=') {
        set_error_at(after_key, "Expected '=' after key '" + key + "'");
        return;
    }
    advance();
    skip_whitespace();
    skip_value(ValueContext::Line);
}

std::string SimpleTomlParser::parse_string() {
    const char quote = peek();
    if (quote != '"' && quote != '\'') {
        set_error("Expected string");
        return "";
    }
    const bool literal = quote == '\''; // 'text': no escapes
    Position string_start = here();
    advance(); // Skip opening quote

    std::string result;
    // A string ends at its closing quote; a raw newline before it means the
    // closing quote is missing (otherwise it would pair with a quote further down).
    while (!is_eof() && peek() != quote && peek() != '\n') {
        if (!literal && peek() == '\\') {
            advance();
            if (is_eof() || peek() == '\n')
                break;
            char escaped = advance();
            switch (escaped) {
            case 'n':
                result += '\n';
                break;
            case 't':
                result += '\t';
                break;
            case 'r':
                result += '\r';
                break;
            case '\\':
                result += '\\';
                break;
            case '"':
                result += '"';
                break;
            default:
                result += escaped;
                break;
            }
        } else {
            result += advance();
        }
    }

    if (peek() != quote) {
        set_error_at(string_start, "Unterminated string");
        return "";
    }
    advance(); // Skip closing quote

    return result;
}

std::optional<int> SimpleTomlParser::parse_number() {
    Position start = here();
    std::string digits;
    while (!is_eof() && std::isdigit(static_cast<unsigned char>(peek()))) {
        digits += advance();
    }
    if (digits.empty()) {
        set_error_at(start, "Expected a number");
        return std::nullopt;
    }

    int value = 0;
    auto [end, ec] = std::from_chars(digits.data(), digits.data() + digits.size(), value);
    if (ec != std::errc() || end != digits.data() + digits.size()) {
        set_error_at(start, "Number out of range: " + digits);
        return std::nullopt;
    }
    return value;
}

std::optional<bool> SimpleTomlParser::parse_boolean() {
    Position start = here();
    std::string value = parse_identifier();
    if (value == "true")
        return true;
    if (value == "false")
        return false;
    set_error_at(start, "Expected true or false");
    return std::nullopt;
}

std::vector<std::string> SimpleTomlParser::parse_string_array() {
    std::vector<std::string> result;

    if (peek() != '[') {
        set_error("Expected array");
        return result;
    }
    advance(); // Skip '['

    skip_whitespace();

    while (!is_eof() && peek() != ']') {
        size_t iter_start = pos_;
        skip_whitespace();
        skip_comment();

        if (peek() == '"' || peek() == '\'') {
            result.push_back(parse_string());
        }

        skip_whitespace();
        skip_comment();

        if (peek() == ',') {
            advance();
            skip_whitespace();
        }

        // Any character we cannot consume (stray token, lone '#'-less junk)
        // must not stall the loop forever.
        if (pos_ == iter_start && !is_eof() && peek() != ']') {
            set_error("Unexpected character in array");
            return result;
        }
    }

    if (peek() != ']') {
        set_error("Expected closing bracket");
        return result;
    }
    advance(); // Skip ']'

    return result;
}

void SimpleTomlParser::set_error(const std::string& message) {
    set_error_at(here(), message);
}

void SimpleTomlParser::set_error_at(Position position, const std::string& message) {
    if (error_) {
        return; // The first error is the cause; later ones are fallout.
    }
    error_ = ManifestError{{}, position.line, position.column, message};
}

void SimpleTomlParser::set_empty_key_error(Position position) {
    if (peek() == '=') {
        set_error_at(position, "Empty key before '='");
    } else if (is_eof()) {
        set_error_at(position, "Unexpected end of input");
    } else {
        set_error_at(position, std::string("Unexpected character '") + peek() + "'");
    }
}

std::optional<WorkspaceConfig> SimpleTomlParser::parse_workspace_section() {
    WorkspaceConfig ws;

    skip_whitespace();
    skip_comment();

    while (!is_eof() && peek() != '[') {
        skip_whitespace();
        skip_comment();

        if (peek() == '[' || is_eof())
            break;

        auto parsed_key = parse_key_equals("[workspace]");
        if (!parsed_key)
            return std::nullopt;
        const std::string& key = *parsed_key;

        if (key == "members") {
            ws.members = parse_string_array();
        } else {
            skip_value(ValueContext::Line);
        }

        skip_whitespace();
        skip_comment();
    }

    return ws;
}

std::optional<PackageInfo> SimpleTomlParser::parse_package_section() {
    PackageInfo info;

    skip_whitespace();
    skip_comment();

    while (!is_eof() && peek() != '[') {
        skip_whitespace();
        skip_comment();

        if (peek() == '[' || is_eof())
            break;

        auto parsed_key = parse_key_equals("[package]");
        if (!parsed_key)
            return std::nullopt;
        const std::string& key = *parsed_key;

        if (key == "name") {
            info.name = parse_string();
        } else if (key == "version") {
            info.version = parse_string();
        } else if (key == "edition") {
            info.edition = parse_string();
        } else if (key == "description") {
            info.description = parse_string();
        } else if (key == "license") {
            info.license = parse_string();
        } else if (key == "repository") {
            info.repository = parse_string();
        } else if (key == "authors") {
            info.authors = parse_string_array();
        } else {
            // Skip unknown key value (string, array, bool, number)
            skip_value(ValueContext::Line);
        }

        skip_whitespace();
        skip_comment();
    }

    return info;
}

std::optional<LibConfig> SimpleTomlParser::parse_lib_section() {
    LibConfig config;

    skip_whitespace();
    skip_comment();

    while (!is_eof() && peek() != '[') {
        skip_whitespace();
        skip_comment();

        if (peek() == '[' || is_eof())
            break;

        auto parsed_key = parse_key_equals("[lib]");
        if (!parsed_key)
            return std::nullopt;
        const std::string& key = *parsed_key;

        if (key == "path") {
            config.path = parse_string();
        } else if (key == "name") {
            config.name = parse_string();
        } else if (key == "lib-type") {
            config.lib_types = parse_string_array();
        } else if (key == "emit-header") {
            auto flag = parse_boolean();
            if (!flag)
                return std::nullopt;
            config.emit_header = *flag;
        } else {
            skip_value(ValueContext::Line);
        }

        skip_whitespace();
        skip_comment();
    }

    return config;
}

std::optional<BinConfig> SimpleTomlParser::parse_bin_section() {
    BinConfig config;

    skip_whitespace();
    skip_comment();

    while (!is_eof() && peek() != '[') {
        skip_whitespace();
        skip_comment();

        if (peek() == '[' || is_eof())
            break;

        auto parsed_key = parse_key_equals("[[bin]]");
        if (!parsed_key)
            return std::nullopt;
        const std::string& key = *parsed_key;

        if (key == "name") {
            config.name = parse_string();
        } else if (key == "path") {
            config.path = parse_string();
        } else {
            skip_value(ValueContext::Line);
        }

        skip_whitespace();
        skip_comment();
    }

    return config;
}

std::map<std::string, Dependency> SimpleTomlParser::parse_dependencies_section() {
    std::map<std::string, Dependency> deps;

    skip_whitespace();
    skip_comment();

    while (!is_eof() && peek() != '[') {
        skip_whitespace();
        skip_comment();

        if (peek() == '[' || is_eof())
            break;

        auto parsed_name = parse_key_equals("[dependencies]");
        if (!parsed_name)
            return deps;
        const std::string name = *parsed_name;

        Dependency dep;
        dep.name = name;

        if (peek() == '"' || peek() == '\'') {
            // Simple version string
            dep.version = parse_string();
        } else if (peek() == '{') {
            // Inline table: { path = "...", version = "..." }, possibly over
            // several lines and with comments. Keys the reader does not know
            // (optional = true, features = [...]) are skipped.
            bool closed = parse_inline_table([&](const std::string& key) {
                if (key == "version" || key == "path" || key == "git" || key == "tag") {
                    std::string value = parse_string();
                    if (key == "version") {
                        dep.version = value;
                    } else if (key == "path") {
                        dep.path = value;
                    } else if (key == "git") {
                        dep.git = value;
                    } else {
                        dep.tag = value;
                    }
                } else {
                    skip_value(ValueContext::InlineTable);
                }
            });
            if (!closed)
                return deps;
        } else {
            set_error("Expected a version string or an inline table for dependency '" + name +
                      "'");
            return deps;
        }

        deps[name] = dep;

        skip_whitespace();
        skip_comment();
    }

    return deps;
}

std::optional<BuildSettings> SimpleTomlParser::parse_build_section() {
    BuildSettings settings;

    skip_whitespace();
    skip_comment();

    while (!is_eof() && peek() != '[') {
        skip_whitespace();
        skip_comment();

        if (peek() == '[' || is_eof())
            break;

        auto parsed_key = parse_key_equals("[build]");
        if (!parsed_key)
            return std::nullopt;
        const std::string& key = *parsed_key;

        if (key == "optimization-level" || key == "opt-level") {
            auto level = parse_number();
            if (!level)
                return std::nullopt;
            settings.optimization_level = *level;
        } else if (key == "emit-ir" || key == "emit-header" || key == "verbose" ||
                   key == "cache" || key == "parallel") {
            auto flag = parse_boolean();
            if (!flag)
                return std::nullopt;
            if (key == "emit-ir") {
                settings.emit_ir = *flag;
            } else if (key == "emit-header") {
                settings.emit_header = *flag;
            } else if (key == "verbose") {
                settings.verbose = *flag;
            } else if (key == "cache") {
                settings.cache = *flag;
            } else {
                settings.parallel = *flag;
            }
        } else {
            // Skip unknown key value (debug, lto, etc.)
            skip_value(ValueContext::Line);
        }

        skip_whitespace();
        skip_comment();
    }

    return settings;
}

std::optional<ProfileConfig>
SimpleTomlParser::parse_profile_section(const std::string& profile_name) {
    ProfileConfig profile;
    profile.name = profile_name;

    auto settings = parse_build_section();
    if (!settings)
        return std::nullopt;

    profile.settings = *settings;
    return profile;
}

std::map<std::string, NativeDep> SimpleTomlParser::parse_native_deps_section() {
    std::map<std::string, NativeDep> deps;

    skip_whitespace();
    skip_comment();

    while (!is_eof() && peek() != '[') {
        skip_whitespace();
        skip_comment();

        if (peek() == '[' || is_eof())
            break;

        auto parsed_name = parse_key_equals("[native-deps]");
        if (!parsed_name)
            return deps;
        const std::string name = *parsed_name;

        NativeDep dep;
        dep.name = name;

        if (peek() == '{') {
            // Inline table: { lib = "libpq", version = "16.0", headers = ["libpq-fe.h"] },
            // possibly over several lines and with comments.
            bool closed = parse_inline_table([&](const std::string& key) {
                if (key == "lib") {
                    dep.lib = parse_string();
                } else if (key == "version") {
                    dep.version = parse_string();
                } else if (key == "headers") {
                    dep.headers = parse_string_array();
                } else {
                    skip_value(ValueContext::InlineTable);
                }
            });
            if (!closed)
                return deps;
        }

        deps[name] = dep;

        skip_whitespace();
        skip_comment();
    }

    return deps;
}

void SimpleTomlParser::parse_native_dep_platform_section(NativeDep& dep,
                                                         const std::string& platform_name) {
    NativeDepPlatform plat;

    skip_whitespace();
    skip_comment();

    while (!is_eof() && peek() != '[') {
        skip_whitespace();
        skip_comment();

        if (peek() == '[' || is_eof())
            break;

        auto parsed_key = parse_key_equals("a [native-deps] platform section");
        if (!parsed_key)
            return;
        const std::string& key = *parsed_key;

        if (key == "runtime") {
            plat.runtime = parse_string_array();
        } else if (key == "link") {
            plat.link = parse_string_array();
        } else if (key == "source") {
            plat.source = parse_string();
        } else if (key == "download") {
            plat.download = parse_string();
        } else if (key == "sha256") {
            plat.sha256 = parse_string();
        } else {
            skip_value(ValueContext::Line);
        }

        skip_whitespace();
        skip_comment();
    }

    dep.platforms[platform_name] = plat;
}

std::optional<Manifest> SimpleTomlParser::parse() {
    Manifest manifest;

    while (!is_eof()) {
        // A section reader that records an error without returning (dependencies,
        // native-deps, platform sections) must stop the parse at the first error.
        if (error_)
            return std::nullopt;

        skip_whitespace();
        skip_comment();

        if (is_eof())
            break;

        if (peek() == '[') {
            advance(); // Skip '['

            // Check for array section [[bin]]
            bool is_array = false;
            if (peek() == '[') {
                is_array = true;
                advance();
            }

            // Parse dotted section path: e.g., "native-deps.libpq.win-x64"
            std::vector<std::string> section_parts;
            section_parts.push_back(parse_identifier());
            while (peek() == '.') {
                advance();
                section_parts.push_back(parse_identifier());
            }

            std::string section = section_parts[0];
            std::string subsection = section_parts.size() > 1 ? section_parts[1] : "";
            std::string sub2 = section_parts.size() > 2 ? section_parts[2] : "";

            if (is_array && peek() == ']') {
                advance(); // Skip second ']'
            }

            if (peek() != ']') {
                set_error("Expected ']' after section name");
                return std::nullopt;
            }
            advance(); // Skip ']'

            skip_whitespace();
            skip_comment();

            // Parse section content
            if (section == "workspace") {
                auto ws = parse_workspace_section();
                if (!ws)
                    return std::nullopt;
                manifest.workspace = *ws;
            } else if (section == "package") {
                auto pkg = parse_package_section();
                if (!pkg)
                    return std::nullopt;
                manifest.package = *pkg;
            } else if (section == "lib") {
                auto lib = parse_lib_section();
                if (!lib)
                    return std::nullopt;
                manifest.lib = *lib;
            } else if (section == "bin" && is_array) {
                auto bin = parse_bin_section();
                if (!bin)
                    return std::nullopt;
                manifest.bins.push_back(*bin);
            } else if (section == "dependencies") {
                manifest.dependencies = parse_dependencies_section();
            } else if (section == "native-deps" && subsection.empty()) {
                // [native-deps] — top-level native deps with inline tables
                manifest.native_deps = parse_native_deps_section();
            } else if (section == "native-deps" && !subsection.empty() && !sub2.empty()) {
                // [native-deps.libpq.win-x64] — platform-specific section
                auto it = manifest.native_deps.find(subsection);
                if (it == manifest.native_deps.end()) {
                    // Create stub entry if top-level wasn't parsed yet
                    NativeDep dep;
                    dep.name = subsection;
                    manifest.native_deps[subsection] = dep;
                    it = manifest.native_deps.find(subsection);
                }
                parse_native_dep_platform_section(it->second, sub2);
            } else if (section == "build") {
                auto build = parse_build_section();
                if (!build)
                    return std::nullopt;
                manifest.build = *build;
            } else if (section == "profile" && !subsection.empty()) {
                auto profile = parse_profile_section(subsection);
                if (!profile)
                    return std::nullopt;
                manifest.profiles[subsection] = *profile;
            }
        } else {
            // A `key = value` line before the first section, or inside a section the
            // reader does not know: valid TOML, consumed. Any other line is an error.
            skip_unknown_key_value();
        }
    }

    if (error_) {
        return std::nullopt;
    }

    return manifest;
}

} // namespace tml::cli
