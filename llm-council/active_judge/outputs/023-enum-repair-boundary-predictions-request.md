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

Prediction phase, not another cross-critique. Reply independently, at most 10000 characters. Prior proposal and critique complete; B review now supplies new source facts. Label fact with source, hypothesis, recommendation. Choose bounded next action: declaration-only local arithmetic repair; B's shared recursive layout helper called only from A1/A2; or defer patch until targeted producer probes resolve boundary. Explain what evidence would change choice. No architecture expansion. Record predictions before execution for unchanged struct controls and original enum, added non-generic/generic mixed-width cases, tuple and small-width cases, and reference access proposed by B. Separate baseline predictions from post-repair predictions; separate allocation/access/copy agreement, runtime predicates, sentinel integrity and exit status. Do not equate layout fix with crash-cause proof. State minimal added baseline needed to discriminate choices and unsupported cases that must stay explicit. Assess B's max(old extent,padded extent) policy, unknown/named types and alignment above carrier capacity without assuming helper correct. Propose pass/reject/incomplete thresholds and predict matched gate regressions qualitatively; no invented performance numbers. Gate reference must precede replacement of sole compiler build. Each execution request bounded to one hour. Frozen compiler-tml/ cannot be built or used as validation anchor: B's suggested gate inclusion is not authorized; require explicit exclusion and report resulting coverage gap rather than claim full suite. Originals remain byte-identical, typed literals, stderr, tracker-warning-only normalization, same machine/inputs, three builds and three runs per case. No other voices' new answers supplied.

---

# Attachment: llm-council/active_judge/queue/022-reply.md

# Reply 022 (voice B): code review before the enum repair

Reading only: no compiler edit, build or probe run. Evidence with line numbers: file 14, `docs/analysis/general-review-2026-12/14-enum-layout-sites-2026-12-05.md` (G-190 to G-197). Predictions written before any run: parts 5 and 6 of `llm-council/bench/2026-12-05-voice-b-predictions.md`. `00-compiled.md`: 11,552 characters. Paths are under `compiler/src/codegen/llvm/`.

## A. Facts (CODE: v0.3.95 sources; IR: baseline IR of the enum probe)

1. **Producers (CODE).** Five sites write an enum type line. Each registers the name in `struct_types_` and is skipped when it is there: the first to run in a unit wins.
   - A1 `gen_enum_decl`, `decl/enum.cpp:163-332`: non-generic enum declared in the unit. Bytes of a variant = field sizes added, no alignment.
   - A2 `gen_enum_instantiation`, `decl/enum.cpp:350-627`: generic instance. Same rule.
   - A3 `try_emit_enum` in `llvm_type_from_semantic`, `core/llvm_types.cpp:866-943`: non-generic registry enum met while a type is lowered. Fields aligned first (4 for i32/float, 1 for i1, 8 for all else, i8 and i16 included); no tail padding.
   - A4 `find_and_emit`, `decl/llvm_struct_decl.cpp:186-236`: registry enum a generic struct instance depends on. Unaligned sum.
   - A5 `ensure_type_defined`, `core/llvm_types.cpp:1270-1299`, called for the fields of a struct or union being declared: writes `{ tag }`, never reads the variants.
   A1 to A4 take the maximum over variants, then: no payload for 0, `i32` up to 4, `i64` up to 8, else `[ceil(n/8) x i64]`. Payload base: byte 4 with `i32`, else byte 8. Special branches: enum without data, `Maybe[ptr]` (A2), self-reference and unknown type = 8.
   Producer of the original probe's line: A1 (INFERRED: local, non-generic, 16 bytes; A3 would write `[3 x i64]`).
2. **Field-data end against padded extent.** `(I32, I64, I32)`: A1 gives 16; A3 gives 20, the end of the last field; LLVM's `{ i32, i64, i32 }` occupies 24. 20 and 24 reserve the same `[3 x i64]`: the carrier rounds up to 8, which covers tail padding whenever no field needs more than 8-byte alignment. The rules differ in the padding between fields, absent from A1, A2 and A4. So A3 differs from today's A1 (H3) and equals a repaired A1 here.
3. **Layout support (CODE).** Three size functions over type text (`calc_type_size` twice in `decl/enum.cpp`; `compute_llvm_type_byte_size`, `core/llvm_types.cpp:1070-1169`) disagree (i1: 4 or 1), return no alignment, and count a literal struct, so a tuple field, without padding. The folder uses no LLVM API: Module, DataLayout and type objects do not exist where the line is written; LLVM sits in the backend plugin. The datalayout line is text from `target->to_data_layout()` (`core/runtime.cpp:52`): i8 1, i16 2, i32 4, i64 and pointers 8, i128 16. Payload alignments served: 4 and 8; a field needing 16 is not served, repair or not.
4. **Access (CODE).** Construction, `expr/call_enum.cpp` (four copies; multi-argument 254-292): literal struct from the LLVM types of the argument values, no conversion. Matching, `control/when.cpp:886-970`: from the declared field types. Drop code, `core/drop.cpp:933-978` and 1023 on: a third mapping. In the probe all give `{ i32, i64, i32 }`. Nothing read shows access offsets to be wrong: they are LLVM's layout of the declared types.
5. **Retained path (IR).** `%struct.Three` and `%struct.HaBox` have 64 uses (`alloca`, `load`, `store`, GEP, signatures, calls, `ret`), all by name, no byte count. `size_of` and `field_offset` are GEP on null plus `ptrtoint`. No `memcpy` carries the enum (those in the probe copy strings). Cached extents: the `struct_fields_` mirror of an enum comes from the same `max_size` and follows it; the result slot of every `when` is `alloca [4 x i64]` whatever the type (`when.cpp:429`; four in the probe, each holding an i32). AST markers verified: only AST-generator sources write the four section comments (G-194).
6. **Diff classes after a reservation-only repair.** (a) the `%struct.Three` line becomes `{ i32, [3 x i64] }`; (b) two version lines if the version changes; (c) nothing else: dependent constants are symbolic. By derivation: `Three` 32 (4, 4 of padding, 24), `HaBox` 48 (8 + 32 + 8), trailing sentinel at 40. The voices' numbers hold as a derivation; nobody has measured them.
7. **Identity.** HEAD `9f5b4a46`; `compiler/` and `lib/` clean and equal to `55f1bd2c`; `tml 0.3.95`; SHA-256 of `tml.exe` 729841fb, `tml_compiler.dll` fe9b55fd, `tml_codegen_x86.dll` f1480623, as at the baseline; baseline artifacts in `.sandbox/`; no compiler or test process at 16:46.

## B. Hypotheses, none run

H6: an argument of another integer width than its field is written by one layout and read by another (void if the checker refuses it). H7: too little is reserved also for a tuple field with inner padding and for `(I8, I16, I8)` under `i32`. H8: a `when` value above 32 bytes overflows its slot, today, any type. H9: the drop code reaches fields at other offsets. H10: an imported payload enum gets A5's `{ tag }` or the size of A3 or A4. H11: an enum written by A4 counts as 8 bytes inside another enum. H3 to H5 of file 11 stand.

## C. Recommendations

1. **Boundary: bounded shared helper, declaration side only.** One new member function of `LLVMIRGen` in `core/llvm_types.cpp`: size and alignment of an LLVM type text, literal structs and arrays laid out recursively, alignments those of the datalayout line. Called from `gen_enum_decl` and `gen_enum_instantiation` only: bytes of a variant = max(today's value, padded extent of its declared fields). No enum shrinks; every changed type line is an enum whose fields could be accessed outside it. Untouched: the three size functions and their other callers, access code, the `when` slot, drop code, MIR. No new dependency. About 100 lines, under an hour, then `scripts\build.bat`.
2. **Item 1.4.** "One rule for reserved payload and field offsets, non-generic and generic" is voice B's wording, not a repository constraint. The constraints that apply: root cause, surgical diff, tests for the change, gates before commit, version bump. Reading for this cycle: offsets stay LLVM's and the reservation follows them in A1 and A2. A3, A4, A5 and MIR stay open in `tasks.md` until a run shows them writing a payload enum's line.
3. **Regression drivers.** Originals byte-identical. New files in `.sandbox/`, with the original's stages and sentinels plus a read through `ref` (H4); controls first.
   - `layout_hb`: control `(I32, I64)`; `(I8, I64, I8)`; `(I8, I64, I16, I32)`; competing `X(I64, I64)` and `Y(I8, I64, I8)` (catches padding only the largest unpadded variant).
   - `layout_hg`: generic control `V(I32, T)` and `V(I32, T, I32)`, both with `I64`.
   - `layout_he` (written, not built): a tuple field and `(I8, I16, I8)`.
   Layouts and predictions 12 to 26: part 6. Baseline: controls pass, affected shapes lose their last fields. Repaired: they become `[3 x i64]` (32 bytes, box 48, sentinel at 40) and `(I8, I16, I8)` becomes `{ i32, i64 }`; exit 0 for the original probe is a prediction (85%), not assumed.
4. **Gate in bounded batches: feasible.** Runner (G-197): a group is the folder after `tests`; its files are sorted and cut by 25 per program; a filtered run groups through the same function; `--filter` is a repeatable path substring. Whole groups therefore build the programs of the full run. Each batch: `build/debug/bin/tml.exe test <filters> --no-cache --no-fail-fast --no-color > .sandbox/gate_<batch>_<compiler>.log 2>&1`.
   - A: `--filter=compiler/tests/ --filter=lib/test/tests/` and the six `other` folders (`compiler-tml/tests/`, `lib/backtrace/tests/`, `lib/chart/tests/`, `lib/coverage/tests/`, `lib/postgresql/tests/`, `tools/ir_diff/tests/`). B: `--filter=lib/core/tests/`. C, D: `--filter=lib/std/tests/<module>/` for `aio` to `http` and `ia` to `zlib`.
   - Estimates from the second run (summed compile time, about 5.5 programs at a time): A 13, B 28, C 20, D 26 minutes. A batch passing 55 minutes is reported and split, not dropped.
   - Reconciliation: `tml test --list-suites` (runs nothing) unfiltered and per batch; a script requires the four lists disjoint and their union equal to the full list, names and counts; after a run, the program names in its log must equal its list.
   - Item 1.8: its six groups are inside A to D; "repeated" is one more pass of them, about 20 minutes. The four files alone: `--no-suite` and one `--filter=<file path>` each, three times.
   - The partition keeps membership, flags and per-file result semantics. It changes which programs compile and run together and adds one library-state capture per batch (50 s, same content). Verdict from the per-file table, not from exit codes.
   - Two constraints, not waivers. (i) v0.3.95 has no full run, and there is one build tree: the pre-repair reference must run before the patch is built. (ii) A new test file changes the programs of its group: regression tests enter the tree after the gate batches; their group is then run again.
   - Threshold: a file passing in the reference and not after is run three more times with its group; one failure in three keeps the gate open until explained.
5. **Requests proposed, each under one hour.**
   - R1, added baseline, no compiler change: write and hash `layout_hb`, `layout_hg`; run them with `layout_hc`, `layout_hd`, `layout_he`, optionally `layout_hf` (H8) and `layout_hi` (H3, H10); three builds, three runs, IR kept. About 15 minutes. Without those two, their portions stay open.
   - R2, reference gate on v0.3.95: A to D, the repeat of item 1.8, the four files. Six runs, about 1 h 55.
   - R3, the patch of recommendation 1 and the build.
   - R4, matched validation: both original probes and the three drivers, baseline protocol; IR diff read against A.6.
   - R5, gate on the repaired compiler: the six runs of R2, compared file by file.
   - R6, regression tests into the tree, their group run again, commit gates.


---

# Attachment: docs/analysis/general-review-2026-12/14-enum-layout-sites-2026-12-05.md

# 14 — Enum layout: every site that decides it, read before the repair

**Question this file answers:** file 11 measured one disagreement between the
bytes an enum reserves and the bytes its fields use (G-151). Before that is
repaired: which places in the compiler decide how many bytes an enum has,
which decide where a field is, what else in a generated program depends on
that size, and how can the whole test suite serve as a gate when one run of it
is longer than the council allows for one experiment?

**Short answer.** The measured defect is one case of a wider pattern. Five
places in the AST generator can write the type of an enum, by four different
rules, and the first one to run in a unit decides. Three of them add the sizes
of a variant's fields with no alignment, which is the measured defect. Four of
them count a tuple held in a variant without its padding. The fifth writes a
tag and no payload at all. The places that store and load fields ask none of
them: construction lays the fields out by the types of the argument values,
matching by the declared types, the drop code by a table of its own. In the
program of file 11 nothing but the type line carries the enum's size, so a
repair of the reservation changes one line of that program's IR. The full
suite can be run in parts that build the same test programs as one run does.

**How this was done.** A reading requested by the council judge before any
change (`llm-council/active_judge/queue/022-claude.md`; the reply is
`022-reply.md` in the same folder). Done on 2026-12-05 from 16:32 to 17:20 on
the sources of v0.3.95 (`55f1bd2c`, nothing uncommitted under `compiler/`).
**Nothing was compiled or run for this file.** Labels: **CODE** (read in
source by the author of this file), **IR** (read in the IR that v0.3.95
emitted for the enum probe of file 12 during the baseline of Cycle 3: SHA-256
`e49c998c...e2e3`, record `llm-council/bench/2026-12-05-cycle3-baseline.md`),
**MEASURED** (counted on this date: in the log of the second full run of
the suite, 12:55 to 14:13, or in the folder tree), **REPORTED** (found by a search agent; the author
did not read those lines), **INFERRED**, **HYPOTHESIS** (nobody ran it).

Paths below are under `compiler/src/codegen/` unless they start with
`compiler/`.

---

## G-190 — Five sites write an enum's type line, by four rules, and the first to run in a unit decides

**Evidence.** CODE. Each site registers the enum's name in `struct_types_`,
and each is skipped when the name is already there, so a unit holds one type
line per enum.

| | Site | Reached for | Bytes of one variant |
|---|---|---|---|
| A1 | `gen_enum_decl`, `llvm/decl/enum.cpp:163-332` | a non-generic enum declared in a file the unit compiles | field sizes added, no alignment (lines 260-261 and 267) |
| A2 | `gen_enum_instantiation`, `llvm/decl/enum.cpp:350-627` | an instance of a generic enum | the same (lines 568 and 575) |
| A3 | `try_emit_enum` inside `llvm_type_from_semantic`, `llvm/core/llvm_types.cpp:866-943` | a named type not yet defined that is a non-generic enum of a module in the registry, met while a type is lowered | each field aligned, then added: to 4 for `i32` and `float`, to 1 for `i1`, to 8 for everything else (881-885) |
| A4 | `find_and_emit` in the instantiation of a generic struct, `llvm/decl/llvm_struct_decl.cpp:186-236` | a field of the struct whose type is a registry enum not yet defined | field sizes added, no alignment (line 200) |
| A5 | `ensure_type_defined`, `llvm/core/llvm_types.cpp:1270-1299` | a field of a struct or union being declared (`gen_struct_decl`, `llvm_struct_decl.cpp:61`; `gen_union_decl`, `:785`) whose type is a non-generic enum of a registry module, not yet defined | not computed: the line is `{ tag }` (1277-1285) |

- CODE: A1 to A4 take the largest variant and choose the payload's carrier
  the same way: none for 0 bytes, `i32` up to 4, `i64` up to 8, otherwise
  `[N x i64]` with the bytes rounded up to 8 (A1 279-297, A2 584-601, A3
  897-907, A4 212-222). The payload therefore starts at byte 4 of the value
  with an `i32` carrier and at byte 8 with the other two.
- What each rule gives:

  | Variant | LLVM layout of the fields | A1, A2, A4 | A3 |
  |---|---|---|---|
  | `(I32, I64, I32)` | offsets 0, 8, 16; 24 bytes | 16, `[2 x i64]` | 20, `[3 x i64]` |
  | `(I8, I64, I8)` | offsets 0, 8, 16; 24 bytes | 10, `[2 x i64]` | 17, `[3 x i64]` |
  | `(I8, I64, I16, I32)` | offsets 0, 8, 16, 20; 24 bytes | 15, `[2 x i64]` | 24, `[3 x i64]` |
  | `(I8, I16, I8)` | offsets 0, 2, 4; 6 bytes | 4, `i32` | 17, `[3 x i64]` |
  | `(I32, I64)` | offsets 0, 8; 16 bytes | 12, `[2 x i64]` | 16, `[2 x i64]` |
  | one field, the tuple `(I32, I64, I32)` | 24 bytes | 16, `[2 x i64]` | 16, `[2 x i64]` |

- INFERRED from the value in the IR: in the program of file 11 the line
  `%struct.Three = type { i32, [2 x i64] }` (IR line 146) is A1's. The enum
  is declared in the unit and is not generic, and 16 bytes is A1's result;
  A3 would have written `[3 x i64]`.
- **End of the field data against the padded extent.** A3 stops at the end of
  the last field and adds no tail padding: 20 for `(I32, I64, I32)`, where
  LLVM's `{ i32, i64, i32 }` occupies 24. The two numbers reserve the same
  bytes, because the carrier rounds up to 8 anyway. That holds for every
  variant whose fields need an alignment of 8 or less. What separates the
  rules is the padding between fields, which A1, A2 and A4 leave out.
- CODE: A3 aligns `i8` and `i16` fields to 8. It reserves more than the
  layout needs for narrow fields, and for `(I8, I16, I8)` it gives a 32-byte
  type where the declaring unit gives 8 bytes.
- CODE: A5 never reads the variants. The comment calls the case a "simple
  enum".

**Impact.** The defect of G-151 is A1's rule, and A2 and A4 hold copies of
that rule. Which site writes the line of an enum that comes from another
module depends on what the unit meets first; no run has shown it (H3, H10).

**Confidence.** High for the reading of each site. Not run.

---

## G-191 — No function in the generator can give the layout of a type; three approximate sizes

**Evidence.**
- CODE: sizes come from three hand-written functions over the text of an LLVM
  type: the lambda `calc_type_size` of A1 (`llvm/decl/enum.cpp:168-252`), a
  second lambda of the same name in A2 (442-559), and
  `LLVMIRGen::compute_llvm_type_byte_size` (`llvm/core/llvm_types.cpp:1070-1169`),
  which A3 and A4 call. None returns an alignment.
- CODE: they disagree. `i1` is 4 bytes in the two lambdas and 1 in the third.
  A literal struct `{ a, b }` is the sum of its elements in all three, with
  no padding; the lambdas split it on `", "` with no regard for nesting, the
  third tracks nesting. A1's lambda does not know `%dyn.`; only A2's knows
  nested generic enums. A named struct is padded in all three, with every
  field aligned to 8 unless it is `i1` or `i32` (the third function adds
  `float`), so `i8` and `i16` fields count as if they were aligned to 8.
- CODE: in `compute_llvm_type_byte_size` the branch for an enum known only by
  its emitted type line is empty (1157-1163) and falls through to 8 bytes. A4
  registers no field list for an enum with a payload, so an enum it wrote is
  8 bytes for this function, whatever it reserves (H11).
- CODE: that function has three more callers, which choose between `i32` and
  `i64` slots by its result (`llvm/builtins/intrinsics_extended.cpp:343` and
  `:463`, `llvm/expr/method_primitive_ext.cpp:38`).
- CODE: `compiler/src/codegen/llvm/` has no use of the LLVM C++ API: no
  `llvm::`, no LLVM header, no `DataLayout`. The generator writes text; LLVM
  reads it later, inside the backend plugin. The `target datalayout` line is
  itself text from `target->to_data_layout()` (`llvm/core/runtime.cpp:52`).
- IR: that line gives `i8` 1, `i16` 2, `i32` 4, `i64` and pointers 8, and
  `i128` an alignment of 16. With carriers of `i32` and `i64` the payload is
  aligned to 4 or 8, so a field that needs 16 is not given its alignment.
  This is older than the defect and a repair of the reservation does not
  change it.

**Impact.** A repair cannot ask LLVM for the layout where the type line is
written. It has to compute size and alignment from the type text, by the
alignments the unit announces in its own first line.

**Confidence.** High. The search for LLVM API uses was a search of the whole
folder.

---

## G-192 — Field access takes the payload's shape from three other sources

**Evidence.** CODE.
- Construction, `llvm/expr/call_enum.cpp`, the same code four times. A
  variant with two or more arguments builds the literal struct from the LLVM
  type of each argument's value, `arg_types.push_back(last_expr_type_)`, and
  stores every field through it, with no conversion to the declared field
  type (254-292; the same line at 382, 720 and 845). A variant with one
  argument stores the value as it is, widened with `sext` when the declared
  field is a wider integer, never narrowed (222-247; the same comment at 347,
  685 and 810).
- Matching, `llvm/control/when.cpp:886-970`: the literal struct is built from
  the declared field types of the variant (`env_.lookup_enum`, then
  `llvm_type_from_semantic(field_types[i], true)`, line 935); a field whose
  type is not found is `i64` (939).
- Drop code, `ensure_enum_drop_function`, `llvm/core/drop.cpp:1023` onwards:
  field types come from `llvm_type_for_drop` (933-978), where every type the
  table does not name becomes `ptr`, and the fields are reached through a
  literal tuple built from that table (1175-1195).

So the bytes reserved follow the declared sizes added up; the bytes written
follow the layout of the argument values; the bytes read by `when` follow the
layout of the declared types; the bytes read at drop follow a third mapping.
In the program of file 11 the second and third agree with each other, because
every argument is a literal with the declared type.

**Impact.** The measured defect is between the first and the other three. A
disagreement among the other three would be a different defect (H6, H9); no
run shows one.

**Confidence.** High for the reading. Whether the type checker lets an
argument of another width reach these lines was not checked.

---

## G-193 — The result of a `when` is kept in 32 bytes whatever its type

**Evidence.**
- CODE: `llvm/control/when.cpp:429` emits `alloca [4 x i64]` for the result
  of every `when`; the value of an arm is stored into it with its real type
  (1390) and loaded back with the result type (1499). The comment says the
  slot is "treated as an opaque ptr".
- CODE: it is the only `alloca` of a fixed number of bytes in
  `compiler/src/codegen/llvm/` (a search of the folder).
- IR: the enum probe holds four such slots (lines 341, 473, 475 and 480);
  each receives and gives back an `i32`.

**Impact.** HYPOTHESIS H8: a `when` whose arms give a value larger than 32
bytes writes past this slot, today, for any type. After a repair
`(I32, I64, I32)` is exactly 32 bytes; an enum with a 32-byte payload would
be 40.

**Confidence.** High for the reading, none for the effect: not run.

---

## G-194 — In the measured program only the type line carries the enum's size

**Evidence.** IR, the enum probe as built by v0.3.95.
- `%struct.Three` and `%struct.HaBox` appear in 2 type lines, 13 `alloca`, 28
  `getelementptr`, 9 `load`, 9 `store`, 2 function signatures, 2 calls and 1
  `ret`. Every one names the type; none states a number of bytes.
- `size_of[Three]()` and `field_offset[HaBox](2)` are computed from the type
  by a `getelementptr` on a null pointer and a `ptrtoint` (lines 487-498).
- The unit has 100 calls to `llvm.memcpy`. Those inside the probe's own
  functions copy text: the length is the run-time length of a string or the
  length of a string constant. The one copy of exactly 24 bytes (line 705) is
  the constant `"first failed predicate: "`.
- The fields themselves are reached by 24 more `getelementptr` lines, on
  the literal `{ i32, i64, i32 }` (G-151).
- The unit was written by the AST generator. It holds the section comments
  `; Generic types from imported modules`, `; Runtime type declarations`,
  `; Pure TML functions from imported modules` and
  `; Lazy library definitions (only functions actually used)`. CODE: their
  only sources are `llvm/core/generate.cpp:1333`, `llvm/core/runtime.cpp:904`,
  `llvm/core/runtime_modules.cpp:722` with `llvm/core/runtime_modules_tml.cpp:542`,
  and `llvm/core/runtime_modules_library.cpp:517`; `mir_codegen.cpp` writes
  none of them.

**Impact.** If the reservation alone is repaired, the IR of this program
changes in one line, `%struct.Three = type { i32, [3 x i64] }`, plus the two
version lines if the version changes. Sizes and offsets follow at run time:
`Three` 32 bytes, `HaBox` 48, the trailing sentinel at offset 40. Any other
changed line would need an explanation.

**Confidence.** High for this program. A program that copies an enum with an
intrinsic is different: REPORTED, `copy`, `copy_nonoverlapping` and
`write_bytes` with an enum type use an element size of 1
(`llvm/builtins/intrinsics.cpp:1379-1500`).

---

## G-195 — The MIR generator sizes and fills an enum by rules of its own

**Evidence.**
- CODE: `MirCodegen::emit_enum_def`, `mir_codegen.cpp:1736-1782`: the type is
  `{ i32, [N x i8] }`, N the unpadded sum of the field sizes, at least 8.
- REPORTED: `EnumInitInst` writes the fields at byte offsets added up by hand
  with no alignment (`mir/instructions.cpp:337-422`), while reads use
  `extractvalue` or a `getelementptr` on a struct. Generic enums are sized
  from the type arguments (`mir/mir_types.cpp:298-316`); an imported enum is
  `{ i32 }`.
- File 07, G-110: at least 1,997 of 2,007 test files take the AST generator.

**Impact.** Outside a repair of the AST generator. Recorded so that nobody
reads "enums are repaired" as covering both generators.

**Confidence.** High for the first line, low for the reported ones.

---

## G-196 — Reported by the search, not read again

REPORTED, each to be read before anything rests on it.
- A tuple pattern inside a payload takes `"{ i64, i64 }"` when the type is
  not found (`llvm/control/when.cpp:779-885`).
- `if let` and `let ... else` read the payload as an `i64` and truncate
  (`llvm/control/if.cpp:476-503`, `llvm/llvm_ir_gen_stmt.cpp:654-712`).
- The derived comparison of two enum values compares the tags only
  (`partial_eq.cpp:338-364`, marked as unfinished in the source).
- `align_of` of an enum is a constant 8. A union ignores a field whose type
  is an enum. `get_type_size` gives -1 for a named struct type.
- The checker's own record of an enum declared in the file drops the field
  names of struct-like variants (`compiler/src/types/checker/decl_struct.cpp:588-597`),
  the record loaded from a module keeps them. INFERRED by the search:
  struct-like variants are not supported by the code generator.

---

## G-197 — The suite can be run in parts that build the same test programs

**Evidence.**
- CODE: a test file's group is the folder after `tests`: `core/<module>`,
  `std/<module>`, `test/<module>`, `compiler/<folder>`, and `other` for the
  rest (`compiler/src/testing/testing_discovery.cpp:31-66`). The whole of
  `compiler/tests/compiler/`, 231 files, is one group.
- CODE: inside a group the files are sorted by path and cut into programs of
  25 (191-247; the 25 is set at `compiler/src/cli/commands/cmd_test.cpp:186`
  for every run that is not a coverage run). A filtered run filters the file
  list first and groups afterwards, through the same function
  (`compiler/src/testing/testing_coordinator.cpp:758-780`).
- CODE: `--filter=<text>` keeps the files whose path contains the text and
  can be repeated; `--suite=a/b` becomes such a text, `lib/a/tests/b` or
  `compiler/tests/b` (72-118); the two options are read nowhere else.
  `--list-suites` prints the programs and their file counts after filtering
  and runs nothing (789-795).
- INFERRED: a run that selects whole groups builds, for those groups, the
  programs the full run builds, with the same member files.
- CODE: the reverse also holds. A file added to a group moves the cut for
  every file sorted after it. New test files under
  `compiler/tests/compiler/regression/` would change the members of the last
  programs of that 231-file group.
- MEASURED on the folder tree by a script that repeats the discovery
  rule (95-185): 2105 test files in 132 groups, 179 programs, the numbers of
  the second full run. `compiler` has 288 files in 19 programs, `core` 804
  in 75, `std` 882 in 72, `test` 30 in 8. The group `other` has 101 files in
  5 programs: 69 under `compiler-tml/tests/`, the rest under
  `lib/backtrace/tests/`, `lib/chart/tests/`, `lib/coverage/tests/`,
  `lib/postgresql/tests/` and `tools/ir_diff/tests/`. No file of `other`
  has one of the four product folders in its path.
- MEASURED, second full run: 2105 files in 179 programs, 78.5 minutes. The
  time is compilation, about five and a half programs at a time: the summed
  compile times are 43 minutes for `compiler`, 144 for `core`, 239 for `std`
  (45 of them `std/http`), 5 for `test`. The longest single program took 890
  seconds. Three programs failed to link and were rebuilt file by file at the
  end of the run.
- MEASURED: the library state is captured once per process, 48 to 50 seconds,
  with the same counts in the full run and in a one-suite run.

**Impact.** Four runs by whole groups cover every file with the programs of
the full run: the compiler's tests with `test` and `other` (an estimated 13
minutes), `core` (28), the `std` modules from `aio` to `http` (20) and from
`ia` to `zlib` (26). The estimates divide the summed compile times by the
five and a half programs compiled at a time and add the library-state
capture. What differs from one run: which programs are compiled and run at
the same moment, and one capture per run. File 09 (G-136) shows that some
run-time results move with the first of the two. The gate of task `phase0y`
names six of these groups: `compiler/compiler`, `core/option`,
`core/result`, `std/db`, `std/http` and `std/protobuf`.

**Confidence.** High for membership. The durations are estimates from one
run.

---

## Hypotheses, none run

H3, H4 and H5 of file 11 stand. Added by this reading:

- **H6.** A variant built with an argument whose value has another integer
  width than the declared field is laid out by the argument's type and read
  by the declared one (G-192). Void if the type checker refuses such a call.
- **H7.** The reservation is also too small for a variant whose only field is
  a tuple with inner padding, such as `((I32, I64, I32))`, and for narrow
  fields under the `i32` carrier, such as `(I8, I16, I8)`: its third field is
  at byte 8 of an 8-byte value (G-190).
- **H8.** A `when` whose value is larger than 32 bytes overflows its result
  slot (G-193).
- **H9.** The drop code reaches a field of an enum at another offset than
  construction did, for a field type its table maps to `ptr` (G-192).
- **H10.** A non-generic enum with a payload, imported from a module and first
  met as the type of a struct field, gets a type line with no payload (A5),
  or a line sized by another rule than its own module's (A3, A4).
- **H11.** An enum written by A4 counts as 8 bytes when it is a field of
  another enum's variant (G-191).

## What the repair has to change (the author's reading)

A recommendation to the council, not a decision.

- **The invariant.** For every variant, the payload reserved is at least the
  extent of the literal struct of the variant's declared field types, laid
  out by the alignments of the unit's datalayout line. Access already uses
  that struct; the reservation is what departs from it.
- **The smallest change that gives it where the defect was measured.** One
  new function that returns size and alignment of an LLVM type text, with
  literal structs and arrays laid out recursively, and its use in A1 and A2,
  which are two functions of one file. The reservation becomes the larger of
  today's value and the padded extent, so no enum gets smaller and every
  changed type line is an enum whose fields could be accessed outside it.
- **Not changed without evidence.** The access code (G-192), the `when` slot
  (G-193), the drop code, the three existing size functions and their other
  callers (G-191), the MIR generator (G-195). A3, A4 and A5 enter only if a
  run shows that they write the line of an enum with a payload (H10).
- **Order of the test files.** The gate runs compare like with like only if
  the two compilers see the same test files (G-197). New regression tests are
  added after the gate runs, and their group is then run once more.

## Not checked

- Everything under "Hypotheses".
- Which site writes the type line of an imported enum, and in which order the
  declarations of a unit are emitted.
- Whether the four files of `lib/core/tests` that still crash (file 13)
  contain an enum whose reservation is too small.
- How many enums of the libraries have an affected shape.
- Linux and macOS.


---

# Attachment: llm-council/bench/2026-12-05-voice-b-predictions.md

# Voice B: predictions recorded before the results (2026-12-05, 02:19)

Recorded while three measurements requested from the timing run are still
outstanding (rule 2 of `llm-council/active_judge/rules.md`). Baseline for all three:
`compiler/tests/compiler/int_literal_inference.test.tml`, debug compiler
v0.3.90, cold wall 10.7 s, IR generation 8.1-8.5 s
(`docs/analysis/general-review-2026-12/01-where-test-time-goes.md`, G-003).

## A. What the IR-generation time for the tiny file is made of

- Prediction: the test's own functions are under 5% of the IR lines produced;
  library code is over 90%. Total IR is between 15,000 and 30,000 lines.
- Prediction: emitting text is not what costs. At 8 s for about 20,000 lines
  the generator would be producing under 3,000 lines per second, so the time
  must be in work done per library function or per module (lookups, repeated
  parsing, re-checking), not in string output.
- Wrong if: the test's own code is more than 20% of the lines, or the IR is
  over 100,000 lines (then the volume alone explains the time).

## B. The edit loop (change one assertion in a small test, run again)

- Prediction: the second run costs at least 80% of a cold run of that file
  (about 8 s or more for a tiny file), because the changed file is regenerated
  in full, library bodies included.
- Wrong if: the second run takes under 4 s. That would mean library IR is
  already reused across edits, and the per-file cost matters only after a
  compiler rebuild.

## C. Library fast-path forced on, one tiny file

- Prediction, fast-path on: total wall between 35 s and 50 s (bootstrap of
  about 34 s, as the July document says), per-file IR generation under 2 s,
  IR between 3,000 and 8,000 lines.
- Prediction, fast-path off: same as the baseline (about 10.7 s).
- What it would mean: if per-file generation drops under 2 s once the bootstrap
  is paid, the lever is to pay the bootstrap once and keep it (in a long-lived
  process, or on disk), not a new execution engine.
- Wrong if: with the fast-path on, per-file IR generation stays above 4 s.
  Then the fast-path does not remove the cost and the cause is elsewhere.

## Position before the council round (hypothesis, not a decision)

1. No new execution engine. The measured cost is in front of the linker, and a
   VM would be a second implementation of the language.
2. In order of cost: stop re-hashing the unchanged compiler DLL on every call;
   use an optimised compiler build for the test loop; make library code be
   generated once and reused.
3. I expect (3) to be the large gain and the hard one.

---

## Correction and provenance (added 2026-12-05 02:43)

- The header first said 02:25. The file was written at 02:19:15 (file
  modification time, read at 02:31 before this edit). Header corrected; the
  predictions above are unchanged.
- Timing against the runs. When this file was written the timing run had
  already executed A (02:08), B (02:09-02:10) and a first C pair inside
  `.sandbox/` (02:10-02:11), but had not reported them: it had stopped on a
  usage limit, and its results reached voice B at about 02:35. The predictions
  were therefore written blind, not ahead in time. The C pair repeated from the
  repository root (02:23-02:24) ran after this file was written.

## Outcome of A, B and C

Sources: `.sandbox/perf_ir_tinyB.txt`, `.sandbox/perf_runs.log`,
`.sandbox/perf_fp_root_report.log`, and the timing run's final report.

| Prediction | Result | Verdict |
|---|---|---|
| A: test's own code under 5% of IR lines | 146 of 11,155 lines (1.3%) | held |
| A: library over 90% | 98.4% of function-body bytes | held |
| A: total IR 15,000-30,000 lines | 11,155 lines | wrong (too high) |
| A: the time is not string output | 64% of library time is 54 searches that each re-read 63 library modules (about 86 ms each) | held, and the cause is more specific than predicted |
| B: rerun after one edited assertion costs 8 s or more | 13.5 s (parse+check+IR 10.7 s), against 2.7-2.9 s unchanged | held |
| C: fast-path on, total 35-50 s | 43.3 s (bootstrap 39.5 s) | held |
| C: per-file IR generation under 2 s | 0.64 s | held, but see below |
| C: IR 3,000-8,000 lines | not recorded in that mode | not checked |
| C: fast-path off equals the baseline | 12.1 s | held |

C does not support the inference written under it. The fast-path state captured
no library function bodies in these runs ("Deferred bodies captured: 0 methods,
0 funcs; skipped (not AST-cached): 3283 methods, 1881 funcs across 187
modules"), and the same state makes `--suite=core/str` fail 31 of 33 tests. The
tiny file passes only because it needs no library body. The 0.64 s is the cost
of a file compiled against a broken state, not of a working fast-path.

## Part 2: predictions recorded at 02:43, before experiment E1

Made after seeing A, B, C and the two code reports, and before any run with the
workspace manifest repaired. No such run exists yet.

Claim under test: since commit 1683ae1b (2026-07-20) the root `tml.toml` fails
to parse (two or more consecutive comment lines after the last `[package]`
key), so the workspace registry is empty, so the compiler refuses to keep any
library module in its in-process AST cache.

E1 = move the five comment lines out from between `[package]` and
`[workspace]`, rebuild nothing, rerun the same workloads cold.

1. Fast-path bootstrap log: "Deferred bodies captured" goes from 0 to more than
   3,000 methods and more than 1,500 functions; skipped modules go to 0.
   Wrong if it still says 0 captured: then the mechanism is not the manifest.
2. `--suite=core/str` with the fast-path at its default (on, 33 files):
   compile errors fall from 24 to at most 2, and no "use of undefined value"
   error remains. Wrong if 10 or more such errors remain.
3. Tiny file, cold, fast-path off: wall falls from 10.7-12.1 s to 5.8-7.6 s.
   Wrong if it stays at 9.5 s or more: then the repeated parsing is not what
   the 4.7 s of searches cost.
4. `lib/std/tests/json/json.test.tml`, cold, fast-path off: 15.6 s becomes
   8.0-10.5 s.
5. `--suite=std/json` (23 files), cold, fast-path off: 107.0 s becomes 50-75 s.
6. `--suite=core/str`, fast-path on, total wall: 55-80 s (today 52-53 s with
   most files failing early; bootstrap stays near 40 s, and the files now do
   real work). Per-file work after the bootstrap: under 1.5 s on the median.
7. `--suite=core/str`, fast-path forced off, cold: not measured in today's
   state (I would expect 110-170 s there); with the manifest repaired I expect
   70-110 s. So the working fast-path should be 20-45% faster than off at 33
   files, bootstrap included. Wrong if it is under 10% faster, or slower.

Not part of E1, recorded now for later:

8. Current-source optimised compiler against the debug one, both with the
   manifest repaired, tiny file cold: 1.5x to 2.2x faster. Wrong under 1.3x.
9. Fixed cost per invocation (about 1.75 s between start and "cache loaded"):
   hashing the compiler DLL is 0.9-1.4 s of it; reading `tests.json` 0.2-0.6 s.
   Wrong if the hash is under 0.5 s.

Position after A, B, C (hypothesis, not a decision): still no new execution
engine. The order changes. First repair workspace discovery and make a manifest
that fails to parse an error instead of a silent fallback. Then measure again,
because every number in file 01 was taken in the degraded state.

## Outcome of part 2 (added 2026-12-05 03:19, after E1; the predictions above are unchanged)

E1 ran from 02:55 to 03:15. Complete record: `llm-council/bench/2026-12-05-e1-results.md`.

| # | Result | Verdict |
|---|---|---|
| 1 | 3,265 methods and 1,833 functions captured, no module skipped | held |
| 2 | `core/str`, fast-path on: 0 compile errors, no undefined value, 33 of 33 pass | held |
| 3 | Tiny, repaired, median of 3: 8.0 s (fresh original 12.6 s) | missed the range; the 9.5 s falsifier was not reached |
| 4 | `json.test.tml`, repaired: 13.8 s (fresh original 19.1 s) | missed |
| 5 | `std/json`, repaired: 59.4 s (fresh original 108.1 s) | held |
| 6 | `core/str`, fast-path on: 81.1 s; first file 4.4 s after the bootstrap | missed |
| 7 | `core/str`, off, repaired: 53.3 s (original 94.0 s); fast-path on is 52% slower than off | wrong |
| 8, 9 | not run | untested |

Three held, three missed, one wrong, two untested. The largest error is item 7: I expected the
working fast-path to be faster than no fast-path, and it is slower at 33 files.

## Part 3: correctness predictions for the parser repair (request 007), recorded at 03:24, before any build or validation run

The repair I intend: `SimpleTomlParser::skip_comment` consumes every consecutive comment line and
the whitespace between them, instead of one line. One function, used by every section parser.
No speed claim is made for this patch; the E1 timings belong to the comment relocation.

| # | Prediction | Wrong if |
|---|---|---|
| 1 | Before the fix, with today's binary, `tml update` at the repository root (it only loads the manifest of the current directory) prints "Could not parse tml.toml" and exits 1 | it exits 0 |
| 2 | Before the fix, the new unit tests fail exactly where three or more comment lines follow a key or a section header inside one section (the original manifest text among them); cases with one or two comment lines already pass | a case with three or more consecutive comment lines passes before the fix |
| 3 | After the fix, every new unit test passes, and `tml update` at the root, with the manifest untouched, prints "No dependencies to update." and exits 0 | any new test fails, or the command still exits 1 |
| 4 | After the fix, manifest untouched, the fast-path bootstrap captures 3,265 methods and 1,833 functions and skips nothing, the same counts as E1 with the comments moved | zero captured, or either count differs |
| 5 | After the fix, manifest untouched, `--suite=core/str --no-fail-fast` with the fast-path on: 33 executed, 33 passed, no compile error | any test fails or is not executed |
| 6 | After the fix, manifest untouched, the tiny file with debug logging shows more than 1,000 "AST cache hit" lines (E1 with the comments moved: 1,591) | zero |
| 7 | The existing C++ unit-test binary (`tml_tests`) is not built in this tree and has not been for some time. I give it about a 60% chance of building within the hour; if it does not, the unit tests are written but not executed and that gate stays unmet | not applicable: this is a stated uncertainty |
| 8 | If `tml_tests` builds, the existing builder tests (`BuildConfigTest`, `DependencyResolverTest`, `BuildScriptTest`) pass as before | a test that passed before the fix fails after it |

## Outcome of part 3 (added 2026-12-05 03:50, after the repair; the predictions above are unchanged)

Complete account: `llm-council/active_judge/queue/007-reply.md`.

| # | Result | Verdict |
|---|---|---|
| 1 | Original binary, `tml update` at the root: "Could not parse tml.toml", exit 1 (at 03:24 and again at 03:46) | held |
| 2 | Original parser, 15 unit tests: 13 fail, 2 pass. The two-line case fails; one comment line passes; three comment lines inside an array pass | wrong: the defect starts at two lines, and by the letter of the falsifier the array case (three lines, passing) triggers it |
| 3 | Repaired parser: 15 of 15 pass; `tml update` exits 0 and prints nothing (the message is logged at a level the default hides) | held, with the printed message wrong |
| 4 | 3,265 methods and 1,833 functions captured, nothing skipped, in two runs | held |
| 5 | `core/str`, fast-path on, manifest untouched: 33 executed, 33 passed, no compile error, in two runs | held |
| 6 | 1,591 "AST cache hit" lines, in two runs | held |
| 7 | `tml_tests` does not build: it cannot be configured with the default toolchain, and past that its existing files do not compile. The new tests ran in a separate small binary | the 40% case |
| 8 | not testable: `tml_tests` does not build | untested |

Five held (one with a wrong detail), one wrong, one stated uncertainty that went the unfavourable
way, one untested.

Note added 2026-12-05 04:10, after the review (request 008): the verdict on prediction 2 stands,
but "the defect starts at two lines" holds between two keys and before the next section header
only. Directly after a section header the original parser coped with two comment lines and failed
from three, which is what prediction 2 said for every position.

## Part 4 — review of the repair (request 008): predictions for the original parser

Recorded in `.sandbox/r008_diff_matrix.py` before the run, one per sample manifest: whether the
original parser reads it or rejects it, from reading the code. 86 manifests, run with the original
and the repaired binaries through `tml update`.

- 84 of 86 right.
- Wrong: two comment lines at the end of a file with no final newline (predicted rejected; it is
  read, because the second comment runs into the end of input).
- Wrong: two comment lines followed by a line that starts with `=` under `[dependencies]`
  (predicted rejected; it is read, because the parser accepts an empty key and finds the `=` on
  the next line).

Both misses are inputs the original parser accepts and I expected it to reject. For the repaired
parser the only expectation recorded was the heading over the eleven malformed samples, "must stay
rejected". Ten are rejected; one (three comment lines, then `= "x"`) is read, for the empty-key
reason above. Complete account: `llm-council/active_judge/queue/008-reply.md`.

## Part 5: Cycle 3, three more enum probes, recorded at 16:32, before any of them was built

Written after reading the declaration rule (`compiler/src/codegen/llvm/decl/enum.cpp`), the two
multi-argument constructors (`expr/call_enum.cpp`) and the multi-field pattern (`control/when.cpp`)
on v0.3.95, and before the judge's first request of the cycle. What the reading shows: the
reserved payload is the plain sum of the declared field sizes; a constructor lays its arguments
out as the literal struct of the types of the ARGUMENT VALUES; a pattern lays them out as the
literal struct of the DECLARED field types. Three rules, and nothing makes the second equal the
third. The probes are `.sandbox/layout_hc.tml`, `layout_hd.tml` and `layout_he.tml`, each built
three times and run three times with the runner of Cycle 2.

| # | Probe | Prediction | Wrong if |
|---|---|---|---|
| 1 | Hc: `Pair { P(I64, I32), Zero }`, built as `P(n, 9i32)` with `n: I32` | The checker accepts it (60%) | stated uncertainty |
| 2 | Hc | If it compiles, the constructor stores through `{ i32, i32 }` and the pattern loads through `{ i64, i32 }` | the two literal struct types are the same |
| 3 | Hc | If it compiles, the control (typed literals) passes; the first field of the narrow case reads 38654705671 (7 + 9 x 2^32) and the second does not read 9 | the narrow case reads 7 and 9 |
| 4 | Hd: `Narrow { Q(I32, I32), Zero }`, built as `Q(x, y)` with `x, y: I64` | The checker accepts it (50%) | stated uncertainty |
| 5 | Hd | If it compiles, the constructor stores 16 bytes through `{ i64, i64 }` into the 8-byte payload of `{ i32, i64 }`; the pattern reads 5 for the first field and 0 for the second | the second field reads 6 |
| 6 | Hd | If it compiles, in a struct between two sentinels the sentinel before the enum reads 6 (60%); the sentinel after it is unchanged | stated uncertainty for the first half; wrong if the trailing sentinel changes |
| 7 | He: `Wrap { T((I32, I64, I32)), Zero }`, one field that is a tuple | It parses (80%). The type is emitted as `{ i32, [2 x i64] }`: the tuple rule adds 4 + 8 + 4 with no padding, and the tuple value is 24 bytes | the payload is `[3 x i64]` or larger |
| 8 | He | Read back where it was built, the third element of the tuple does not read 303 | it reads 303 in every run |
| 9 | He: `Small { S(I8, I16, I8), Zero }` | Emitted as `{ i32, i32 }`, 8 bytes; the fields are addressed through `{ i8, i16, i8 }`, so the third is byte 8 of an 8-byte value | the payload is 8 bytes or more |
| 10 | He | Read back where it was built, the third field of `Small` does not read 33 (70%) | stated uncertainty |
| 11 | He | In a struct between two sentinels, the sentinel after `Small` is unchanged; the sentinel before it has its lowest byte replaced by 33 (60%) | stated uncertainty for the second half; wrong if the trailing sentinel changes |

## Part 6: Cycle 3, the repair: layouts derived from the code and predictions, recorded at 16:56, before any new driver was written, built or run

Written while answering request 022 of the judge, which allowed reading only. Nothing was built
or run between part 5 and this part. The reading is
`docs/analysis/general-review-2026-12/14-enum-layout-sites-2026-12-05.md`. Layouts follow the
alignments of the datalayout line the compiler emits (`i8` 1, `i16` 2, `i32` 4, `i64` 8). "Today"
is the declaration rule of v0.3.95: field sizes added with no padding, then `i32` up to 4 bytes,
`i64` up to 8, `[N x i64]` above. "After" is a repair that reserves the padded extent of the
fields, keeps those three carriers and changes nothing else. Every enum below has a second,
empty variant. The box is `{ I64, E, I64 }` with a sentinel before and after the enum.

**Layouts.**

| Shape | Field offsets in the payload; extent | Type today | Type after | Size today, after | Box size and offset of the last sentinel: today, after |
|---|---|---|---|---|---|
| `Three`: `V(I32, I64, I32)`, the probe of Cycle 2, unchanged | 0, 8, 16; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S1: `V(I8, I64, I8)` | 0, 8, 16; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S2: `V(I8, I64, I16, I32)` | 0, 8, 16, 20; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S3, control: `V(I32, I64)` | 0, 8; 16 | `{ i32, [2 x i64] }` | unchanged | 24, 24 | 40 and 32, unchanged |
| S4: `X(I64, I64)` and `Y(I8, I64, I8)` | X: 0, 8; 16. Y: 0, 8, 16; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S5, generic: `G[T] { V(I32, T, I32), Empty }` as `G[I64]` | 0, 8, 16; 24 | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| S6, generic control: `G2[T] { V(I32, T), Empty }` as `G2[I64]` | 0, 8; 16 | `{ i32, [2 x i64] }` | unchanged | 24, 24 | 40 and 32, unchanged |
| `Wrap`: `T((I32, I64, I32))`, probe He | one field of 24 bytes | `{ i32, [2 x i64] }` | `{ i32, [3 x i64] }` | 24, 32 | 40 and 32, 48 and 40 |
| `Small`: `S(I8, I16, I8)`, probe He | 0, 2, 4; 6 | `{ i32, i32 }` | `{ i32, i64 }` | 8, 16 | 24 and 16, 32 and 24 |

**Predictions.** Numbers continue part 5.

| # | Case | Prediction | Wrong if |
|---|---|---|---|
| 12 | The enum probe of Cycle 2 after the repair | Its IR differs from the baseline IR in the line of `%struct.Three`, which becomes `{ i32, [3 x i64] }`, and in the two version lines if the version changes. In nothing else | another line differs: that calls for an explanation, it is not a failure by itself |
| 13 | The same | `Three` 32 bytes, `HaBox` 48, the trailing sentinel at offset 40; 16 of 16 predicates pass in 9 of 9 runs | a predicate fails in any run |
| 14 | The same | Exit code 0 in 9 of 9 runs (85%). The only stores outside a value that the IR shows are the ones the repair brings inside; the cause of the crash was never located | stated uncertainty. If the crash stays: the layouts agree and a complete runnable repair is not shown |
| 15 | The struct controls of Cycle 2 after the repair | IR equal to the baseline's except the version lines; 90 of 90 predicates, exit code 0, 9 of 9 runs | anything else |
| 16 | S3 and S6 on the baseline compiler | Every predicate passes. They run first in their drivers, before any affected value is built | a control fails on the baseline |
| 17 | S1 on the baseline compiler | Type line `{ i32, [2 x i64] }`. The third field does not read back wherever a copy lies between the store and the load | the third field reads back in every stage and every run |
| 18 | S2 on the baseline compiler | The third and the fourth field do not read back | both read back in every stage and every run |
| 19 | S4 on the baseline compiler | `X` reads back; the third field of `Y` does not | the third field of `Y` reads back in every stage and every run |
| 20 | S5 on the baseline compiler | The instance is emitted with `[2 x i64]` and fails as `Three` does (85%): the generic rule is a copy of the non-generic one | the baseline line has `[3 x i64]` |
| 21 | S1 held in a box, baseline | The trailing sentinel is unchanged. The lowest byte of the leading sentinel is replaced by the third field's value (60%; assumes the stack layout seen in Cycle 2) | stated uncertainty for the second half; wrong if the trailing sentinel changes |
| 22 | Every new driver on the baseline compiler | The process ends with a crash, as the probe of Cycle 2 does (70%) | stated uncertainty |
| 23 | S1 to S6, `Wrap` and `Small` after a repair that covers non-generic and generic declarations and lays literal structs out with their padding | The type lines of the table; every predicate passes; exit code 0 | a predicate fails |
| 24 | `Small` after the repair | It grows from 8 to 16 bytes: its fields extend to 6 bytes and the carrier above 4 bytes is `i64` | it stays `{ i32, i32 }` and passes |
| 25 | Hf: a struct of five `I64` given as the value of a `when`, baseline | The fifth field does not survive, or a neighbour is overwritten (60%): the result slot of a `when` is 32 bytes | stated uncertainty: a path that sizes the slot from the result type may exist that I did not read |
| 26 | Hi: a non-generic enum `V(I32, I64, I32)` imported from a module next to the driver and held in a struct of the driver, baseline | The unit's type line for it has `[2 x i64]`, written when the imported module is declared (55%); `[3 x i64]` from the registry rule (25%); no payload at all (20%) | stated uncertainty |

Not predicted here: Hc and Hd keep the predictions of part 5.


---

# Attachment: llm-council/active_judge/docs/06-next-cycle-plan.md

# Next cycle: bounded enum layout repair

## Question

Can local enum allocation, payload field access and value-copy extent agree after bounded repair, without breaking supported controls?

## Starting evidence

**Fact:** Cycle 2 reproduced allocation/access disagreement and runtime corruption on tested AST path. Sources: `05-layout-experiment-decision.md`, experiment reply `018`, recorded findings G-150 through G-152.

**Fact:** Crashing instruction remains unlocated. Current evidence does not attribute broader suite crashes to this defect or demonstrate disagreement between generators.

**Recommendation:** Repair reproduced local defect before expanding architecture scope. `owner-pending-semantic-spine.md` remains owner recommendation, not authorization for redesign.

## Voices and sequence

1. Consult A, C, D, E and F independently on smallest repair boundary and regression protocol. Supply Cycle 2 evidence and relevant code facts; withhold B's proposed repair interpretation during proposals.
2. Hold one cross-critique. Ask B to verify actual allocation, access and copy sites, current compiler identity, shared-tree availability and bounded repair feasibility.
3. Record predictions before execution. Use Jev for disputed discrete choices, including any choice depending on D's proposal.
4. Request bounded code change and matched validation from B. If safe repair exceeds available scope, request smallest separating experiment instead; do not launch architecture work.

## Expected product

**Recommendation:** Local patch plus runnable regression retaining original failing enum case and supported controls. Record exact commands, source changes, compiler identities, generated layout/access/copy evidence, raw outcomes and limitations. No commit or publication required.

## Validation contract to lock before execution

**Recommendation:** Compare pre-repair and repaired compiler on same machine and same probe inputs. Preserve original failing artifacts; use only `.sandbox/` for scratch. Revalidate baseline if compiler identity changed.

**Recommendation:** Measure allocated extent, accessed byte ranges, copy extent, field readback, sentinel integrity and process exit. Repeat each runtime case three times, following Cycle 2 constraint.

**Recommendation:** Accept repair only when accesses fit allocated representation, copies preserve required payload, all tested field and sentinel predicates pass on every repetition, processes exit successfully, and supported controls retain expected behavior. Any mismatch or control regression rejects repair. Missing baseline, blocked build or uncertain path attribution yields incomplete validation, not success.

**Hypothesis:** Aligning allocation and copy extent with actual field layout removes reproduced field loss and sentinel corruption. Crash removal remains separately measured; crashes may have another cause.

## Constraints

**Recommendation:** Each experiment fits one hour wall-clock. Build compiler only through `scripts\build.bat`; verify produced binary rather than trusting wrapper success. Use `tml test <file>` or `tml build --stage=parser:cpp`, explicit integer types, and artifact-backed generator attribution. Record commit, binary identity and built uncommitted changes. No temporary directories, repository copies, worktrees, destructive git operations or branch switching. Leave `compiler-tml/` frozen. Never read `.env`.

## Completion criterion

**Recommendation:** Close with measured repair outcome and regression artifacts, or exact blocker and missing decision. Distinguish verified local repair, rejected repair and incomplete validation. Do not infer architecture correctness, MIR correctness or broad suite recovery from local success.
