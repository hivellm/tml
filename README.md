# TML - To Machine Language

[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://opensource.org/licenses/Apache-2.0)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://en.cppreference.com/w/cpp/20)

**TML is a batteries-included programming language built for the AI era.** It ships a native MCP server inside the compiler, integrated documentation, built-in test/coverage/bench/fuzz tooling, an embedded LLVM backend with native OS linker integration, a persistent compilation daemon, Tracy profiler integration, and self-documenting syntax designed for deterministic LLM code generation.

One `tml` command carries the compiler, test runner, formatter, linter, documentation generator and MCP server (a launcher plus plugin DLLs; the link step runs an external linker). The repository holds 2,007 test files with about 15,000 `@test` functions (counted 2026-12-05). The table below says what works. Claims in this file follow the rule in [`docs/claims.md`](docs/claims.md): each names its scope and its evidence.

> **Status (v0.3.93, 2026-12-05):** the C++ compiler is in **beta** and is **not complete**. The evidence for each row is in [`docs/claims-ledger.md`](docs/claims-ledger.md).
>
> | Area | State | What exists, what does not |
> |------|-------|----------------------------|
> | Lexer, parser, type checker, borrow checker, THIR exhaustiveness check | Implemented | Used by every build. |
> | LLVM code generation | Partial | Two generators: the AST generator compiles files that import library code with a body, declare generics or implement `Drop` (among other cases); the rest go to the THIR→MIR pipeline. Memory-model and invalid-IR defects are open (next paragraph). `scripts/known-failures.txt` lists 36 standing test failures (baseline 2026-07-15). |
> | Standard library, tooling (`tml test`, `fmt`, `lint`, `doc`, `mcp`, `daemon`) | Partial | Present; some suites are on the known-failure list. No document states that every module works. |
> | Contracts: `pre:` | Partial | Parsed, type-checked as `Bool`, and checked at run time (panic) in plain functions compiled by the AST generator. Not enforced in methods, generic functions or the MIR pipeline as far as the code shows. Test coverage: passing cases only. |
> | Contracts: `post(result):` | Partial | Parsed and type-checked as `Bool` only; no code is emitted. |
> | `lowlevel` | Partial | Inside a `lowlevel { }` block `&` and `&mut` produce raw pointers; a `lowlevel func` without a body is an external C function. The checker does not refuse pointer use or `lowlevel` calls outside such a block. |
> | User-defined `decorator` declarations | Planned | `decorator` is a reserved word only; the parser has no rule for it. The built-in `@` decorators (`@test`, `@derive`, `@auto`, `@packed`, `@repr`, ...) are separate and exist. |
> | `quote` / splice | Planned | `quote` is a reserved word only. |
> | Stable IDs, effects, capabilities | Planned | No implementation found. |
>
> **Self-hosting paused by strategic decision (2026-07):** the self-hosted TML compiler (written in TML itself) was **not finished** — work on it was deliberately paused, not abandoned. Building it surfaced foundational issues in the language's memory model (RAII drop insertion over raw-pointer smart pointers causing a double-free/use-after-free bug class) and codegen stability (invalid-IR and non-deterministic failures) that must be fixed **before** self-hosting can succeed. The project's current focus is the **Stabilization roadmap (ERA 0)**: memory-model soundness, codegen reliability, and a real-application acceptance gate. Full analysis and corrective plan: [`docs/analysis/tml-table-analysis/`](docs/analysis/tml-table-analysis/README.md).

```tml
use std::json::Json
use std::hash::fnv1a64

func main() {
    let data = Json::parse("{\"name\": \"TML\", \"year\": 2026}")
    let name = data.get_string("name")
    let hash = fnv1a64(name)

    println("Language: " + name)
    println("Hash: " + hash.to_hex())
}
```

---

## Build and Run

### Prerequisites

- **Zig 0.14–0.15.x** (recommended — no Visual Studio required; **Zig 0.16+ is NOT supported**, see note below)
- **CMake 3.20+**
- **Ninja** (required for Zig CC and Clang builds, recommended for MSVC)
- **LLVM 15+** (pre-built static libraries)

**Alternative compilers** (if Zig is not available):
- MSVC 19.30+ (Visual Studio 2022+) — `scripts\build.bat --msvc`
- Clang 15+ — `scripts\build.bat --clang`

**Install Zig:**

```bash
# Windows (winget — pin to 0.15.2)
winget install zig.zig --version 0.15.2

# Windows (scoop)
scoop install zig@0.15.2

# Linux
# Download 0.15.2 from https://ziglang.org/download/

# macOS (Homebrew)
brew install zig@0.15
```

> **Zig 0.16+ breaks the build.** Zig 0.16 changed how it links the Windows UCRT
> (Universal C Runtime). When building executables with `-D_DLL -D_MT`, zig 0.16's
> lld-link fails to resolve `__declspec(dllimport)` symbols like `strtol`, `fopen`,
> `getenv` etc. — it finds them in `libucrt.lib` (static) but rejects them because
> they are "not an import library". Additionally, the pre-built LLVM static libraries
> use `/MT` (static CRT) which causes `lld-link: error: /failifmismatch` for
> `RuntimeLibrary` when TML compiles with `/MD` (dynamic CRT). Since lld-link does
> not support `/FORCE:MULTIPLE` (MSVC-only), there is no workaround. **Use Zig 0.15.2.**

**Install Ninja:**

```bash
pip install ninja                 # Works everywhere
winget install Ninja-build.Ninja  # Windows
sudo apt install ninja-build      # Linux
brew install ninja                # macOS
```

### Optional Dependencies

| Module | Requires | Purpose |
|--------|----------|---------|
| `std::crypto` | OpenSSL 3.0+ | Cryptographic operations |
| `std::zlib` | zlib, brotli, zstd | Compression algorithms |

```bash
vcpkg install --x-install-root=vcpkg_installed --triplet=x64-windows  # or x64-linux, arm64-osx
```

### Build

**First-time bootstrap** — build the vendored LLVM submodule once.
Subsequent compiler builds reuse the output and take seconds.

```bash
git submodule update --init --recursive src/llvm-project

# Windows (one-time, 30-90 minutes)
scripts\build-llvm.bat         # Release build of build/llvm/

# Linux/Mac
./scripts/build-llvm.sh        # Equivalent
```

Once `build/llvm/` exists, CMake's `find_package(LLVM CONFIG)` picks
it up automatically — no `LLVM_DIR` environment variable needed.

The compiler build system then auto-selects the best host compiler:

| Priority | Compiler | Flag | Requirements |
|----------|----------|------|-------------|
| 1 (default) | **Zig CC** (Clang 20) | `--zig` | `zig` + `ninja` in PATH |
| 2 | **MSVC** (cl.exe) | `--msvc` | Visual Studio 2022+ |
| 3 | **Clang** | `--clang` | `clang` + `ninja` in PATH |

```bash
# Windows — auto-detects best compiler (Zig CC > MSVC > Clang)
scripts\build.bat              # Debug build
scripts\build.bat release      # Release build

# Force a specific compiler
scripts\build.bat --zig        # Zig CC (default)
scripts\build.bat --msvc       # MSVC cl.exe
scripts\build.bat --clang      # System Clang

# Other options
scripts\build.bat --clean      # Clean rebuild
scripts\build.bat --tests      # Build C++ unit tests
scripts\build.bat --target tml # Build only tml.exe

# Linux/Mac
./scripts/build.sh debug
./scripts/build.sh release
```

### Usage

```bash
tml build app.tml              # Compile to executable
tml run app.tml                # Compile and run
tml check app.tml              # Type-check only (fast)
tml test                       # Run test suite
tml test --suite=core/str      # Run one module's tests
tml test --coverage            # Tests + coverage report
tml fmt src/                   # Format code
tml lint src/                  # Lint code
tml daemon start               # Start persistent compiler daemon
tml daemon stop                # Stop daemon
tml mcp                        # Start MCP server
tml build app.tml --emit-ir    # Emit LLVM IR
tml build app.tml --release    # Optimized build
```

---

## What Makes TML Different

### 1. Native MCP Server in the Compiler

TML has a **Model Context Protocol server built directly into the compiler**. An MCP client can programmatically compile, test, lint, format, and inspect TML code through a JSON-RPC 2.0 interface.

```bash
# Start the MCP server (stdio transport)
tml mcp
```

The server registers 25 tools (`compiler/src/mcp/mcp_tools.cpp`). The first 14 map to compiler capabilities:

| Tool | What it does |
|------|-------------|
| `compile` | Compile a source file to executable or library |
| `run` | Build and execute, returning program output |
| `build` | Full build with crate-type, optimization, output options |
| `check` | Type-check without compiling (fast feedback) |
| `emit-ir` | Emit LLVM IR with optional function filtering and chunked output |
| `emit-mir` | Emit Mid-level IR for debugging |
| `test` | Run tests with filtering, coverage, profiling, and suite-level targeting |
| `format` | Format source files (check or write mode) |
| `lint` | Lint for style and semantic issues (with auto-fix) |
| `docs/search` | Hybrid BM25 + HNSW semantic search over all documentation |
| `docs/get` | Get full documentation for a specific item by path |
| `docs/list` | List all items in a module, grouped by kind |
| `docs/resolve` | Resolve a documentation item by its qualified path |
| `cache/invalidate` | Invalidate compilation cache for specific files |

The other 11 tools are `analyze`, `inspect`, `profile`, `debug`, `explain`, `project/build`, `project/coverage`, `project/structure`, `project/affected-tests`, `project/artifacts` and `project/slow-tests`.

The MCP server links against the same compiler internals used by `tml build`. When a client calls `check`, it runs the real type checker. When it calls `emit-ir`, it generates real LLVM IR. The client gets the same diagnostics and output a human developer would see.

The `docs/search` tool combines BM25 lexical scoring with HNSW semantic vector search, merged via Reciprocal Rank Fusion, with query expansion, MMR diversification and multi-signal ranking. Indices are cached to disk. No latency measurement is published.

**Why this matters:** without such a server, an assistant has to shell out to a compiler and parse text output. The server returns structured results for each compilation stage and for documentation search.

---

### 2. Tooling Built In

Most languages require a constellation of separate tools. TML ships these under one `tml` command (a launcher plus plugin DLLs; the link step runs an external linker):

| Capability | Traditional | TML |
|-----------|-------------|-----|
| **Compilation** | `gcc`/`clang` + `ld`/`lld` | Embedded LLVM + native OS linker |
| **Testing** | External frameworks (gtest, pytest, jest) | `@test` decorator + DLL-based runner |
| **Coverage** | Separate tools (gcov, tarpaulin, istanbul) | `--coverage` flag |
| **Benchmarking** | External (criterion, hyperfine) | `@bench` decorator + baseline comparison |
| **Fuzzing** | External (AFL, libFuzzer) | `@fuzz` decorator + corpus management |
| **Formatting** | External (rustfmt, gofmt, prettier) | `tml fmt` |
| **Linting** | External (clippy, golint, eslint) | `tml lint` (style + semantic + complexity) |
| **Documentation** | External (rustdoc, godoc, jsdoc) | `tml doc` (JSON, HTML, Markdown) |
| **Profiling** | External (perf, valgrind, Instruments) | `--profile` (Chrome DevTools format) |
| **Package management** | External (cargo, npm, pip) | `tml deps` / `tml add` |
| **Compilation daemon** | External (ccache, sccache) | `tml daemon` |
| **AI integration** | None / LSP workarounds | Native MCP server |

```bash
# All of this is one command
tml build app.tml                    # Compile
tml run app.tml                      # Run
tml test --coverage --profile        # Test + coverage + profiling
tml fmt src/ --write                 # Format in-place
tml lint src/ --fix                  # Lint with auto-fix
tml doc src/ --format=html           # Generate documentation
tml mcp                              # Start MCP server for AI
```

---

### 3. Embedded LLVM Backend (In-Process Compilation)

TML compiles source to object code in-process via an **embedded LLVM backend** (statically linked LLVM libraries). The link step runs as a separate process:

```
Source (.tml) -> Lex -> Parse -> Typecheck -> Borrow Check
             -> HIR -> THIR -> MIR -> LLVM IR -> Object File -> Executable
                        ^                         ^                ^
                   Coercions, dispatch        Embedded LLVM     Native OS linker
                   exhaustiveness             (in-process)      (link.exe/ld)
```

No clang/gcc subprocess for compilation. The LLVM IR-to-object pipeline runs in-process with O2 optimization. The linker is found by lookup (`%LLVM_DIR%`, the in-tree LLVM build, then `PATH`; on Windows MSVC `link.exe` is preferred over `lld-link`), see `compiler/src/backend/lld_linker.cpp`. For one loop, LLVM emits an AVX-512 vector loop; see [Performance](#performance) for the dated measurement.

The CLI accepts a target triple. Cross-target builds have not been verified in the December 2026 review (Linux and macOS were not checked):

```bash
tml build app.tml --target=x86_64-unknown-linux-gnu    # Linux
tml build app.tml --target=x86_64-apple-darwin          # macOS
tml build app.tml --target=x86_64-pc-windows-msvc       # Windows
```

---

### 4. Demand-Driven Query System with Red-Green Fingerprints

TML's compilation stages are queries: **memoized functions with dependency tracking**, in the style of `rustc`'s query system. Reuse across runs is narrower than in `rustc`: only the codegen-unit result (the LLVM IR text) is loaded from disk on a later run; the other stages store fingerprints and dependency edges but are recomputed (`docs/analysis/language-deep-review/07-incremental-cpp-health.md`, L-120).

```
QueryContext
  ├── ReadSource(path)     -> SourceFile       [fingerprinted]
  ├── Tokenize(source)     -> TokenStream      [fingerprinted]
  ├── Parse(tokens)        -> AST              [fingerprinted]
  ├── Typecheck(ast)       -> TypedAST         [fingerprinted]
  ├── Borrowcheck(typed)   -> Verified         [fingerprinted]
  ├── HirLower(verified)   -> HIR              [fingerprinted]
  ├── ThirLower(hir)       -> THIR             [fingerprinted]
  ├── MirBuild(thir)       -> MIR              [fingerprinted]
  └── CodegenUnit(mir)     -> LLVM IR          [fingerprinted + cached to disk]
```

On rebuild, the system uses a **red-green check**:
- **GREEN**: Input fingerprint unchanged -> skip the pipeline for that unit, load cached LLVM IR from disk
- **RED**: Input changed -> recompute, then check if downstream fingerprints actually changed

Scope: this is a file-granular IR replay cache. Whether a change that leaves a module's public API alone keeps downstream modules GREEN has not been measured.

---

### 5. THIR — Typed High-level IR with Exhaustiveness Checking

Between HIR and MIR, TML has a **THIR (Typed High-level IR)** pass that makes every implicit operation explicit before MIR generation. This is inspired by rustc's THIR but integrated as a first-class query stage:

| What THIR does | Before (HIR) | After (THIR) |
|---|---|---|
| **Materializes coercions** | `I8 + I32` (implicit widening) | `CoercionExpr(I8->I32, lhs) + rhs` |
| **Resolves method dispatch** | `x.to_string()` (unresolved) | `Display::to_string(x)` (resolved, monomorphized) |
| **Desugars operators** | `a + b` (might be overloaded) | `Add::add(a, b)` (explicit method call) |
| **Checks pattern exhaustiveness** | `when color { Red => ... }` | Warning: missing `Green`, `Blue` |

The exhaustiveness checker uses the **Maranget 2007 usefulness algorithm**, supporting enum variants, ranges, literals, wildcards, tuples, and structs.

THIR→MIR is the only MIR builder. It does not run for every file: files that import library code with a body, declare generics or implement `Drop` are compiled by the AST generator, which builds no HIR, THIR or MIR (`compiler/src/query/query_core.cpp`).

---

### 6. Syntax Designed for LLM Code Generation

Several syntax decisions in TML remove ambiguity (`[T]` for generics, `do(x)` for closures, `and`/`or`/`not`). The parser is a recursive-descent parser with **one-token lookahead as the goal**, not a strict LL(1) grammar: it also uses a second token (`peek_next`) and, at declaration heads such as `type` (struct versus enum), scans ahead and rewinds (`compiler/src/parser/parser_decl.cpp`).

#### Keywords & Operators

| Concept | Rust | Go | C++ | TML | Why |
|---------|------|-----|-----|-----|-----|
| Function | `fn` | `func` | `void f()` | `func` | Self-documenting |
| Logical AND | `&&` | `&&` | `&&` | `and` | Natural language |
| Logical OR | `\|\|` | `\|\|` | `\|\|` | `or` | Natural language |
| Logical NOT | `!` | `!` | `!` | `not` | Natural language |
| Pattern match | `match` | `switch` | `switch` | `when` | Intent-revealing |
| Unsafe block | `unsafe {}` | — | — | `lowlevel {}` | Accurate, not scary (a marker for the reader, not an enforced boundary: see Status) |
| Loop constructs | `for`/`while`/`loop` | `for` | `for`/`while`/`do` | `for x in xs`, `while c`, `loop (c)` | Three keywords, as in Rust; `loop` takes a parenthesised condition |
| Exclusive range | `0..10` | — | — | `0 to 10` | English-readable |
| Inclusive range | `0..=10` | — | — | `0 through 10` | English-readable |
| Error propagation | `expr?` | `if err != nil` | `throw` | `expr!` | Visible marker |
| Ternary | `if c { a } else { b }` | — | `c ? a : b` | `cond ? a : b` | C-style, readable |
| Pipe operator | — | — | — | `x \|> f` | Unix-style chaining |

#### Generics & References

| Concept | Rust | Go | C++ | TML | Why |
|---------|------|-----|-----|-----|-----|
| Generic syntax | `Vec<T>` | `[]T` | `vector<T>` | `Vec[T]` | `[` has no dual meaning with `<` |
| Nested generics | `Vec<Vec<T>>` | — | `vector<vector<T>>` | `Vec[Vec[T]]` | No `>>` ambiguity |
| Immutable ref | `&T` | `*T` | `const T&` | `ref T` | Words over symbols |
| Mutable ref | `&mut T` | implicit | `T&` | `mut ref T` | Explicit intent |
| Closures | `\|x\| x * 2` | `func(x) {}` | `[](x) {}` | `do(x) x * 2` | `\|` has no dual meaning |
| Lifetimes | `'a`, `'static` | — | — | Always inferred | Zero syntax noise |
| Directives | `#[test]` | `// +build` | `[[nodiscard]]` | `@test` | Clean, unambiguous |
| Route decorators | `#[get("/")]` | — | — | `@Get("/")` | Framework-integrated |
| Auto-derive | `#[derive(Debug)]` | — | — | `@auto(debug)` | Self-documenting |

#### Type System

| Concept | Rust | Go | C++ | TypeScript | TML | Why |
|---------|------|-----|-----|------------|-----|-----|
| Optional | `Option<T>` | `*T` / nil | `optional<T>` | `T \| null` | `Maybe[T]` | Intent-revealing |
| Some / None | `Some(x)` / `None` | — | — | — | `Just(x)` / `Nothing` | Self-documenting |
| Result type | `Result<T,E>` | `(T, error)` | — | — | `Outcome[T,E]` | Describes what it is |
| Traits | `trait` | `interface` | abstract class | `interface` | `behavior` | Self-documenting |
| Heap pointer | `Box<T>` | implicit | `unique_ptr<T>` | — | `Heap[T]` | Describes storage |
| Ref counted | `Rc<T>` | — | `shared_ptr<T>` | — | `Shared[T]` | Describes purpose |
| Atomic RC | `Arc<T>` | — | atomic shared_ptr | — | `Sync[T]` | Describes purpose |
| Clone | `.clone()` | — | `.clone()` | — | `.duplicate()` | No git confusion |
| Unit type | `()` | — | `void` | `void` | `Unit` | Named, explicit |
| Never type | `!` | — | `[[noreturn]]` | `never` | `Never` | Named, explicit |
| Type decl | `struct` / `enum` | `type struct` | `struct` / `enum` | `type` / `enum` | `type` (unified) | One keyword |

#### Integers, Floats & Strings

| Concept | Rust | Go | C++ | TML |
|---------|------|-----|-----|-----|
| Signed integers | `i8`..`i128` | `int8`..`int64` | `int8_t`..`int64_t` | `I8`..`I128` |
| Unsigned integers | `u8`..`u128` | `uint8`..`uint64` | `uint8_t`..`uint64_t` | `U8`..`U128` |
| Floats | `f32`, `f64` | `float32`, `float64` | `float`, `double` | `F32`, `F64` |
| String (owned) | `String` | `string` | `std::string` | `Str` |
| Mutable string | — | `string` | `std::string` | `Text` (SSO) |
| Interpolation | `format!("{x}")` | `fmt.Sprintf` | `std::format` | `"Hello {name}"` |
| Raw string | `r"text"` | `` `text` `` | `R"(text)"` | `r"text"` |
| Multiline | — | `` `multi` `` | — | `"""multi"""` |

#### Memory & Ownership

| Concept | Rust | Go | C++ | TML |
|---------|------|-----|-----|-----|
| Ownership | Move semantics | GC | Copy semantics | Move semantics |
| Borrow checker | Yes | No | No | Yes |
| Interior mutability | `Cell<T>`, `RefCell<T>` | implicit | — | `Cell[T]`, `RefCell[T]` |
| RAII / cleanup | `Drop` trait | `defer` | Destructors | `Drop` behavior |
| Memory safety | Compile-time | Runtime (GC) | Manual | Compile-time checks; known soundness defects are being repaired ([ADR-009](docs/adr/ADR-009-memory-model-soundness.md)) |
| Null safety | No null | `nil` | `nullptr` | No null (use `Maybe[T]`) |

The hypothesis behind these choices is that fewer overloaded symbols lead to fewer syntax errors in LLM-generated code. It has not been tested: the project's own papers state that it lacks formal experimental validation (`docs/papers/tml-language/13-future-work.md`).

---

### 7. Subprocess-Based Test Runner

TML's test runner uses a **Go-inspired subprocess architecture**: each test suite compiles to a standalone executable that streams results via NDJSON protocol, and results are cached by hash. Test speed is the main open problem of the tool chain, not a strength (see the measurements below).

| Metric | Value | Date, version, machine, document |
|--------|-------|----------------------------------|
| Test files | 2,007 `*.test.tml` (about 15,000 `@test` functions) | counted 2026-12-05, v0.3.92 |
| Tiny test file, cold (`--no-cache`) | 10.7 s (8.1-8.5 s of it generating IR) | 2026-12-05, v0.3.90 debug build, Windows 11 x64; `docs/analysis/general-review-2026-12/01-where-test-time-goes.md` |
| Typical `core` test file, cold | about 13.8 s | same measurement |
| Fully cached run of one tiny file | 2.06-2.13 s | same measurement |
| Cold full corpus | about 62 min, run stopped at 99% | 2026-07, `docs/analysis/tooling-performance/01-measurements.md` (machine not recorded there) |

No current measurement of the whole suite exists.

```bash
# Full suite
tml test

# Filter to one file
tml test --filter json_parse

# Run a specific module's tests only
tml test --suite=core/str --no-cache

# Full rebuild + coverage + profiling
tml test --no-cache --coverage --profile

# Profile with Tracy integration
tml test --profile
```

The runner is meant for **LLM-assisted debugging workflows**: run a targeted test, read the result, fix the code, re-run. At the times above, the compile step before each test (not the linker) dominates that loop.

```tml
use test

@test
func test_json_parsing() {
    let data = Json::parse("{\"key\": 42}")
    assert(data.is_object(), "should parse as object")
    assert_eq(data.get_i64("key"), 42 as I64, "key should be 42")
}

@bench
func bench_hash_fnv(b: Bencher) {
    b.iter(do() {
        fnv1a64("benchmark input string")
    })
}

@fuzz
func fuzz_parser(input: Slice[U8]) {
    let s = Str::from_utf8(input).unwrap_or("")
    let _ = Json::parse(s)  // Should never crash
}
```

Under the hood:
- **Subprocess isolation**: Each test suite compiles to a standalone EXE, runs as a subprocess. Crashes in one suite don't affect others
- **NDJSON protocol**: Results stream from subprocess to coordinator as structured JSON events
- **Hash-based caching**: Source file fingerprints determine what needs recompilation — unchanged suites skip compilation entirely
- **Suite batching**: Tests in the same directory are grouped into a single executable. `--suite=core/str` targets a specific module
- **Coverage tracking**: Function-level coverage via `TML_COVERAGE_FILE` env var, without LLVM profiling instrumentation
- **Benchmark baselines**: Save and compare performance across runs
- **Crash capture**: Backtraces on test failures
- **Filtered execution**: `--filter` narrows to specific files or test names for instant feedback

---

### 8. Integrated Documentation Generation

Documentation is extracted from source comments (`///` for items, `//!` for modules) and generated in three formats without any external tools:

```tml
//! Hash functions for data integrity and lookup tables.
//!
//! This module provides non-cryptographic hash functions optimized
//! for speed: FNV-1a (32/64-bit) and MurmurHash2 (32/64-bit).

/// Computes a 64-bit FNV-1a hash of the input string.
///
/// FNV-1a is a fast, non-cryptographic hash function with good
/// distribution properties. Suitable for hash tables and checksums.
///
/// @param input The string to hash
/// @returns A Hash64 value containing the computed hash
///
/// @example
/// let h = fnv1a64("hello")
/// println(h.to_hex())  // prints hex representation
pub func fnv1a64(input: Str) -> Hash64 { ... }
```

```bash
tml doc lib/ --format=html      # Interactive HTML docs
tml doc lib/ --format=json      # Machine-readable JSON
tml doc lib/ --format=markdown  # Markdown for GitHub wikis
```

---

### 9. Built-In Linter with Semantic Analysis

The linter combines text-based style checking with AST-based semantic analysis:

```bash
tml lint src/
# W001: Unused variable 'temp' at line 42
# S003: Line exceeds 100 characters at line 87
# C001: Function 'process_data' has cyclomatic complexity 15 (max: 10)

tml lint src/ --fix   # Auto-fix where possible
```

Rule categories:
- **Style (S)**: Indentation, line length, naming conventions, trailing whitespace
- **Warnings (W)**: Unused variables, imports, functions, parameters
- **Complexity (C)**: Function length, cyclomatic complexity, nesting depth

---

### 10. Conditional Compilation with Platform Symbols

Built-in preprocessor with auto-detected platform symbols:

```tml
#if WINDOWS
func get_home() -> Str { return env::var("USERPROFILE") }
#elif MACOS
func get_home() -> Str { return env::var("HOME") }
#elif LINUX
func get_home() -> Str { return env::var("HOME") }
#endif

#ifdef DEBUG
func log(msg: Str) { print("[DEBUG] {msg}\n") }
#endif
```

Predefined symbols include: `WINDOWS`, `LINUX`, `MACOS`, `X86_64`, `ARM64`, `PTR_64`, `DEBUG`, `RELEASE`, `TEST`, and more.

---

### 11. SIMD-Optimized Native JSON Engine

TML's JSON parser is not a library written in TML — it's a **native C++ engine compiled into the runtime** with V8-inspired optimizations:

- **SSE2/AVX2 whitespace skipping**: Processes 16 bytes per cycle using `_mm_cmpeq_epi8` to find spaces, tabs, and newlines in parallel
- **SIMD string scanning**: Vectorized search for quotes, backslashes, and control characters — critical for large string values
- **SWAR hex parsing**: Parses 4 hex digits of `\uXXXX` escapes in a single register operation
- **O(1) character classification**: Pre-computed 256-entry lookup tables (`kCharFlags`) for instant character categorization
- **Zero-copy parsing**: Uses `std::string_view` to avoid allocations during parse

The JSON engine is exposed to TML code through a handle-based FFI:

```tml
use std::json::Json

let data = Json::parse("{\"users\": [{\"name\": \"Alice\"}]}")
let name = data.get_path_string("users.0.name")  // "Alice"
let json_str = data.to_string()                   // Round-trips cleanly
```

---

### 12. Go-Inspired Concurrency Primitives

TML's concurrency model draws on Go's design and is implemented as native C runtime functions:

**Channels** — Go-style bounded MPMC (Multi-Producer Multi-Consumer):

```tml
use std::sync::channel

let (tx, rx) = channel[I32](10)  // Bounded channel, capacity 10

// Producer thread
thread::spawn(do() {
    tx.send(42)
    tx.send(99)
})

// Consumer
let value = rx.recv()  // Blocks until data available
```

The channel implementation uses platform-native primitives (`CRITICAL_SECTION` + `CONDITION_VARIABLE` on Windows, `pthread_mutex_t` + `pthread_cond_t` on POSIX) with a circular buffer for efficient storage. Non-blocking variants (`try_send`, `try_recv`) are also available.

**Full sync toolkit** — all backed by native C:

| Primitive | Implementation | Inspiration |
|-----------|---------------|-------------|
| `Mutex[T]` | `SRWLOCK` (Win) / `pthread_mutex_t` | Rust |
| `RwLock[T]` | `SRWLOCK` shared/exclusive | Rust |
| `Channel[T]` | Circular buffer + condition vars | Go |
| `Sender[T]`/`Receiver[T]` | MPSC on top of channels | Go + Rust |
| `Arc[T]` | Atomic reference counting | Rust |
| `AtomicI32/I64/Bool` | `InterlockedExchange` / `__sync_*` | Go + Rust |
| `Barrier` | Count-based synchronization | Go `sync.WaitGroup` |
| Async/Await | Task queue + cooperative scheduler | Rust Futures |

---

### 13. HTTP Server

TML ships an HTTP/1.1 server built in TML (68 source files under `lib/std/src/http`, counted 2026-12-05). One measurement exists: **183,296 requests/second** at 50 connections with static responses on 2026-03-22 (v0.2.1, Windows 10 Pro, 32 logical cores, bombardier, TML debug build), against 139K for a 32-process Node.js cluster on the same machine (`docs/benchmarks/results-2026-03-22.md`). A later regression to 8K req/s (bombardier) is open and uninvestigated (task `phase37a_http-performance`), so the figure does not describe the current server.

```tml
use std::http::{HttpServer, Request, Response, Router}

func main() {
    let router = Router::new()
    router.get("/", do(req: Request) -> Response {
        Response::ok("Hello, World!")
    })
    router.get("/users/:id", do(req: Request) -> Response {
        let id = req.param("id")
        Response::json(`{"id": {id}}`)
    })

    let server = HttpServer::new(router)
    server.listen(8080)
}
```

**Features:**
- **Radix tree router** with parameterized routes (`:id`, `*wildcard`)
- **HTTP/1.1 compliance**: chunked transfer-encoding (RFC 7230), Expect: 100-continue, keep-alive, idle timeouts
- **Middleware pipeline**: `onRequest`, `preHandler`, `onResponse`, `onError` hooks
- **Route decorators**: `@Get`, `@Post`, `@Put`, `@Delete`, `@Patch` with auto-registration
- **Controller pattern** for structured route organization
- **URL percent-decoding**, proper `405 Method Not Allowed` with `Allow` header, `501 Not Implemented`
- **IOCP (Windows) and thread pool** worker models
- **WebSocket** (RFC 6455) with frame codec, masking, and handshake
- **HTTP/2** (RFC 7540) binary frame codec with HPACK header compression (RFC 7541)

---

### 14. Async Network Stack

An async runtime inspired by Rust's Futures and Tokio. `Executor` is single-threaded; `MultiExecutor` runs tasks on worker threads (`lib/std/src/runtime/multi_executor.tml`):

```tml
use std::runtime::multi_executor::MultiExecutor

var exec = MultiExecutor::new(2)  // 2 worker threads

exec.submit(do(data: I64) {
    println("Task running with data: " + data.to_string())
}, 42)

// Start workers, process all tasks, then shut down
exec.run()
exec.destroy()
```

| Component | Description | Inspiration |
|-----------|-------------|-------------|
| `Executor` | Single-threaded cooperative executor that polls futures to completion | Tokio |
| `MultiExecutor` | Worker threads over one shared task queue | Tokio |
| `Future[T]` | Cooperative async with `Poll[T]` (`Ready`/`Pending`) | Rust |
| `AsyncRead`/`AsyncWrite` | Async I/O behaviors with buffered variants | Tokio |
| `select2` | Race two futures, return first to complete | Tokio `select!` |
| `Promise[T]` | JavaScript-style resolve/reject/then/catch/all/race | JS Promises |
| `Observable[T]` | Reactive streams with 8 operators + Subject variants | RxJS |
| `Poller` | Platform I/O polling (epoll/WSAPoll) | mio |
| `TimerWheel` | O(1) hashed 2-level timer wheel | Tokio |
| `EventLoop` | Single-threaded event orchestration | Node.js/libuv |

---

### 15. Tracy Profiler Integration

TML integrates the [Tracy](https://github.com/wolfpld/tracy) profiler. The compiler has instrumented zones, and TML programs can open zones with `profiler::begin`/`profiler::end`:

```bash
# Build with Tracy profiling
scripts\build.bat --profile

# Run with profiling — connect Tracy GUI to see real-time flamegraphs
tml run app.tml --profile
tml test --profile
```

Compiler zones are in the lexer, parser, type checker, HIR and MIR builders, MIR passes, LLVM backend, linker step, query context and test coordinator. The profiler functions are no-ops when `PROFILE` is not defined. With the zones active, the 2026-03-22 HTTP benchmark recorded 13% lower throughput (159K against 183K req/s; `docs/benchmarks/results-2026-03-22.md`).

---

### 16. Pipe Operator

Left-associative pipe operator for readable data transformation chains:

```tml
// x |> f       → f(x)
// x |> f(a)    → f(x, a)
// x |> .method → x.method()

let result = data
    |> parse_json
    |> .get("users")
    |> filter_active
    |> .len()
```

---

## Language at a Glance

```tml
// Types: I8-I128, U8-U128, F32, F64, Bool, Char, Str
let name: Str = "TML"
let mut counter: I32 = 0

// Maybe[T] (like Option) and Outcome[T, E] (like Result)
let value: Maybe[I32] = Just(42)
let result: Outcome[I32, Str] = Ok(100)

// Pattern matching with 'when'
when value {
    Just(n) => println(n.to_string()),
    Nothing => println("empty")
}

// Error propagation with !
func load() -> Outcome[Data, Str] {
    let content = read_file("data.json")!
    let parsed = parse(content)!
    return Ok(parsed)
}

// Closures with 'do'
let doubled = numbers.map(do(x) x * 2)

// Behaviors (traits)
pub behavior Hashable {
    pub func hash(this) -> I64
}

// Generics with [T] instead of <T>
func first[T](items: Slice[T]) -> Maybe[ref T] {
    return items.get(0)
}

// Enums with data
type Message {
    Text(Str),
    Number(I32),
    Quit
}

// Template literals
let greeting = `Hello, {name}! You have {count} messages.`

// Pipe operator
let result = input |> parse |> validate |> .to_string()
```

---

## Standard Library

The standard library has the modules below. A module being listed means it exists; it does not mean every function in it works (see Status):

| Module | Contents |
|--------|----------|
| **Core Library** | |
| `core::array` | Fixed-size arrays with map, zip, get, first, last |
| `core::iter` | Iterator adapters (map, filter, fold, chain, zip, enumerate, ...) |
| `core::option` | Maybe[T] with combinators |
| `core::result` | Outcome[T, E] with combinators |
| `core::str` | 58 string functions (split, trim, contains, replace, parse, ...) |
| `core::slice` | Slice[T] and MutSlice[T] fat pointers |
| `core::fmt` | Display, Debug, binary/hex formatting |
| `core::cmp` | Ordering, PartialEq, PartialOrd, min, max, clamp |
| `core::hash` | Hash behavior for hash-based collections |
| `core::cell` | Interior mutability (Cell, RefCell, OnceCell, LazyCell) |
| `core::mem` | Memory operations (size_of, align_of, swap, replace) |
| `core::alloc` | Heap[T], Shared[T], Sync[T], Arena, Pool[T] smart pointers |
| `core::encoding` | base64, hex, percent, base32/36/58/62/85/91 (14 formats) |
| `core::future` | Future behavior, Poll[T], Context, Waker, select2 |
| `core::simd` | SSE2 intrinsics (I32x4, F32x4, U8x16) |
| **Standard Library** | |
| `std::collections` | List, HashMap, HashSet, Queue, Stack, Buffer, BTreeMap, Deque |
| `std::file` | File I/O, Path operations, directory traversal |
| `std::http` | HTTP server, client, router, middleware, WebSocket, HTTP/2 |
| `std::json` | JSON parsing (native SIMD parser), serialization, builder pattern |
| `std::net` | TCP/UDP sockets, DNS, TLS with ALPN |
| `std::hash` | FNV-1a, MurmurHash2, ETag generation |
| `std::crypto` | SHA, AES-GCM, ChaCha20, RSA, ECDSA, Ed25519, X.509, HMAC |
| `std::zlib` | Deflate, gzip, brotli, zstd compression |
| `std::sqlite` | SQLite3 FFI bindings (Database, Statement, Row, Value) |
| `std::regex` | Thompson's NFA engine (no exponential backtracking) |
| `std::sync` | Mutex, RwLock, Barrier, channels, atomics |
| `std::thread` | Thread spawning, thread-local storage |
| `std::stream` | Composable streams (Duplex, PassThrough, Pipeline, Transform) |
| `std::aio` | Async I/O event loop (epoll/WSAPoll, timer wheel) |
| `std::math` | Trig, exponential, rounding, constants (PI, E, TAU, ...) |
| `std::datetime` | Date, Time, DateTime, SystemTime, Duration |
| `std::random` | ThreadRng, Random trait, distributions |
| `std::glob` | Pattern matching and directory walking (*, ?, **, [a-z], {a,b}) |
| `std::os` | Environment variables, system info, CLI args |
| `std::log` | Structured logging with levels and sinks |
| `std::search` | BM25 text index, HNSW vector index, TF-IDF vectorizer, SIMD distance |
| `std::msgpack` | MessagePack binary serialization — encoder, decoder, type system |
| `std::protobuf` | Protocol Buffers wire format — full proto3, .proto parser, TML codegen |
| `std::promise` | JavaScript-style Promise[T] with resolve/reject/then/catch/all/race |
| `std::observable` | Reactive streams with 8 operators + Subject variants |

---

## Performance

Each row is one measurement with its date, version, machine and document. Nothing here describes the language as a whole.

| Benchmark | TML | Rust | Ratio | Date, version, machine, document |
|-----------|-----|------|-------|----------------------------------|
| Sum over a list of 10M I64 with a pointer-stepping `for` loop, 10 iterations, release, O2 | 4.32B ops/s | 4.57B ops/s (rustc 1.93) | 1.06× | 2026-04-15, TML v0.3.27, machine not recorded; `docs/patches/v0.3.26-0.3.36.md` |

LLVM emitted a `<8 x i64>` AVX-512 loop with 4 accumulators (32 elements per iteration) for that loop. It is one hand-tuned loop, not a closure or adapter chain (`docs/analysis/language-deep-review/08-design-coherence.md`, L-145).

A broader comparison exists in `docs/analysis/benchmark/` (2026-04-13, TML v0.3.1). It ran TML programs in debug mode against Rust in release mode, which the document names as its largest confound, and found TML slower on most workloads (for example struct creation and access 4-15×, cold compilation 25-31×, binary size 2.3-2.5× larger). It has not been repeated with a release build.

---

## Compiler Architecture

```
tml/
├── compiler/           # C++ compiler (~286,000 lines in src/ and include/, counted 2026-12-05)
│   ├── src/
│   │   ├── lexer/      # Tokenizer
│   │   ├── parser/     # Recursive-descent parser
│   │   ├── types/      # Type checker
│   │   ├── borrow/     # Borrow checker (NLL + Polonius)
│   │   ├── hir/        # High-level IR
│   │   ├── thir/       # Typed HIR (coercions, dispatch, exhaustiveness)
│   │   ├── mir/        # Mid-level IR (SSA, optimization passes)
│   │   ├── codegen/    # LLVM IR generation
│   │   ├── query/      # Demand-driven query system (fingerprints; codegen units persist across runs)
│   │   ├── backend/    # Embedded LLVM backend (in-process IR → .obj)
│   │   ├── testing/    # Subprocess test coordinator (NDJSON protocol)
│   │   ├── mcp/        # MCP server (JSON-RPC 2.0, 25 tools)
│   │   ├── doc/        # Documentation generator + semantic search
│   │   ├── format/     # Code formatter
│   │   └── cli/        # CLI, builder, linter, profiler
│   └── include/        # Headers
├── lib/                # ~313,000 lines of TML (counted 2026-12-05)
│   ├── core/           # Core library (alloc, iter, str, fmt, cell, encoding, ...)
│   ├── std/            # Standard library (http, crypto, sqlite, stream, aio, ...)
│   └── test/           # Test framework (assert, bench, fuzz, coverage)
├── docs/               # Specs, user guide, package docs
└── scripts/            # Build scripts (Zig CC, MSVC, Clang)
```

## License

**Apache License 2.0** - see [LICENSE](LICENSE) file.

## Acknowledgments

- **Rust** - Ownership model, borrow checking, pattern matching, THIR/MIR architecture, query-based compilation
- **V8 (Google)** - JSON parser design: SIMD whitespace skipping, SWAR hex parsing, lookup-table character classification
- **Go** - Channel-based concurrency, bounded MPMC channels, goroutine-inspired async runtime, thread-safe primitives design
- **LLVM** - Code generation backend (in-process IR → .obj)
- **Tracy** - Real-time frame profiler
- **Zig** - Default C/C++ compiler toolchain (Zig CC = Clang 20 + bundled libc + LLD)
- **MCP (Anthropic)** - Model Context Protocol specification for AI-compiler integration
