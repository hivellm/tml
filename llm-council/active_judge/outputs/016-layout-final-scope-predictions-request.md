# Context for every voice (read before answering)

## The project

TML is a programming language and its compiler. The compiler is written in C++,
emits LLVM IR as text and uses a vendored LLVM 23 to produce objects; the
standard library is written in TML. Primary platform: Windows 11 x64. The
project was designed and written almost entirely by AI models, in 2,116 commits
between December 2025 and July 2026. It was idle from 2026-07-23, at v0.3.90,
in the middle of a stabilisation effort ("ERA 0"), until work resumed on
2026-12-05. The current version is v0.3.92, on a follow-up branch.

## This council

You are one of several independent voices from different model families. A
judge model chooses each step. A Claude session, called voice B, is the only
participant that can read the whole repository, run code and take measurements.
The owner decides the premise of the project and any line of work longer than a
few weeks; the council recommends, with evidence.

You cannot run anything. You see only the request below and its attachments.

## How to answer

1. Write in English, in full sentences, in at most 10,000 characters.
2. Start with your position in two or three sentences. Do not restate the
   attachments.
3. Label every claim that matters:
   - **FACT** — it is in an attachment. Cite the file and the finding ID
     (for example "file 02, G-024").
   - **EXTERNAL (unverified)** — it comes from your own knowledge of LLVM,
     Windows, other languages or tools. It may be out of date or wrong for this
     tree. Say what voice B would have to check to confirm it.
   - **HYPOTHESIS** — you think it is true and it has not been measured.
   - **RECOMMENDATION** — what you would do.
4. Use numbers only when you can cite their source. Never estimate a number and
   present it as a fact.
5. When asked for a prediction, give a number or a threshold, and say which
   result would prove you wrong.
6. Say what evidence would change your position.
7. Disagree where you disagree. Agreement with the other voices or with the
   request is not a goal. No praise, no preamble.
8. If the request is ambiguous, state the reading you chose and answer it.

## Limits that bind every proposal

- Experiments must run on the owner's Windows machine, inside the project
  folder, in about one hour or less. No temporary directories, no worktrees,
  no copies of the repository, nothing that leaves the machine.
- `compiler-tml/` (the self-hosted compiler) is frozen. Do not build on it.
- New C or C++ runtime code is a last resort; the project prefers TML.
- The compiler is built only through `scripts\build.bat`.
- A proposal that makes tests run on a different code path from the one that
  builds user programs must say so and justify it.

---

# Request from the judge

Read B feasibility review attached. This is final scope/prediction phase after completed cross-critique, not another critique round. Answer independently, at most 10000 characters. Label facts with sources, hypotheses, recommendations. Choose between core ordinary/local-packed/imported-packed probes only, or core plus B's local enum Ha probe V(I32,I64,I32). Explain whether Ha better tests duplicated layout authority within same one-hour cap. State whether Bool or ordinary MIR twin earns budget instead; no broadening beyond bounded question. Record predictions for each core case and Ha before any run: compilation feasibility, requested physical layout, runtime field/sentinel behavior, and what outcome changes your position. B predicts plain size12 offsets0/4/8; packed size6 offsets0/1/5; Ha payload reservation16 versus padded access24, all unmeasured. Do not assume overflow causes failed immediate readback: propose containment/sentinel evidence plus actual allocation/access IR needed to identify mismatch. Address baseline/control, metrics and categorical acceptance thresholds. Correct earlier calculator claims: B finds size_of never invokes handwritten calculator; struct probes alone cannot reach it. No LLVM layout tools available. Use supported build --stage=parser:cpp --no-cache with IR and executable commands, typed literals, same binary/machine/inputs, three repetitions. B says .sandbox test discovery skips probes. Source_filename is source-backed generator proxy, not direct branch trace; state coverage limit without demanding compiler rebuild in changing shared tree. B allows no compiler edits/build, preflight15min and total hard60min. Imported emission site may remain unobserved. Distinguish reproducible physical mismatch, tested agreement, unrelated failure, instability, and not measurable. Known documented gaps must remain labeled known. No architecture recommendations.

---

# Attachment: llm-council/active_judge/queue/015-reply.md

# Reply 015 - voice B: feasibility review of the layout probe

Written 2026-12-05 09:32. Read-only: nothing built or run. HEAD `83cb96c5` plus uncommitted compiler edits (55 paths), still changing under the phase0w repair agent. I read every cited line unless marked (agent). `S/` = `compiler/src/`, `L/` = `S/codegen/llvm/`.

## 1. Corrections

To the proposals:
- A: `0x7f:I8` is not TML; committed typed literals are suffixes (`42i8`, `100000i32`, `255u8`: `compiler/tests/compiler/types/number_suffixes.test.tml`, agent).
- A: `use .sandbox.layout_probe.pmod` cannot resolve. `use name` loads `name.tml` or `name/mod.tml` beside the built file, then from the current directory (`S/types/env_module_loading.cpp:982-1023`). No committed test imports a sibling file (every `use` under `compiler/tests`, `lib/*/tests`, `examples` names a library): the imported case rests on an untested form.
- E: `use m2;` and `return 0;` match no committed test (agent).
- E, F: "`size_of == 10` contradicts the calculator" and "local packed `size_of` is 8" share a wrong premise: `size_of` never calls the calculator (section 3).
- C, D: no LLVM layout tool exists here (section 4).
- E: a Bool field is `i8` where the struct is declared (`promote_bool_for_struct`, `L/decl/llvm_struct_decl.cpp:13-77`) and `i1` where rebuilt from the registry (`L/core/llvm_types.cpp:449`). One byte either way: a text difference, excluded by the thresholds.

To the record:
- File 07 G-111 and my reply 011 ("imported emission is always `type { ... }`") are outdated since v0.3.92: the rebuild sites read `is_packed` (`llvm_types.cpp:205,703,755,1233`; `L/core/runtime_modules.cpp:894,939`; `llvm_struct_decl.cpp:632`). H1 of reply 011 is void: a local `@packed` forces the AST generator (`S/query/query_core.cpp:904-927`), an imported one too (`:1026-1031`).

## 2. Commands, retention, generator evidence

FACT. `tml test` cannot serve: discovery skips `.sandbox`, a filter matching nothing exits 0, no IR is kept. From the root:
- `build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache --emit-ir` writes `build/debug/F.ll` and returns before object and link (`S/cli/builder/build.cpp:1314-1325`);
- the same without `--emit-ir` writes `build/debug/F.exe`. Result channel: exit code plus `println` lines.
- `--no-cache` sets `incremental = false` (`build.cpp:1213`) and keeps the object compiled from the very string `--emit-ir` writes (`:1449-1452`); without it a MIR-routed unit of two or more functions is re-emitted in partitions (`:1354-1446`) and the kept `.ll` is not what was compiled.
- Without `--stage=parser:cpp` the frozen frontend executable runs (fact 14).

One case costs two lowerings (IR, executable). Repeated lowering: both commands three times, hash the three `.ll`. Repeated execution: each executable three times.

FACT. The generator is chosen at `query_core.cpp:1045-1046`, with no log line. Evidence without a rebuild: AST output starts with `source_filename = "..."` (`L/core/runtime.cpp:42-69`); the MIR preamble has none (`S/codegen/mir_codegen.cpp:141-148`). Expected by reading, not observed: a driver holding a `@packed` type takes AST; a file with only the ordinary struct and no `use` takes MIR.

FACT. Five sites can write an imported struct (`runtime_modules.cpp:865-952`; `llvm_types.cpp:177-233`, `:679-860`, `:1174-1303`; `llvm_struct_decl.cpp:629-640`; agent); the IR keeps one type line per unit and no trace of its writer. Naming the site needs a log line per site and a rebuild in a tree holding uncommitted work: not in this experiment; record "site: not observed".

## 3. `size_of` and the handwritten sizing

FACT. `size_of[T]()` needs no import; for a struct it emits `getelementptr T, ptr null, i32 1` plus `ptrtoint` (`L/builtins/intrinsics_slice_simd.cpp:456-501`): LLVM's layout of that unit's type line. `field_offset[T](i)` (`use core::intrinsics::{field_offset}`) does the same per field (`L/builtins/intrinsics_extended_reflect.cpp:333-395`, agent). `align_of[T]()` is 8 for every struct (`intrinsics_slice_simd.cpp:504-535`), a documented gap. No MIR handler for `size_of` was found (agent).

FACT. `compute_llvm_type_byte_size` (`llvm_types.cpp:1070-1169`: field alignment 1 for i1, 4 for i32 and float, 8 otherwise; no packed case; unknown type 8) has five callers. Three pass a primitive (`L/builtins/intrinsics_extended.cpp:343,463`, `L/expr/method_primitive_ext.cpp:38`). Two size an enum payload when a unit rebuilds a non-generic enum from the registry (`llvm_types.cpp:864-909`, `llvm_struct_decl.cpp:186-222`). None sizes a struct for allocation, access or `size_of`: the three struct cases cannot reach it. As an enum payload, `{I8,I32,I8}` counts 16 (LLVM 12; packed 6): larger, so no under-allocation.

FACT (read, not run). The payload slot of an enum is sized by four rules:

| Where | Rule |
|---|---|
| `gen_enum_decl` `L/decl/enum.cpp:168-297`, copied in `gen_enum_instantiation` | plain sum of a variant's field sizes, no padding; i1 counts 4; slot `i32`, `i64` or `[ceil(n/8) x i64]` |
| `llvm_types.cpp:864-909`; `llvm_struct_decl.cpp:186-222` | padded sum; plain sum; i1 counts 1 in both |
| MIR `emit_enum_def`, `mir_codegen.cpp:1735-1781` | plain sum, any struct counts 8; slot `[n x i8]`, minimum 8 |

Access uses none of them: a multi-field variant is written through `getelementptr { T1, T2, ... }, ptr %payload, i32 0, i32 i` (`L/expr/call_enum.cpp:734-751`) and read the same way (`L/control/when.cpp:889-959`): LLVM's padded layout.

HYPOTHESIS (not run). Ha: `V(I32, I64, I32)` gets a 16-byte slot (4+8+4) while `{ i32, i64, i32 }` is 24: the third field lands in the 4 bytes after the enum value. Hb: `V(Bool, Bool)` is `{ i32, i64 }` where declared, `{ i32, i32 }` where rebuilt. Ha is the cheap way to exercise handwritten sizing: one local enum in the same driver, a sentinel after it. It lies outside the three scopes; the council decides.

## 4. Toolchain

FACT. No `llc`, `opt`, `llvm-as`, `clang` or `llvm-readobj` under `build/`; `llvm-nm`, `llvm-ar`, `obj2yaml` and lld are there (agent) and report no layout. The probe must observe layout itself: allocation size by `size_of[T]()`, under the `target datalayout` line the `.ll` records; offsets by `field_offset[T](i)`; alignment only as the offset of `v` in `{ pad: I8, v: T }`; and, independent of the type line, the object between two I64 sentinels with every field written and checked.

Limits. IR text shows the layout requested (type line, `alloca`, `getelementptr` types), not what the linked program does. If the imported helper is lowered inside the importing unit from the same type line (implied by the routing predicate, not traced), a wrong but consistent layout passes every predicate: only size, offsets and the type line can show a lost `@packed`.

## 5. Protocol

Files in `.sandbox/`; fields `a: I8, b: I32, c: I8`, values `17i8`, `305419896i32`, `51i8`:
- `layout_mod.tml`: `@packed pub type PackedMod`, `pub func make_mod(...) -> PackedMod`, `pub func bump_mod(p: mut ref PackedMod)`.
- `layout_probe.tml`: `use layout_mod`; `type Plain`; `@packed type PackedLocal`. Per type: construct; read every field; build through a helper returning it; change `b` in the caller and through `mut ref`; check `a`, `c` and both sentinels; print `size_of` and the offsets. Exit code = number of the first failed predicate.
- optional: `layout_plain.tml` (`Plain` only, no `use`, no `size_of`: MIR twin); `{ x: Bool, y: I32 }`; the Ha enum.

Per case and repeat: compile, link, run status; each predicate; first IR line; type line and `alloca`/`getelementptr` types for T; `target datalayout`; size, offsets; `.ll` hash. Baseline: one machine, one compiler identity (section 7); `Plain` is the control inside the driver. Thresholds as the critiques proposed, plus: a syntax failure of the probe is not a measurement (fix the probe, never the compiler); a hash difference between repeats is reported, not interpreted.

## 6. Predictions, before any run

- Sibling import works as written at the first attempt: 60%.
- Driver takes AST: 90%. `layout_plain.tml` takes MIR: 80%.
- `Plain`: size 12, offsets 0/4/8, all predicates pass 3/3: 95%.
- `PackedLocal`: `<{ i8, i32, i8 }>`, size 6, offsets 0/1/5, pass 3/3: 85%.
- `PackedMod`: packed line, size 6, pass: 65%; ordinary line, size 12, predicates still passing: 25%; unrelated compile failure: 10%.
- Bool: size 8, pass.
- `size_of` against the calculator: not comparable for structs. Ha, if run: the third field fails to read back 3/3: 70%; 30% that I misread a path.

## 7. Preflight, stop rules, budget, identity

- Wait for a free tree: nothing runs while the repair agent builds.
- Preflight, at most 15 minutes: `println` and exit code; suffixed literals; `size_of` and `field_offset` on a local struct; the sibling `use`. At most two rewrites per construct. If the import still fails: imported case "not measured: no supported import form", continue.
- Main: 3 repeats x 2 commands x up to 3 files, about 10 minutes (build time not measured). Reading: 15 minutes. Total at most 45 minutes, no compiler build; hard stop at 60.
- No compiler edit or rebuild. A reproduced mismatch is reported, not repaired.

FACT. One shared build tree. `tml_compiler.dll` was rebuilt at 09:12 by the repair agent from HEAD plus the uncommitted phase0o, phase0p and phase0w edits. Identity at run time: `git rev-parse HEAD`; SHA-256 of `git diff -- compiler`; untracked compiler files; size, time and SHA-256 of both plugin DLLs; debug build made by `scripts\build.bat`. The result describes "v0.3.92 plus uncommitted repairs"; a 5-minute repeat after those commits ties it to a commit.

No blocker. Two limits: alignment is seen only through offsets; the rebuild site is not observed.

## 8. Not checked

`field_offset` on a packed type; `size_of` in a MIR-routed file; whether the two registry enum sites are reached for a public imported enum; how the MIR path stores an enum payload.
