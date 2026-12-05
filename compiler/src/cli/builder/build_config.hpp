//! # Build Configuration Interface
//!
//! This header defines tml.toml manifest parsing and project configuration.
//!
//! ## Manifest Sections
//!
//! | Section          | Type          | Description                   |
//! |------------------|---------------|-------------------------------|
//! | `[package]`      | `PackageInfo` | Name, version, authors        |
//! | `[lib]`          | `LibConfig`   | Library output configuration  |
//! | `[[bin]]`        | `BinConfig`   | Binary targets                |
//! | `[dependencies]` | `Dependency`  | Package dependencies          |
//! | `[build]`        | `BuildSettings` | Build options               |
//! | `[profile.*]`    | `ProfileConfig` | Profile-specific settings   |
//!
//! ## TOML Parser
//!
//! `SimpleTomlParser` handles a subset of TOML for manifest parsing.

#ifndef TML_CLI_BUILD_CONFIG_HPP
#define TML_CLI_BUILD_CONFIG_HPP

#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace tml::cli {

/**
 * Why a manifest could not be read: where it is and what is wrong.
 *
 * `line` and `column` are 1-based; both are 0 when the problem concerns the
 * whole file (for example, the file cannot be opened).
 */
struct ManifestError {
    fs::path path;
    int line = 0;
    int column = 0;
    std::string message;

    /// Formats as `error: <path>:<line>:<column>: <message>`, or
    /// `error: <path>: <message>` when there is no position.
    std::string format() const;
};

/**
 * Package metadata from [package] section
 */
struct PackageInfo {
    std::string name;
    std::string version;
    std::vector<std::string> authors;
    std::string edition = "2024";
    std::string description;
    std::string license;
    std::string repository;

    bool validate() const;
};

/**
 * Library configuration from [lib] section
 */
struct LibConfig {
    std::string path = "src/lib.tml";
    std::vector<std::string> lib_types = {"rlib"}; // rlib, lib, dylib
    std::string name;                              // Optional override (defaults to package name)
    bool emit_header = false;

    bool validate() const;
};

/**
 * Binary configuration from [[bin]] section
 */
struct BinConfig {
    std::string name;
    std::string path;

    bool validate() const;
};

/**
 * Dependency specification from [dependencies] section
 */
struct Dependency {
    std::string name;
    std::string version; // Semver constraint (e.g., "^1.2.0")
    std::string path;    // For path dependencies
    std::string git;     // For git dependencies
    std::string tag;     // Git tag
    std::string branch;  // Git branch
    std::string rev;     // Git commit hash

    bool is_path_dependency() const {
        return !path.empty();
    }
    bool is_version_dependency() const {
        return !version.empty();
    }
    bool is_git_dependency() const {
        return !git.empty();
    }

    bool validate() const;
};

/**
 * Build settings from [build] section
 */
struct BuildSettings {
    int optimization_level = 0; // 0-3
    bool emit_ir = false;
    bool emit_header = false;
    bool verbose = false;
    bool cache = true;
    bool parallel = true;

    bool validate() const;
};

/**
 * Profile-specific configuration from [profile.debug] or [profile.release]
 */
struct ProfileConfig {
    std::string name; // "debug" or "release"
    BuildSettings settings;

    bool validate() const;
};

/**
 * Native dependency for a specific platform.
 *
 * Declares which files to link and copy at runtime for a given
 * OS+architecture combination (e.g., "win-x64", "linux-x64").
 */
struct NativeDepPlatform {
    std::vector<std::string> runtime; ///< DLL/so/dylib files to copy at runtime
    std::vector<std::string> link;    ///< .lib/.a files for linking
    std::string source;               ///< Relative path from package root to native files dir
    std::string download;             ///< URL for downloading prebuilt binaries
    std::string sha256;               ///< SHA256 hash for download verification
};

/**
 * Native dependency declaration from [native-deps] section.
 *
 * Combines a library-level declaration (name, lib, version) with
 * per-platform overrides for runtime/link files and source paths.
 */
struct NativeDep {
    std::string name;                                   ///< Key name (e.g., "libpq")
    std::string lib;                                    ///< Library name for -l flag
    std::string version;                                ///< Version string (e.g., "16.0")
    std::vector<std::string> headers;                   ///< Header files (informational)
    std::map<std::string, NativeDepPlatform> platforms; ///< Keyed by platform name

    /// Validate that required fields are present.
    bool validate() const {
        return !name.empty() && !lib.empty();
    }
};

/**
 * Workspace configuration from [workspace] section.
 *
 * Rust/Cargo-style: lists sibling packages that share this repo. Each
 * entry is a path (relative to the workspace manifest) pointing at a
 * directory that contains its own `tml.toml` with a `[package]` section.
 */
struct WorkspaceConfig {
    std::vector<std::string> members;

    bool is_workspace() const {
        return !members.empty();
    }
};

struct Manifest;

/**
 * Outcome of reading a manifest. Three states:
 * - `manifest` set: the file was read.
 * - `error` set: the file exists but cannot be opened or parsed.
 * - both empty: there is no manifest at that path (not an error).
 */
struct ManifestLoadResult;

/**
 * Complete manifest structure
 */
struct Manifest {
    PackageInfo package;
    std::optional<LibConfig> lib;
    std::vector<BinConfig> bins;
    std::map<std::string, Dependency> dependencies;
    std::map<std::string, NativeDep> native_deps; ///< Native dependencies from [native-deps]
    BuildSettings build;
    std::map<std::string, ProfileConfig> profiles;
    WorkspaceConfig workspace; ///< [workspace] members (empty if not a workspace root)

    /**
     * Read a manifest file.
     * @param path Path to tml.toml (or package.toml)
     * @return The manifest; or the error (path, line, column, reason) when the
     *         file exists but cannot be opened or parsed; or neither when the
     *         file does not exist. Callers must not treat `error` as "no manifest".
     */
    static ManifestLoadResult read(const fs::path& path);

    /**
     * Read `tml.toml` from the current directory (see `read`).
     */
    static ManifestLoadResult read_from_current_dir();

    /**
     * Parse manifest text. `path` is only used to label the error.
     */
    static ManifestLoadResult from_text(const std::string& content, const fs::path& path);

    /**
     * Validate entire manifest
     * @return true if valid
     */
    bool validate() const;

    /**
     * Get build settings for a specific profile
     * @param profile_name "debug" or "release"
     * @return Build settings (from profile if exists, otherwise from [build])
     */
    BuildSettings get_build_settings(const std::string& profile_name) const;
};

/**
 * Simple TOML parser (subset of TOML spec)
 * Handles:
 * - Sections: [section]
 * - Array sections: [[array]]
 * - Key-value pairs: key = "value"
 * - Numbers: key = 123
 * - Booleans: key = true
 * - Arrays: key = ["value1", "value2"]
 */
class SimpleTomlParser {
public:
    explicit SimpleTomlParser(const std::string& content);

    /**
     * Parse TOML content into manifest
     */
    std::optional<Manifest> parse();

    /**
     * First error found by `parse()`, with its line and column. The `path`
     * field is empty: the parser works on text and does not know the file.
     */
    const std::optional<ManifestError>& error() const {
        return error_;
    }

    /**
     * Get error message if parsing failed ("Line L, column C: reason"), or an
     * empty string when parsing succeeded.
     */
    std::string get_error() const {
        if (!error_)
            return "";
        return "Line " + std::to_string(error_->line) + ", column " +
               std::to_string(error_->column) + ": " + error_->message;
    }

private:
    /// 1-based position in the text, for error reports.
    struct Position {
        int line;
        int column;
    };

    /// Where a skipped value lives: on its own line, or inside `{ ... }`.
    enum class ValueContext { Line, InlineTable };

    std::string content_;
    std::optional<ManifestError> error_; ///< First error only; later ones are ignored
    size_t pos_ = 0;
    size_t line_start_ = 0; ///< Offset of the first character of the current line
    int line_ = 1;

    // Helper methods
    void skip_whitespace();
    void skip_comment();
    /// Skip whitespace, newlines and comment lines.
    void skip_trivia();
    bool is_eof() const {
        return pos_ >= content_.size();
    }
    char peek() const {
        return is_eof() ? '\0' : content_[pos_];
    }
    char advance();
    Position here() const {
        return {line_, static_cast<int>(pos_ - line_start_) + 1};
    }

    /// Parse `key`, optional whitespace, `=`, optional whitespace. Fails (and
    /// records the error) on an empty key or a missing `=`.
    std::optional<std::string> parse_key_equals(const std::string& context);
    /// Consume the value of a key the reader does not know: a string, a
    /// (possibly multi-line) array or inline table, or a bare token.
    void skip_value(ValueContext context);
    /// Consume a balanced `[...]` or `{...}` value, over several lines, skipping
    /// strings and comments inside it. Reports an unterminated value at its opener.
    void skip_balanced();
    /// Parse `{ key = value, ... }`; the cursor is on `{`. `on_key` consumes the
    /// value of each key. Reports a table that never closes at its `{` and a key
    /// without `=` at the key. Returns false after recording an error.
    bool parse_inline_table(const std::function<void(const std::string&)>& on_key);
    /// Consume `key = value` of a top-level line or of a section the reader does
    /// not know. The key may be dotted or quoted. Anything else is an error.
    void skip_unknown_key_value();

    std::string parse_identifier();
    /// Parse a basic (`"..."`, with escapes) or literal (`'...'`, no escapes)
    /// string. A string ends at its closing quote; a raw newline before it is an
    /// "Unterminated string" error reported at the opening quote.
    std::string parse_string();
    std::optional<int> parse_number();
    /// `true` or `false`; anything else is an error reported at the value.
    std::optional<bool> parse_boolean();
    std::vector<std::string> parse_string_array();

    std::optional<WorkspaceConfig> parse_workspace_section();
    std::optional<PackageInfo> parse_package_section();
    std::optional<LibConfig> parse_lib_section();
    std::optional<BinConfig> parse_bin_section();
    std::map<std::string, Dependency> parse_dependencies_section();
    std::optional<BuildSettings> parse_build_section();
    std::optional<ProfileConfig> parse_profile_section(const std::string& profile_name);
    std::map<std::string, NativeDep> parse_native_deps_section();
    void parse_native_dep_platform_section(NativeDep& dep, const std::string& platform_name);

    /// Record an error at the cursor. Only the first error is kept.
    void set_error(const std::string& message);
    /// Record an error at an earlier position. Only the first error is kept.
    void set_error_at(Position position, const std::string& message);
    /// Error for a key position that holds no key (`= "x"`, or a stray character).
    void set_empty_key_error(Position position);
};

/**
 * Outcome of reading a manifest (see `Manifest::read`).
 */
struct ManifestLoadResult {
    std::optional<Manifest> manifest;
    std::optional<ManifestError> error;
};

/**
 * Validate semantic version string
 * @param version Version string (e.g., "1.2.3")
 * @return true if valid semver
 */
bool is_valid_semver(const std::string& version);

/**
 * Validate package name
 * @param name Package name
 * @return true if valid
 */
bool is_valid_package_name(const std::string& name);

} // namespace tml::cli

#endif // TML_CLI_BUILD_CONFIG_HPP
