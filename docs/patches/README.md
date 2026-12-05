# TML Patch Notes

Detailed release notes, grouped in batches of ten versions per file.

| File | Versions | Dates | Summary |
|------|----------|-------|---------|
| [v0.3.77-0.3.86.md](v0.3.77-0.3.86.md) | 0.3.77 – 0.3.86 | 2026-07-18–20 | Auto-deref `ref` in binary ops, Shared-stdlib fast-path ENABLED (zero-body bootstrap), phase24 band-aid revert + `ptr_read_clone` clone-glue, collection borrow accessors + `mut this` mutators, std/collections heap-corruption fixes, strict move semantics ON by default |
| [v0.3.67-0.3.76.md](v0.3.67-0.3.76.md) | 0.3.67 – 0.3.76 | 2026-07-17–18 | MCP tools via warm daemon, release compiler build, suite-mode test aggregation (F-005), `str::replace` K001 fix, test-result cache revival + content-aware invalidation, session-scoped incr.bin + IR-store GC, LRU eviction, Shared-stdlib fast-path root-caused |
| [v0.3.57-0.3.66.md](v0.3.57-0.3.66.md) | 0.3.57 – 0.3.66 | 2026-07-16 | ERA 0 Phase B: borrow ownership facts exported + def-span join, sound container read-outs, F-020 `ref` migration, move dataflow + strict-moves flag, Rust-faithful `Copy` classification (blast radius 53→0), conditional-move drop-flag elaboration, move-semantics milestone gates |
| [v0.3.47-0.3.56.md](v0.3.47-0.3.56.md) | 0.3.47 – 0.3.56 | 2026-05-02 – 2026-07-16 | C-frontend parser: skip `__declspec`/`__attribute__`, kill parenthesized-declarator SIGSEGV, pointer-returning fn defs, function-like macros + `,##__VA_ARGS__`; CBlockItem/CStmt/CExpr/CInit → `Shared`; ERA 0 determinism harness, LLVM verifier hard error, F-013 refcount-bleed fix, copy-hazard sweep wave 1 |
| [v0.3.37-0.3.46.md](v0.3.37-0.3.46.md) | 0.3.37 – 0.3.46 | 2026-04-18 – 2026-05-02 | TML-native coverage scaffold, self-contained LLVM + version wiring, C17 frontend parser unblocked, value-pass / typedef-as-func-param crash fixes, StructRef/UnionRef/EnumRef Heap-borrow-drop, CType deep-clone, structural `Heap[T]`→`Shared[T]` migration, `List[Str]::push` K001 fix |
| [v0.3.26-0.3.36.md](v0.3.26-0.3.36.md) | 0.3.26 – 0.3.30 (31–36 reserved) | 2026-04-15–16 | Rust parity for list iteration, `std::protobuf`, meta-cache persistence (4.4× faster cold check), SSO for `Text`, full UzDB feedback response |
| [v0.3.20-0.3.25.md](v0.3.20-0.3.25.md) | 0.3.20 – 0.3.25 | 2026-04-15 | BTreeMap for-in, i32 fallbacks removed, K001 struct-forward-ref fix, U128 display, `std::msgpack`, i128 arithmetic, parallel CGU codegen |
| [v0.3.10-0.3.19.md](v0.3.10-0.3.19.md) | 0.3.10 – 0.3.19 | 2026-04-14–15 | LLVM `select` (CMOV), `--release` end-to-end, `insertvalue` structs, NRVO sret, DLL cache + preload, release DLLs (2.93×), daemon (22 ms), `match` diagnostic, remove LLD (−26%), `File::sync` |
| [v0.3.0-0.3.9.md](v0.3.0-0.3.9.md) | 0.3.0 – 0.3.9 | 2026-04-11–14 | Language ergonomics sprint, self-hosting port, K001 fixes (str/bool/enum), crypto linking, `switch` codegen, `@inline`, short-circuit, bounds-check elim |
| [v0.2.10-0.2.16.md](v0.2.10-0.2.16.md) | 0.2.10 – 0.2.16 | 2026-04-03–11 | MIR validation, `std::ia` (AI), `std::db` (ORM/SQLite), optional chaining, `let-else`, self-hosting frontend, language docs overhaul |
| [v0.2.0-0.2.9.md](v0.2.0-0.2.9.md) | 0.2.0 – 0.2.9 | 2026-03-19 – 2026-04-03 | Query compilation, embedded LLVM/LLD, 35+ stdlib modules, HTTP/2, WebSocket, SIMD, Tracy profiler, DevTools inspector, Rust parity sprint |
| [v0.1.0.md](v0.1.0.md) | 0.1.0 | 2025-12-22 | Initial release |
