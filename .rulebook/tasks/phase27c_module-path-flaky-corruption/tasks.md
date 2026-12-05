# phase27c — Flaky Heap-Corruption in Module-Path Resolution (nondeterministic typecheck)

> Discovered during phase26f 1.5/1.6 (2026-07-16, reported by the codegen agent).
> Some `tml run`/`tml build` invocations on files importing `core::alloc` + `std`
> modules **intermittently** fail typecheck with a nondeterministic
> `Module '::alloc::::' not found` — dropped/garbled path segments, and the error
> string VARIES run-to-run (classic uninitialized-read / use-after-free signature in
> the C++ module resolver, not a logic bug). **Reproduced on the pre-1.5 v0.3.63
> binary → pre-existing, NOT from the move-semantics work.** Low frequency (3/183
> files hit it during the 1.6 sweep; determinism canaries stayed 30/30), but it is
> memory corruption inside the compiler itself — it will bite harder as the corpus
> grows and undermines the determinism guarantee ERA 0 is built on.

## 1. Implementation
- [ ] 1.1 Build a reliable repro harness: identify the 3/183 sweep files that hit `corrupt_hits` (see phase26f `specs/blast-radius/spec.md` re-measurement table + the 1.6 sweep logs), loop each N=200 under the adversarial allocator env; record hit-rate per file and the full set of garbled error strings. If ASan-style tooling is impractical on the Zig CC build, use `TML_ALLOC_POISON`-equivalent instrumentation on the compiler-side allocations or targeted debug logging in the module resolver
- [ ] 1.2 Root-cause: trace the module-path string's lifetime through the resolver (import parse → path segment storage → lookup key construction). The varying error text means the bytes backing the path are freed or overwritten while still referenced — find the exact owner/borrower pair (research-first rule: no fixes before the mechanism is proven with file:line)
- [ ] 1.3 Fix at the root (ownership/lifetime of the path storage), not by re-ordering lookups to mask the read
- [ ] 1.4 Gate: the repro harness at 200/200 clean per affected file; determinism corpus adversarial at/above floors; no new K002; core/alloc + collections suites at baseline

## Notes of the read-only pass (2026-12-05)
- Reproduced on v0.3.91: 1 of 10 compiles of `scripts/fixtures/let_move_double_drop_probe.tml` (a changed comment per run) failed with `[T027] Module '::::shared::' not found` and `Module 'std::' not found`; the same probe failed 1 of 10 inside the pre-push gate. Whole segments are emptied, the others are intact.
- From the parser on the segments are owned strings (`parse_use_decl` in `compiler/src/parser/parser_decl_impl.cpp`). No code that writes them after the parse was found. They are already wrong when `process_use_decl` starts (`compiler/src/types/checker/core.cpp`), so the damage happens between the end of the parse and the first pass of the checker.
- A cached run cannot show the defect: on a codegen cache hit `compiler/src/cli/builder/builder_run.cpp` runs the type check again and discards its errors. Clean cached runs prove nothing; only runs that compile count.
- `tml build` has its own lex, parse and check without the query layer and showed the same symptom in July, so the query cache is not the cause.
- Candidates left: heap corruption on the main thread by an earlier stale free or write (most likely); the detached plugin preload thread, which still destroys its captures after it signals done (`compiler/src/plugin/loader.cpp`); wrong bytes at parse time (unlikely: that gives garbage of the right length, not empty strings).
- Next step for 1.2: checkpoints on the raw bytes of every segment at the end of the parse, at the start of the type check and at the entry of `process_use_decl`; `HeapValidate` at the same points; hardware watchpoints on the segments to name the writer. PageHeap needs administrator rights and a system change: only with the owner's approval.
- Harness for 1.1: `.sandbox/mp_stress.sh` (scratch, written and not yet run).

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
