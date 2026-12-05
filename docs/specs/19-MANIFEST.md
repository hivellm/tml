# TML v1.0 — Package Manifest

## 1. Overview

The `tml.toml` file is the package manifest for TML projects. It defines:
- Package metadata (name, version, authors)
- Build configuration (library vs binary)
- Dependencies
- Build settings

Similar to `Cargo.toml` for Rust or `package.json` for Node.js, `tml.toml` provides a declarative way to configure TML projects without command-line flags.

## 2. File Location

The `tml.toml` file must be in the project root:

```
my_project/
├── tml.toml          ← Package manifest
├── src/
│   └── main.tml
└── build/
    └── debug/
```

## 3. Basic Structure

```toml
[package]
name = "my_project"
version = "0.1.0"
authors = ["Jane Doe <jane@example.com>"]
edition = "2025"

[lib]
path = "src/lib.tml"
lib-type = ["rlib"]

[[bin]]
name = "my_app"
path = "src/main.tml"

[dependencies]
math_lib = "1.0.0"
utils = { path = "../utils" }

[build]
optimization-level = 2
emit-ir = false
emit-header = false
```

## 4. Section Reference

### 4.1 `[package]` - Required

Defines package metadata.

**Fields:**

```toml
[package]
name = "my_package"           # Package name (required)
version = "1.0.0"              # Semver version (required)
authors = ["Author Name <email@example.com>"]  # Optional
edition = "2024"               # TML edition (optional, default: "2024")
description = "A sample TML package"  # Optional
license = "MIT"                # Optional
repository = "https://github.com/user/repo"  # Optional
```

**Constraints:**
- `name`: Must be lowercase, alphanumeric, hyphens/underscores allowed
- `version`: Must follow Semantic Versioning (MAJOR.MINOR.PATCH)
- `edition`: Currently only "2024" is supported. The reader accepts any string, but `Manifest::validate()` (which no command calls today, see section 9) rejects anything else; the manifests in this repository say `"2025"`.

### 4.2 `[lib]` - Optional

Configures library output.

**Fields:**

```toml
[lib]
path = "src/lib.tml"           # Library entry point (default: src/lib.tml)
lib-type = ["rlib", "lib"]     # Output formats (default: ["rlib"])
name = "my_lib"                # Library name (default: package name)
emit-header = true             # Generate C header (default: false)
```

The key is `lib-type` (TML says `lib`, not Rust's `crate`; see `34-PACKAGE-MANIFEST.md`, section 8). The reader skips a key it does not know, in this section and in every other known section, without a message: a misspelt key (`crate-type`, `libtype`) silently has no effect.

**Library types:**
- `"rlib"`: TML native library format (.rlib)
- `"lib"`: Static library (.lib on Windows, .a on Linux)
- `"dylib"`: Dynamic library (.dll on Windows, .so on Linux)

**Example:**

```toml
[lib]
path = "src/lib.tml"
lib-type = ["rlib", "lib", "dylib"]  # Build all three formats
emit-header = true  # Also generate mylib.h for C FFI
```

### 4.3 `[[bin]]` - Optional (Multiple Allowed)

Configures binary executables. You can have multiple `[[bin]]` sections for different executables.

**Fields:**

```toml
[[bin]]
name = "my_app"                # Binary name (required)
path = "src/main.tml"          # Entry point (required)

[[bin]]
name = "helper_tool"
path = "src/tools/helper.tml"
```

**Note:** Double brackets `[[bin]]` indicate an array - you can have multiple binaries.

### 4.4 `[dependencies]` - Optional

Declares dependencies on other TML packages.

**Version dependency:**

```toml
[dependencies]
math_lib = "1.0.0"             # Exact version
utils = "^1.2.0"               # Compatible with 1.x.x (>= 1.2.0, < 2.0.0)
parser = "~1.2.3"              # Compatible with 1.2.x (>= 1.2.3, < 1.3.0)
```

**Path dependency:**

```toml
[dependencies]
local_lib = { path = "../local_lib" }
```

**Git dependency (future):**

```toml
[dependencies]
remote_lib = { git = "https://github.com/user/lib", tag = "v1.0.0" }
```

**Semver Constraints:**

- `"1.0.0"`: Exact version
- `"^1.2.0"`: Caret (>= 1.2.0, < 2.0.0)
- `"~1.2.3"`: Tilde (>= 1.2.3, < 1.3.0)
- `">=1.0.0"`: Greater than or equal to
- `"<2.0.0"`: Less than

### 4.5 `[build]` - Optional

Build configuration settings.

```toml
[build]
optimization-level = 2         # 0-3, default: 0 (debug)
emit-ir = false                # Emit LLVM IR (.ll files), default: false
emit-header = false            # Emit C headers, default: false
verbose = false                # Verbose build output, default: false
cache = true                   # Use build cache, default: true
parallel = true                # Parallel compilation, default: true
```

**Optimization Levels:**
- `0`: No optimization (debug builds)
- `1`: Basic optimizations (-O1)
- `2`: Moderate optimizations (-O2) **recommended for release**
- `3`: Aggressive optimizations (-O3)

### 4.6 `[profile.release]` and `[profile.debug]` - Optional

Profile-specific build settings. These override `[build]` settings for specific profiles.

```toml
[profile.debug]
optimization-level = 0
emit-ir = true

[profile.release]
optimization-level = 2
emit-ir = false
```

Usage:
```bash
tml build              # Uses debug profile
tml build --release    # Uses release profile
```

## 5. Complete Example

```toml
# tml.toml - Complete example

[package]
name = "web_server"
version = "2.1.0"
authors = ["Alice Smith <alice@example.com>", "Bob Jones <bob@example.com>"]
edition = "2025"
description = "A high-performance web server written in TML"
license = "MIT"
repository = "https://github.com/example/web_server"

[lib]
path = "src/lib.tml"
lib-type = ["rlib", "lib"]
emit-header = true

[[bin]]
name = "web_server"
path = "src/main.tml"

[[bin]]
name = "config_tool"
path = "src/tools/config.tml"

[dependencies]
http_parser = "^2.0.0"
json = "1.5.0"
logger = { path = "../logger" }

[build]
optimization-level = 0
emit-ir = false
verbose = false

[profile.release]
optimization-level = 2
```

## 6. CLI Integration

### 6.1 Reading Manifest

When running `tml build`, the compiler automatically reads `tml.toml` from the current directory.

**Behavior:**
1. Look for `tml.toml` in current directory
2. Parse manifest
3. Apply settings to build
4. Command-line flags override manifest settings

If there is no `tml.toml`, the command goes on without one (`tml build` with no file argument prints its usage and exits 1, as before). If the file exists but cannot be read, the command stops with an error that names the file, line, column and reason; see section 9.2.

### 6.2 Overriding Manifest

Command-line flags always override manifest settings:

```bash
# Manifest says optimization-level = 0
# This overrides to level 2:
tml build --release
```

### 6.3 `tml init` Command

Generate a new `tml.toml` manifest:

```bash
tml init
```

Creates:
```toml
[package]
name = "my_project"  # Derived from directory name
version = "0.1.0"
authors = []

[[bin]]
name = "my_project"
path = "src/main.tml"
```

With options:
```bash
tml init --lib                 # Create library project
tml init --name my_lib         # Specify name
tml init --bin src/main.tml    # Create binary project
```

## 7. Dependency Resolution

### 7.1 Resolution Algorithm

1. **Read manifest**: Parse `tml.toml` and extract dependencies
2. **Locate dependencies**:
   - Path dependencies: Read from specified path
   - Version dependencies: Search in package registry (future)
3. **Resolve versions**: Find compatible versions satisfying all constraints
4. **Build order**: Topologically sort dependencies
5. **Build**: Compile dependencies first, then current package

### 7.2 Example Dependency Tree

```
web_server (current package)
├── http_parser ^2.0.0
│   └── string_utils ^1.0.0
└── json 1.5.0
    └── string_utils ^1.0.0
```

**Resolution:**
- Both `http_parser` and `json` depend on `string_utils ^1.0.0`
- Resolve to single version: `string_utils 1.0.2` (latest compatible)
- Build order: `string_utils` → `http_parser`, `json` → `web_server`

### 7.3 Lock File (Future)

For reproducible builds, TML will generate a `tml.lock` file:

```toml
# tml.lock - Auto-generated, do not edit

[[package]]
name = "http_parser"
version = "2.1.0"
source = "registry+https://packages.tmlang.org"
checksum = "abc123..."

[[package]]
name = "json"
version = "1.5.0"
source = "registry+https://packages.tmlang.org"
checksum = "def456..."

[[package]]
name = "string_utils"
version = "1.0.2"
source = "registry+https://packages.tmlang.org"
checksum = "ghi789..."
```

The lock file ensures that:
- All developers use the same dependency versions
- CI builds are reproducible
- Version upgrades are explicit (`tml update`)

## 8. Workspace Support

For multi-package projects. **Implemented:** a root `tml.toml` with a `[workspace]` section and `members = [...]`, a list of paths relative to the root. The reader reads `members` (a plain list of strings; patterns such as `"crates/*"` are not expanded), and `PackageRegistry` loads each member's `tml.toml`; the member's `[package].name` becomes its import namespace and its sources live in `<member>/src/` (see `34-PACKAGE-MANIFEST.md`). A root manifest is found by walking up from the current directory to the first `tml.toml` that contains `[workspace]`.

```toml
# Workspace root tml.toml
[workspace]
members = [
    "server",
    "client",
    "shared"
]
```

**Planned, not implemented:** shared dependency versions.

```toml
[workspace.dependencies]
logger = "1.0.0"  # Shared dependency version
```

The reader skips any key of `[workspace]` other than `members` and a `[workspace.dependencies]` section without a message; nothing uses them.

Each member has its own `tml.toml`:

```
project/
├── tml.toml           # Workspace root
├── server/
│   ├── tml.toml       # Member package
│   └── src/
├── client/
│   ├── tml.toml       # Member package
│   └── src/
└── shared/
    ├── tml.toml       # Member package
    └── src/
```

## 9. Manifest Validation

**What exists today.** `Manifest::validate()` returns `true` or `false` and prints nothing. It checks: `package.name` is non-empty, starts with a lowercase letter and holds lowercase letters, digits, `-` and `_`; `package.version` is MAJOR.MINOR.PATCH (optional pre-release and build suffix); `package.edition` is `"2024"`; `lib.path` is non-empty and every `lib-type` is `rlib`, `lib` or `dylib`; every `[[bin]]` has a name and a path; every dependency has exactly one of `version`, `path` or `git`; the optimization level is 0 to 5; profile names are `debug` or `release`. No command calls `Manifest::validate()`. The only validation that runs is `[build]` in `tml build`, which logs the warning `Invalid build settings in tml.toml, using defaults`. Other checks exist elsewhere: `tml build` with no file argument stops with an error for a `[[bin]]` without a `path`, and the dependency resolver reports `Circular dependency detected: a -> b` when it resolves dependencies. The existence of `lib.path` and `bin.path` files is not checked by the manifest code.

**Designed diagnostics (planned, not implemented).** Errors that name the missing field or invalid value with a source snippet:

```
error: missing field `package.name` in tml.toml
  ┌─ tml.toml:1:1
  │
1 │ [package]
  │ ^^^^^^^^^ add `name = "..."` here
```

```
error: invalid version `1.x.0` in tml.toml
  ┌─ tml.toml:3:11
  │
3 │ version = "1.x.0"
  │           ^^^^^^^ expected semver format (MAJOR.MINOR.PATCH)
```

### 9.1 What the Reader Accepts

The reader (`SimpleTomlParser`) understands a **subset of TOML**. Everything below is checked against `compiler/src/cli/builder/build_config.cpp`.

**Text.** Optional UTF-8 byte order mark at the start; LF or CRLF line endings. A `#` starts a comment that runs to the end of the line. Comments may appear between any two tokens: after a section header, between keys, after a value, and inside multi-line arrays and inline tables. A `#` inside a quoted string is part of the string.

**Sections.** `[name]`, `[[name]]` and dotted names such as `[profile.release]` or `[native-deps.libpq.win-x64]`. A name part is made of letters, digits, `_` and `-`. Quoted section names are not accepted. Only `[[bin]]` is read as an array of tables.

| Section | Keys the reader uses |
|---|---|
| `[package]` | `name`, `version`, `edition`, `description`, `license`, `repository`, `authors` |
| `[lib]` | `path`, `name`, `lib-type`, `emit-header` |
| `[[bin]]` | `name`, `path` |
| `[dependencies]` | each entry: a version string, or an inline table with `version`, `path`, `git`, `tag` |
| `[native-deps]` | each entry: an inline table with `lib`, `version`, `headers` |
| `[native-deps.<dep>.<platform>]` | `runtime`, `link`, `source`, `download`, `sha256` |
| `[build]` and `[profile.<name>]` | `optimization-level` (or `opt-level`), `emit-ir`, `emit-header`, `verbose`, `cache`, `parallel` |
| `[workspace]` | `members` |

**Unknown keys and sections.** A key the reader does not use, and a whole section it does not know (for example `[features]`), are skipped. Their lines must still be well formed: `key = value`. In a section the reader does not know, and before the first section, the key may be dotted (`a.b = 1`) or quoted (`"a b" = 1`). In the sections of the table above a key is letters, digits, `_` and `-` only.

**Values.**
- Strings: basic (`"text"`, escapes `\n \t \r \\ \"`; any other character after a backslash is kept as it is) and literal (`'text'`, no escapes). A string ends at its closing quote; a raw newline before it makes it unterminated.
- Integers: unsigned decimal digits. Only `optimization-level` reads a number.
- Booleans: exactly `true` or `false`.
- Arrays of strings, over one or several lines, with comments and a trailing comma, for the keys that read an array (`members`, `authors`, `lib-type`, `headers`, `runtime`, `link`).
- Inline tables `{ key = value, ... }`, over one or several lines, with comments, in `[dependencies]` and `[native-deps]`. Entries are separated by commas. Keys the reader does not use (`optional = true`, `features = ["a"]`, a nested table) are skipped.
- For a key the reader does not use, the value may be a string, a number, a boolean, an array or an inline table of any content, on one line or several.

**Valid TOML the reader does not accept.**
- Multi-line strings (`"""..."""`, `'''...'''`).
- Dotted or quoted keys inside the sections of the table above.
- Quoted section names such as `[profile."x"]`.
- Inline tables or arrays of non-strings as the value of a key the reader uses.
- Signed numbers, digits with `_`, other number bases and floats where a number is read.
- `\uXXXX` and `\UXXXXXXXX` escapes (the character after the backslash is kept).

Two things are lenient and are not errors: the same key given twice (the last one wins, with no message), and a `[native-deps]` entry whose value is not an inline table (it creates an entry with no fields).

### 9.2 Manifest Errors

A `tml.toml` that **exists** but cannot be opened or parsed stops the command. The message is printed to standard error and the exit code is 1:

```
error: <path>/tml.toml:<line>:<column>: <reason>
```

`<path>` is the full path of the file. `line` and `column` are 1-based (the column counts bytes). Only the first problem is reported. When the whole file is the problem (it cannot be opened) there is no line and column: `error: <path>/tml.toml: cannot open file`.

Example. This manifest:

```toml
[package]
name = "alpha
version = "1"
```

gives

```
error: <path>/tml.toml:2:8: Unterminated string
```

The position is where the problem starts: the opening quote of an unterminated string; the end of the key for a missing `=`; the opening `{` or `[` of an inline table or array that never closes. Other reasons, with the position they use:

| Reason | Example input | Position |
|---|---|---|
| `Empty key before '='` | a line that starts with `=` | the `=` |
| `Expected '=' after key '<key>' in <section>` | `version "1.0"` | end of the key |
| `Unterminated string` | `name = "alpha` | the opening quote |
| `Unterminated inline table...` | `foo = { path = "x"` | the `{` |
| `Unterminated array` | `list = [` with no `]` (a key the reader does not use) | the `[` |
| `Expected true or false` | `cache = 1`, `cache = True` | the value |
| `Expected a number` / `Number out of range: <digits>` | `opt-level = "3"`, `opt-level = 99999999999` | the value |
| `Expected a version string or an inline table for dependency '<name>'` | `foo = 5` under `[dependencies]` | the value |
| `Expected '=' after key '<key>'` | a line such as `junk line` outside a known section | end of the key |

**Stricter than invalid-but-tolerated input of earlier versions.** These were accepted before and are errors now: an empty key; a string that spans lines; an inline table that never closes, lacks a comma between entries or has a key without `=`; a boolean that is not `true` or `false`; a dependency value that is neither a string nor an inline table; a line outside a known section that is not `key = value`.

**A missing manifest is not an error.** Without a `tml.toml` the commands behave as before: the build uses defaults, `tml update` and `tml deps` print that no `tml.toml` was found and exit 1, and workspace discovery finds no workspace.

**Where the check applies.**
- Workspace discovery (walking up from the current directory to a `tml.toml` that contains `[workspace]`, then each member manifest) runs before every command except `lex`, `parse`, `explain`, `demangle`, `init`, `mcp`, `daemon`, `add`, `remove`, `rm`, `update`, `deps`, `install`, `cv` and `coverage`. A broken workspace or member manifest stops the command. A missing member directory or member manifest is still only a warning.
- `tml build`, in both forms, reads the `tml.toml` of the current directory and stops on an error.
- `tml add` and `tml remove` parse the manifest first and refuse to edit one that does not parse: editing a file the reader cannot read could damage it further. Repair the file first.
- `tml update`, `tml deps`, `tml install` and `tml cv` print the same error and exit 1. `tml install` also reads every `lib/*/package.toml`: it reports each broken one, goes on with the others and exits 1 at the end.
- Dependencies built from a path or git source stop the build with the error of the dependency's manifest.
- The daemon runs the check for each request and reads the manifests again while an error is recorded, so repairing the file needs no restart.

## 10. Implementation Files

### 10.1 Core Implementation

- **`compiler/src/cli/builder/build_config.hpp`**: Manifest data structures and the reader
- **`compiler/src/cli/builder/build_config.cpp`**: TOML parsing and validation
- **`compiler/src/cli/commands/cmd_init.cpp`**: `tml init` command
- **`compiler/src/cli/builder/dependency_resolver.hpp`**: Dependency resolution (path and git dependencies; version dependencies need a registry, which does not exist yet)

### 10.2 Data Structures

The data structures (`PackageInfo`, `LibConfig`, `BinConfig`, `Dependency`, `BuildSettings`, `ProfileConfig`, `NativeDep`, `WorkspaceConfig`, `Manifest`) and the loading API (`ManifestError`, `ManifestLoadResult`, `Manifest::read`, `Manifest::read_from_current_dir`, `Manifest::from_text`, `Manifest::validate`) are declared in `compiler/src/cli/builder/build_config.hpp`. They are not repeated here because the header is the single source: this page used to carry a copy that drifted (for example `crate_types` for `lib_types`, `BuildConfig` for `BuildSettings`, a vector instead of a map for dependencies).

## 11. Migration Guide

### 11.1 From Command-Line Flags to Manifest

**Before (all command-line):**

```bash
tml build src/main.tml --lib-type=lib --emit-header --out-dir=build/debug
```

**After (with tml.toml):**

```toml
[package]
name = "mylib"
version = "1.0.0"

[lib]
path = "src/lib.tml"
lib-type = ["lib"]
emit-header = true
```

```bash
tml build  # Much simpler!
```

### 11.2 Gradual Adoption

- `tml.toml` is **optional** - TML still works without it
- Command-line flags always override manifest
- Start with minimal manifest, add sections as needed

## 12. Future Extensions

### 12.1 Package Registry

Future support for a centralized package registry:

```toml
[dependencies]
http = "2.0.0"  # Fetched from registry.tmlang.org
```

Commands:
```bash
tml install        # Install dependencies from registry
tml publish        # Publish package to registry
tml search http    # Search for packages
```

### 12.2 Build Scripts

Custom build steps:

```toml
[package.build]
script = "scripts/build.tml"
```

### 12.3 Feature Flags

Conditional compilation:

```toml
[features]
default = ["std"]
std = []
no_std = []
networking = ["std"]
```

Usage:
```bash
tml build --features networking
```

## 13. References

- TOML specification: https://toml.io
- Cargo manifest format: https://doc.rust-lang.org/cargo/reference/manifest.html
- Semantic Versioning: https://semver.org
