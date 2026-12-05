## 1. Implementation
- [ ] 1.1 Commit baseline: the three repairs in the tree (phase0w, phase0p, phase0o) are committed first, so the pre-repair compiler is a commit; record its identity and re-run the Cycle 2 probes on it (three builds, three runs each) as the baseline
- [ ] 1.2 Open council Cycle 3 per 06-next-cycle-plan.md: dossier pointer in fixed-index.md, current-cycle section of 00-compiled.md, launch with --new-cycle; answer the judge's requests
- [ ] 1.3 Verify the sites for the judge: declaration rule (compiler/src/codegen/llvm/decl/enum.cpp gen_enum_decl and gen_enum_instantiation), construction (expr/call_enum.cpp), matching (control/when.cpp), whole-value copies, the registry rebuild rules (core/llvm_types.cpp:864-909, decl/llvm_struct_decl.cpp:186-222) and the MIR rule (codegen/mir_codegen.cpp emit_enum_def); state which of them the repair must change
- [ ] 1.4 Repair in the AST generator: one rule decides both the reserved payload and the field offsets of a variant, for non-generic and generic enums; no field access outside the value
- [ ] 1.5 Regression tests under compiler/tests/compiler/regression/: the Cycle 2 enum case (construction, read where built, helper return, by-value argument, value held between two sentinels) plus the shapes (I8, I64, I8) and a four-field mixed-width variant; each asserts every field and both sentinels
- [ ] 1.6 Run hypothesis H3 of file 11 (an enum declared in one module and rebuilt from the registry in another unit: same size and offsets on both sides) and H4 (access in place through a reference to an enum held in a struct); repair what they show or record it as open with the evidence
- [ ] 1.7 Matched validation: Cycle 2 probes before and after on the same machine, three builds and three runs each: accesses fit the allocation, copies preserve the payload, every field and sentinel predicate passes, exit code 0, struct controls unchanged; report the crash at exit separately if it remains
- [ ] 1.8 Gate: the enum, option, result and when suites of compiler/tests and lib/core, the suites that crashed in the full run of 2026-12-05 for memory errors (std/db, std/http, std/protobuf) compared with that baseline, repeated before reading. Read four files of lib/core/tests on their own, three runs each: option_zip, option_zip_with2, option_inspect, outcome_transpose2. They still crash on v0.3.94 (0xC0000409, 0xC00000FF) after the number repair made the rest of their folders pass. Not traced; they are candidates only because they build tuple or nested enum payloads
- [ ] 1.9 Update or create documentation covering the implementation (docs/specs for enum layout, file 11 of the general review with the outcome, patch note, CHANGELOG, VERSION)
- [ ] 1.10 Write tests covering the new behavior
- [ ] 1.11 Run tests and confirm they pass

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
