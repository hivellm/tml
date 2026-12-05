**Position.** Smallest discriminating matrix: control + local packed + imported packed + Bool field, all through `tml test`, caller-side mutation only, IR capture opportunistic. Drop SIMD, drop repr, drop AST/MIR cross-generator pair from required set. E's scope too big, F's size_of dependency too fragile, C/D verification gates eat the hour.

## Strongest objection per scope

**Packed-only local/imported/control (A, F).** Two flaws. First, by-value helper mutation: A Case 2 `write_a(p:IP, v:I8)` takes `p` by value, mutates the copy, caller's `x` unchanged. The post-write `assert_eq(read_b(x), ...)` passes trivially even if layout is broken. **RECOMMENDATION:** mutation must happen in caller on the binding being asserted, or helper must take `ref` after B verifies ref params on aggregates compile. Same flaw in C/D "pass to helper, mutate each field" unless mutation is caller-side. Second, `tml test` forces AST via `use test` (FACT file 07 G-110), so these cases can never test routing — only AST reconstruction. Fine, but proposals must stop claiming they test the routing claim.

**Ordinary AST/MIR plus packed (C, D, E C3a/C3b).** Zero discriminating power for the actual question. MIR emits plain structs, AST emits plain structs for ordinary types; both are correct, so agreement proves nothing about duplicated layout logic — it only proves both generators handle the easy case. Meanwhile the whole leg depends on `tml build --stage=parser:cpp` reaching codegen and dumping IR, which no voice verified, and on an unused generic declaration still selecting AST (FACT G-110 is historical routing; current routing unverified). **HYPOTHESIS:** this leg consumes most of the hour and yields a null result by construction. Mark optional, run last, drop on first tooling friction.

**Added Bool/repr/SIMD (A Case 3/4, E C4/C5).** Bool is justified: G-111 lists it "not checked". SIMD is not. **FACT** task 1.6 (`.rulebook/tasks/phase0v.../tasks.md`): sites emitting struct typedefs from module registry ignore `is_simd` except `runtime_modules`. **FACT** spec 8.2.5: routing rule names packed, repr, flags — not simd. So E's C5 prediction (MIR plain vs AST vector) is already a documented known gap; "discovering" it is rediscovery, and counting it as an experiment finding is a false positive against the hypothesis "duplication causes *unobserved* defects". Repr enum (A Case 3) adds enum payload/match machinery for one tag-width bit — poor information per minute. Bool stays, repr and SIMD go to optional-or-drop.

## False-positive corrections (bind all voices)

- **LLVM type renaming.** `%struct.X.0` in one module is LLVM textual dedup of colliding names, not proof of two disagreeing bodies (EXTERNAL (unverified) — B confirms by diffing the two bodies). E's C2 rename threshold fires only if bodies differ.
- **IR textual difference ≠ layout difference.** Naming, instruction order, attribute sets vary without layout change. Only struct body (`<{...}>` vs `{...}`), field types/order, GEP indices, and alloca type count as layout observables.
- **IR resemblance ≠ generator identity.** Generator attribution requires branch diagnostic, debugger at selection site, or a verified behavioral marker — not "IR looks like AST output".
- **Runtime assertion failure alone ≠ layout defect.** Requires causal chain: GEP index/type, alloca size, or field offset implicated in IR. Otherwise classify "runtime failure, cause unknown".
- **Nondeterminism across 3 repeats** is a finding about the compiler, not about layout, unless layout observables are the varying part.

## Four layout notions — keep separate

1. **Calculator reachability.** G-111 says size calculator has no packed case (FACT, historical read). But if nothing calls it for these types, gap is latent. B must establish a caller exists before any "calculator wrong" claim.
2. **Language-visible size.** `size_of` — existence, syntax, and routing unverified; task 1.7 claims MIR lowers it to unit/K001 (B-authored claim, unverified). If unverifiable in preflight, omit; do not substitute pointer arithmetic.
3. **LLVM allocation size.** Derived from emitted type + module data-layout string. Requires IR capture; if `--stage=parser:cpp` yields no IR, this axis is "not measured".
4. **Runtime field behavior.** Construction, read, caller-side mutation, re-read. Cheapest, most reliable, always available via `tml test`.

A result is interpretable only when the voice states which of the four it measured. E and F conflate 2 and 3; C and D handle this best.

## Spec/task attachments are unverified claims

**RECOMMENDATION:** Treat spec 8.2.5 routing rule, spec 8.2.6 gaps (align_of always 8, imported `@flags` broken, explicit discriminants ignored), and tasks 1.3–1.8 as B-authored code-reading claims, same status as G-110/G-111 — not experiment results. Two consequences: rediscovering a documented gap (SIMD, align_of) is not a new finding; and repair claims ("imported packed repaired in v0.3.92") are premises to test, not facts.

## Unsupported sketch syntax

No voice verified literal syntax (`0x7f:I8`, `1:I32`), import syntax (`use m2;` vs `use .path.mod`), `@test` form, or struct literal form against current tree. **RECOMMENDATION:** preflight step — B copies exact idioms from existing passing tests in `compiler/tests/`, applies to every literal, and classifies any parse/type error as "blocked case", never as mismatch. Sketches in all five proposals are pseudocode until then.

## Recommended matrix

Baseline: one compiler build, `git rev-parse HEAD` + `git status --porcelain` recorded, same machine, three repeats per case, `.sandbox/` only.

1. Control: local ordinary struct `{a:I8, b:I32}`, construct, assert, mutate `a` in caller, re-assert `b`. `tml test`.
2. Local `@packed` same shape, same driver.
3. Imported `@packed` via sibling module, same driver, mutation in caller.
4. Bool field `{x:Bool, y:I32}`, local; imported twin if time.

Optional, in order: `size_of` comparison (only if preflight verifies it); repr enum; AST/MIR pair. Excluded: SIMD (documented gap), Drop, generics except as routing marker.

Metrics per case: pass/fail ×3; emitted struct body and GEP indices if IR obtainable; size_of if verified. Predictions, stated now: cases 1–4 pass 3/3 (repair premise); highest failure risk is case 3 (imported reconstruction) then case 4 (Bool machine type). Falsifier: any 3/3 reproducible failure with layout-causal IR evidence.

## Stop rules (ordered)

1. If control fails, stop: environment or syntax harness broken, fix probe setup only, report blocked.
2. If preflight (syntax idioms, `tml test` works, IR capture attempted) exceeds roughly 15 minutes, report blocked with what is missing; do not start repairs.
3. If generator cannot be verified for a case, report runtime-behavior-only for that case; do not claim routing coverage.
4. If a case fails to parse or typecheck for reasons unrelated to layout, mark blocked, continue remaining cases.
5. If IR capture fails, proceed on runtime observables and label emitted-layout axis "not measured".

## What changes my view

Any 3/3 reproducible packed-emitted-plain, local/imported body mismatch, or Bool field-type divergence with matching runtime corruption → scoped defect report on that emission site. Clean 3/3 pass on cases 1–4 → duplicated layout logic is latent on live paths; defer repair, spend remaining budget on the optional size_of leg.
