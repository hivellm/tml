# TML Changelog

All notable changes to the TML project are documented in the patch notes directory.

**Full patch notes:** [`docs/patches/`](docs/patches/)

---

## Releases

| Version | Date | Highlights |
|---------|------|------------|
| [0.3.87](docs/patches/v0.3.87.md) | 2026-07-22 | **`drop_in_place` fixed; smart pointers run payload destructors (phase0b, L-022)** — the intrinsic was unrecognized by the compiler (self-recursed to stack overflow), so `Heap`/`Shared`/`Sync` `mem_free`'d without dropping the payload (`Heap[File]` leaked the fd). Added `drop_in_place` recognition + monomorphized-T drop-glue emission (`intrinsics.cpp` + `analyze_drop_shape`/`emit_drop_in_place_glue` in `drop.cpp`); wired Heap/Shared/Sync drop; replaced List copy-to-drop `memcpy` with `drop_in_place`; removed the hardcoded `Heap__`-inner enum-glue block + a documented leak. Probe: Heap/Shared/nested/enum-payload each drop exactly once, strong-count restored. Residual (pre-existing): double-nested generic-inner `Heap[Heap[Shared[I64]]]` mis-parses T (arity-blind `__` split) and leaks innermost — no crash. |
| [0.3.77–0.3.86](docs/patches/v0.3.77-0.3.86.md) | 2026-07-18–20 | **Shared-stdlib fast-path ENABLED + strict move semantics ON by default** — auto-deref `ref` operands in binary ops (phase27d); fast-path gating bugs fixed then **enabled** via zero-body bootstrap + reference-driven emission (phase43a Option B, F-006); phase24 band-aid revert + structural clone-glue for `ptr_read_clone` (phase26c); **collection borrow accessors** (F-021 closed) + `mut this` mutators with get_ref-then-mutate detection (phase26e/26g); test-dispatcher false-pass-on-panic fix (phase44a); **std/collections standalone heap corruption** — three independent bugs (phase44b); compiler-tml excluded from all tooling + TOML parser array-comment hang fix; **strict move semantics ON by default** (phase0a). |
| [0.3.67–0.3.76](docs/patches/v0.3.67-0.3.76.md) | 2026-07-17–18 | **Tooling & incremental-cache hardening** — MCP tools route through the warm compile daemon (phase40a) + release compiler build for daily use (phase40b); **suite-mode test aggregation by default** (phase41a, F-005); Shared-stdlib fast-path root-caused + F-012 LLVM backend reuse (phase41b); `str::replace` K001 dangling-ref fix (bare-name free-function collision, phase27e); **test-result cache revival + content-aware invalidation** (phase41c); close daemon/ast.bin/meta staleness holes + real cache invalidate (phase42b); session-scoped stable-key incr.bin + IR-store GC (phase42a); **LRU cache eviction + import-driven meta loading** (phase42c); Shared-stdlib fast-path two codegen blockers fixed, enablement still gated (phase43a, F-006/F-007). |
| [0.3.57–0.3.66](docs/patches/v0.3.57-0.3.66.md) | 2026-07-16 | **ERA 0 Phase B: borrow ownership facts + Rust-faithful move semantics** — borrow ownership facts exported + def-span join proven (phase26b Step 2); sound container read-outs + destroy-releases (Step 3); **F-020 `ref` migration complete** (copy-hazard sweep wave 2); move dataflow activated + staged strict-moves flag (phase26f 1.1–1.2); **Rust-faithful `Copy` classification, blast radius 53 → 0** (1.2b); fact-driven drop suppression (1.3); remove container field-drop leak special-case (1.4); **conditional-move drop-flag elaboration** (1.5); strict-moves re-sweep to 0 (1.6); move-semantics milestone gates (1.7). |
| [0.3.47–0.3.56](docs/patches/v0.3.47-0.3.56.md) | 2026-05-02 – 2026-07-16 | **C-frontend parsing completed + ERA 0 stabilization begins** — C-frontend parser skips MSVC `__declspec` / GCC `__attribute__` (phase0z), eliminates the parenthesized-declarator SIGSEGV (phase24h), parses pointer-returning function definitions; **function-like macros + GCC `,##__VA_ARGS__` comma-elision** (phase24i); CBlockItem/CStmt/CExpr/CInit migrated to `Shared[T]` (phase24j); codegen-level structural fix for the Shared/HashMap/List.get aliasing class (phase24n); **ERA 0 determinism harness + adversarial allocator** (phase25a); **LLVM verifier as hard error on every emission path** (phase25b); F-013 refcount-bleed fix in `Shared` (ADR-009 B3, phase26b); stdlib copy-hazard sweep wave 1 (phase26d). |
| [0.3.37–0.3.46](docs/patches/v0.3.37-0.3.46.md) | 2026-04-18 – 2026-05-02 | **C17 frontend brought online + Heap→Shared migration begins** — TML-native coverage library scaffold (LCOV/Cobertura/JSON/HTML SPA reporter); **self-contained LLVM bootstrap** + version wiring fix; **C17 frontend parser unblocked** (phase24) with value-pass (24b) and typedef-as-func-param (24c) crash fixes; StructRef/UnionRef/EnumRef Heap-borrow-drop (24d), CType deep-clone via `impl Duplicate` (24e), `declarator_name_heap` (24f); **structural `Heap[T]` → `Shared[T]` migration in the C-frontend type system** (phase24g); `List[Str]::push` K001 codegen fix (phase0y). |
| [0.3.26–0.3.36](docs/patches/v0.3.26-0.3.36.md) | 2026-04-15–16 | **Rust parity for list iteration** (pointer-stepping, @inline, constant stride → AVX-512; 1.06× Rust), **std::protobuf** (11 modules, .proto parser + codegen), **4.4× faster cold check** (meta cache persistence), **SSO for Text** (≤23 chars inline, zero malloc), compiler-identifier interning, **full UzDB feedback response** (pipe-hang fix, MCP timeout, stderr routing, BTreeMap IntoIterator, int literal inference, `tml install` TML-dep resolver + `tml.lock`, async-file MVP + design doc, + 4 pre-existing bug fixes), **inline digit-extraction `I*::to_string`** + **HeapValidate-free `tml_str_free`** (41→31 ns/op, 24 %), **heap-mode fast path for `Text.print`/`println`** (no alloc+copy on log output). v0.3.34–v0.3.36 reserved. |
| [0.3.20–0.3.25](docs/patches/v0.3.20-0.3.25.md) | 2026-04-15 | BTreeMap for-in, 13 i32 fallbacks removed, K001 struct forward-ref fix, U128 display, std::msgpack, i128 arithmetic, parallel CGU codegen |
| [0.3.10–0.3.19](docs/patches/v0.3.10-0.3.19.md) | 2026-04-14–15 | LLVM select (CMOV), --release end-to-end, insertvalue structs, NRVO sret, DLL cache+preload, release DLLs (2.93×), daemon (22ms), match diagnostic, remove LLD (−26%), File::sync |
| [0.3.0–0.3.9](docs/patches/v0.3.0-0.3.9.md) | 2026-04-11–14 | Language ergonomics sprint, self-hosting port, K001 fixes (str/bool/enum), crypto linking, switch codegen, @inline, short-circuit, bounds-check elim |
| [0.2.10–0.2.16](docs/patches/v0.2.10-0.2.16.md) | 2026-04-03–11 | MIR validation, std::ia (AI), std::db (ORM/SQLite), optional chaining, let-else, self-hosting frontend, language docs overhaul |
| [0.2.0–0.2.9](docs/patches/v0.2.0-0.2.9.md) | 2026-03-19–04-03 | Query compilation, embedded LLVM/LLD, 35+ stdlib modules, HTTP/2, WebSocket, SIMD, Tracy profiler, DevTools inspector, Rust parity sprint |
| [0.1.0](docs/patches/v0.1.0.md) | 2025-12-22 | Initial release |

## Component Changelogs

For changes scoped to a specific component:

| Component | Changelog |
|-----------|-----------|
| **Compiler** | [compiler/CHANGELOG.md](compiler/CHANGELOG.md) |
| **Core Library** | [lib/core/CHANGELOG.md](lib/core/CHANGELOG.md) |
| **Standard Library** | [lib/std/CHANGELOG.md](lib/std/CHANGELOG.md) |
| **Test Framework** | [lib/test/CHANGELOG.md](lib/test/CHANGELOG.md) |
| **Backtrace** | [lib/backtrace/CHANGELOG.md](lib/backtrace/CHANGELOG.md) |
