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

Cycle 3 question: can bounded repair make local enum allocation, payload access and value-copy extent agree without breaking supported controls? Give independent proposal, at most 10000 characters. Use attached dossier and approved plan; B's task item 1.4 intentionally withheld. Owner authorized task phase0y from Cycle 2 recommendation: repair reproduced defect locally, retain regression; no redesign or generator retirement. Compare smallest declaration-side repair with bounded shared AST layout calculation; propose another boundary only if evidence requires it. Identify exact code facts versus hypotheses, strongest risk, required code inspection, and evidence that would change your position. Propose minimal runnable regression and matched validation: unchanged Cycle 2 enum and struct controls mandatory; distinguish necessary added coverage from deferred generic/imported/reference/cache/MIR paths. Record conditional predictions for allocation/access/copy agreement, field and sentinel outcomes, exit status, controls; crash cause remains unlocated. Supply metrics and acceptance/rejection/incomplete thresholds before execution. Baseline already measured on same Windows machine, committed v0.3.95 compiler sources; commands and identities attached. Each experiment capped at one hour. Repository full gate remains mandatory; compiled state records prior full run at 78 minutes, so suggest feasible bounded scheduling rather than waiving gate. No external toolchain capabilities count as facts until B verifies actual toolchain. Do not infer broad suite crash recovery from local repair.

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


---

# Attachment: docs/analysis/general-review-2026-12/11-layout-experiment-2026-12-05.md

# 11 — Layout experiment: structs agree, one enum shape does not

**Question this file answers:** file 07 (G-111) found that the layout of a
type is worked out in several places that agree only through the type's name.
Does that produce a wrong program today, on a path the compiler supports?

**Short answer.** For structs, no, within what was run: an ordinary struct, a
local `@packed` struct and an imported `@packed` struct all have the declared
size and field offsets, and every read and write lands where it should. For
enums, yes: a variant with the fields `(I32, I64, I32)` is given 16 bytes of
payload and is then written and read as if it had 24. The third field is
stored outside the value. In the test program it never reads back, a
neighbouring value is overwritten, and the program ends with a segmentation
fault in every run.

**How this was done.** An experiment requested by the council judge
(`llm-council/active_judge/queue/018-claude.md`), run under a protocol fixed
before execution
(`llm-council/active_judge/docs/04-layout-experiment-preregistration.md`).
The reply is `018-reply.md` in the queue folder. Run on 2026-12-05 from
09:56:06 to 10:04:15 on Windows x64. No compiler source was edited and nothing
was built except the probe programs. Labels: **MEASURED** (run on that date),
**IR** (read in the IR the compiler emitted for the probes), **CODE** (read in
compiler source), **INFERRED**, **HYPOTHESIS** (a prediction nobody has run).
The probe sources, the commands and the hashes are in
[file 12](12-layout-experiment-probes-2026-12-05.md).

**Compiler under test.** `tml 0.3.92 (modular)`: HEAD `83cb96c5` plus the
uncommitted repair work of that morning (41 modified and 24 untracked paths
under `compiler/`), as built at 09:48. No compiler source file was newer than
the compiler libraries on disk; that the incremental build took in every edit
was not verified independently. The identity of the tree and of the binaries
was recorded before and after the run and is the same (file 12).

**Protocol.** Two driver programs, each lowered six times (three times to IR,
three times to an executable) with
`tml build <file> --stage=parser:cpp --no-cache [--emit-ir]`, each executable
run three times. Counting the preflight builds, the core driver ran 12 times
and the enum driver 15 times.

---

## G-150 — Ordinary and `@packed` structs, local or imported, are laid out as declared on the direct build path

**Evidence.**
- IR: the unit holds one type line per struct:
  `%struct.Plain = type { i8, i32, i8 }`,
  `%struct.PackedLocal = type <{ i8, i32, i8 }>` and
  `%struct.PackedMod = type <{ i8, i32, i8 }>`. The imported one is written in
  the section headed `; Generic types from imported modules`, that is, during
  the imported-module phase (`compiler/src/codegen/llvm/core/generate.cpp:1055-1075`).
  Which of the possible sites wrote it is not observable in the IR.
- IR: no `getelementptr` in the unit uses an anonymous aggregate type. Every
  access to these structs, in the driver and in the imported module's own
  functions (emitted in the same unit), goes through the named type line.
  `size_of[T]()` and `field_offset[T](i)` are computed from the same line.
- MEASURED, 12 of 12 runs, byte-identical output once the memory tracker's
  warnings are removed (G-154): `Plain` has size 12 and offsets 0/4/8;
  `PackedLocal` and `PackedMod` have size 6 and offsets 0/1/5. A box
  `{ I64, T, I64 }` has size 32/24/24 with `T` at 8; `T` after an `I8` sits at
  4/1/1.
- MEASURED: 90 predicates pass, none fails. For each type: fields and both
  `I64` sentinels are correct after construction in place, after the caller
  assigns a field, after a helper assigns it through `mut ref`, after a helper
  builds and returns the value, and after a returned value is placed in a box.
- MEASURED: `use layout_mod::{PackedMod, make_mod, bump_mod}`, an import of a
  file next to the driver, resolved at the first attempt. No committed test
  uses that form (by the search reported in council reply 015).
- IR: the IR of the four lowerings is byte-identical (SHA-256
  `d8a5c6c4...a132b`).

**Impact.** The `@packed` work of v0.3.92 holds on this path, including across
a module boundary: hypothesis H2 of file 07 did not happen here, and H1 was
already void (a local `@packed` type forces the AST generator,
`compiler/src/query/query_core.cpp:904-927`).

**Confidence.** High for what was run. The agreement is that of a single
authority: inside one compilation unit the declaration, the accesses and the
intrinsics all read one type line. Nothing here tests two units compiled
separately, the test runner, the pre-compiled library path, the MIR pipeline,
or the default cache mode of `tml build`.

---

## G-151 — An enum variant `(I32, I64, I32)` is given 16 bytes and accessed as 24

**Evidence.** The enum is `type Three { V(I32, I64, I32), Empty }`, declared in
the driver. IR lines are those of the retained file for the enum driver (four
lowerings, byte-identical, SHA-256 `bf0f31f2...975877`). The emitted
datalayout aligns `i32` to 4 and `i64` to 8.

- IR: `%struct.Three = type { i32, [2 x i64] }` (line 146). That is 24 bytes:
  the tag at bytes [0,4) and a payload at [8,24), 16 bytes.
- CODE: the 16 comes from the declaration rule, which adds the sizes of a
  variant's fields without padding (4 + 8 + 4) and rounds up to whole `i64`
  slots (`compiler/src/codegen/llvm/decl/enum.cpp:168-297`).
- IR: a value is built in an `alloca %struct.Three`; the payload pointer is
  field 1; each field is stored through
  `getelementptr inbounds { i32, i64, i32 }, ptr %payload, i32 0, i32 N`
  (`@tml_main` lines 499-507, 598-606, 617-625; `@tml_make_three` 321-333).
  Under the datalayout that aggregate puts its fields at 0, 8 and 16 and is 24
  bytes long. The third `store i32` therefore covers bytes [24,28) of a
  24-byte `alloca`.
- IR: whole values move by `load %struct.Three` / `store %struct.Three`
  (lines 508-512, 555-557, 607-609, 626-628, 644-645; return by value
  334-335; parameter by value 347-352). Each moves 24 bytes.
- IR: `when` copies the value into a fresh `alloca %struct.Three` and reads
  the third field from bytes [24,28) of that copy (lines 518-521 with the load
  at 534, 563-566 with 579, 651-654 with 667; `@tml_read_three` 358-361 with
  431).
- CODE: the access side is `compiler/src/codegen/llvm/expr/call_enum.cpp:734-751`
  (construction) and `compiler/src/codegen/llvm/control/when.cpp:889-959`
  (matching).

The accessed interval [24,28) lies wholly outside the 24 bytes of the value,
on every write and on every read, and no copy carries it.

**Impact.** This is a defect in the compiler, not in the probe: reservation
and access are computed by two rules that disagree for this shape. The same
contradiction is in every lowering.

**Confidence.** High. It is read directly in the emitted IR and confirmed by
`size_of[Three]()` printing 24 at run time.

---

## G-152 — At run time the third field never reads back, a neighbouring value is overwritten, and the program crashes at exit

**Evidence.** MEASURED on the 12 runs that printed their results (the first
three preflight runs lost theirs, G-154).

| Stage | first | second | third (expected 303) |
|---|---|---|---|
| read in the function that built the value | 101 | 202 | 0 |
| built by a helper and returned | 101 | 202 | 3 |
| passed by value to a function that reads it | 101 | 202 | a different value from run to run (8 values in 12 runs) |
| held in a struct between two `I64` sentinels | 101 | 202 | 0 |

- MEASURED: in the last stage the sentinel after the enum is unchanged and
  the sentinel before it reads 1229782937960972591 in 12 of 12 runs. The
  expected value is 0x1111111111111111; the value read is 0x111111110000012F,
  whose low four bytes are 303, the value of the third field.
- IR: in that stage the leading sentinel is stored first (line 616), the enum
  is then built in a temporary with `store i32 303` at the temporary's bytes
  [24,28) (line 625), and the sentinel is read afterwards (line 633). INFERRED
  from the value: the temporary sits directly below the struct in the stack
  frame. The frame itself was not inspected.
- IR: no store targets the third-field interval of the enum held inside the
  struct, which is where the trailing sentinel starts. The unchanged trailing
  sentinel is therefore not evidence that writes stay inside the value.
- MEASURED: all 16 predicates and the final line are printed, then the
  process ends with a segmentation fault: 15 of 15 runs, with both output
  channels. The core driver, built by the same compiler against the same
  runtime, exits 0 in 12 of 12 runs.
- Six predicates fail in every run: the third field in each of the four
  stages and the leading sentinel, read twice.

**Impact.** A program that uses such a variant computes with whatever lies
after the value and overwrites it. Reading back immediately does not help:
between every write and every read there is a 24-byte copy, so the read never
goes to the address the write used.

**Confidence.** High for the wrong third field and the overwritten sentinel:
same result in every run, with the allocation and access lines of G-151
behind it. The crash at exit is observed and not attributed: no debugger or
disassembly was used, so what the out-of-bounds stores hit in the frame of
`main` is not known.

---

## G-153 — Predicted from the code, not run: other paths size the same enum differently

**Evidence.**
- CODE: when a unit rebuilds a non-generic enum from the module registry, the
  payload is sized by another rule, which aligns each field before adding it
  (`compiler/src/codegen/llvm/core/llvm_types.cpp:864-909`). For
  `(I32, I64, I32)` it gives 20 bytes and the slot `[3 x i64]`: a 32-byte
  type, against the 24 bytes of the unit that declares the enum.
- CODE: a third rule sizes the payload in
  `compiler/src/codegen/llvm/decl/llvm_struct_decl.cpp:186-222`, and the MIR
  pipeline has a fourth (`compiler/src/codegen/mir_codegen.cpp:1735-1781`).
- INFERRED from the declaration rule: the defect of G-151 needs a variant
  whose padded field layout extends past the unpadded sum rounded up to 8
  bytes. `(I8, I64, I8)` qualifies; `(I32, I64)` and `(I32, I32, I64)` do not.

**HYPOTHESIS, never run.**
- H3: two units disagree on the size of the same multi-field enum, one
  declaring it and one rebuilding it from the registry.
- H4: access in place through a reference to an enum held in a struct reads
  and writes the bytes of the field that follows it.
- H5: some of the run-time crashes of the full test run (file 09, G-134) come
  from this defect. Nothing measured here supports or rejects that.

**Impact.** The experiment reached one of the four sizing rules. How many
enums in the library have an affected shape was not counted.

**Confidence.** High for the reading of each rule. The hypotheses are
untested.

---

## G-154 — Side observations

- MEASURED / CODE: the IR that `tml build` writes has no `source_filename`
  line. The generator writes it only when a source file name was passed in
  its options (`compiler/src/codegen/llvm/core/runtime.cpp:42-47`), and this
  path passes none. Reply 015 of the council named that line as the way to
  tell the two generators apart; on this path it cannot. What does tell them
  apart: section comments that only the AST generator's sources write
  (`; Runtime type declarations`, `; Generic types from imported modules`,
  among others), present in every retained IR, and the first line, which the
  MIR emitter makes a comment
  (`compiler/src/codegen/mir_codegen.cpp:1043-1052`). Both drivers were
  compiled by the AST generator. This is evidence from the output, not a
  trace of the routing decision.
- MEASURED: both programs print lines of the form
  `WARN [memory] INVALID FREE: <address> (not tracked ...)` on stderr, each
  with a timestamp: 91 per run of the core driver, 20 per run of the enum
  driver. INFERRED: the count seems to follow the number of text values built
  for printing. Raw outputs of two runs therefore never match. Not
  investigated.
- MEASURED / CODE: `println` does not flush
  (`compiler/runtime/core/essential.c:374-381`). When standard output goes to
  a file and the program crashes, everything it printed is lost. The enum
  driver prints through `eprintln`, which the runtime has and the compiler
  does not register; an `@extern("eprintln")` declaration reaches it.
- IR: a function of the imported module that returns nothing is defined as
  `define void` and called as `call {}` in the same unit. The program ran
  correctly. Not pursued.
- MEASURED: executables built from byte-identical IR differ in their hash
  from build to build. Not interpreted.

---

## Corrections this experiment forces elsewhere

- File 07, G-111, row "Layout, imported struct": "always an ordinary struct
  type, with no packed or simd branch" is no longer true since v0.3.92. The
  sites that rebuild an imported struct read the packed flag, and the imported
  `@packed` struct of this experiment was emitted packed.
- File 07, H1 and H2: H1 is void and H2 did not happen on the path tested
  (G-150).
- File 07, "Smallest next step": done, in a different shape. The `Bool` probe
  was dropped by the council because a `Bool` field is one byte at both
  emission sites; the enum case replaced it.

## Not checked

- Any path other than `tml build` with the compiler's own parser and
  `--no-cache`: the test runner, the pre-compiled library path, the default
  cache mode, the MIR pipeline.
- Generic enums, enums imported from a module, and every variant shape other
  than `(I32, I64, I32)`.
- H3, H4 and H5.
- Which site writes the type line of an imported struct.
- Why the enum program crashes at exit.
- Linux and macOS.

## Smallest next step

Not taken here: the council's protocol excluded any repair. A repair would
make the payload reservation and the field access use one rule in the AST
generator's enum declaration, keep the enum driver of file 12 as a regression
test, and then run H3 and H4.


---

# Attachment: docs/analysis/general-review-2026-12/12-layout-experiment-probes-2026-12-05.md

# 12 — Layout experiment: probes, commands and raw evidence

List for [file 11](11-layout-experiment-2026-12-05.md). Generated on 2026-12-05 from the
experiment's scratch files, so the sources and hashes below are copies, not transcriptions.
The scratch folder is not kept; this file is the durable copy.

## How to run it again

Save the three `.tml` sources below side by side (the experiment used `.sandbox/`, which the
test runner does not scan), then, from the repository root, for `F` in `layout_probe` and
`layout_ha`:

```text
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache --emit-ir
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache
build/debug/F.exe
```

The first command writes `build/debug/F.ll` and stops before the object and the link. With
`--no-cache` the second compiles the same IR text into `build/debug/F.exe`. `--stage=parser:cpp`
selects the compiler's own parser. The exit code of a program is the number of its first
failed predicate, 0 when none failed. `layout_probe` prints on standard output, `layout_ha` on
standard error. The runner and the comparison script used on the day are at the end.

In the tables, build `p0` and `p1` are the preflight builds; `1`, `2` and `3` are the three
builds of the protocol. Build `p0` of `layout_ha` is an earlier text of that program, which
printed with `println` and lost its output in the crash.

## Identity of the compiler

| Recorded | HEAD | SHA-256 of `git diff -- compiler` | Modified | Untracked | Version |
|---|---|---|---|---|---|
| before, 2026-12-05 09:56:06 | `83cb96c54253b87c7d9eef748266b5e8627d32c8` | `372a64c771bff08c6e239cd5703fdd4a962f83229fc1928cd71e7bd59f3b395a` | 41 | 24 | `tml 0.3.92 (modular)` |
| after, 2026-12-05 10:04:14 | `83cb96c54253b87c7d9eef748266b5e8627d32c8` | `372a64c771bff08c6e239cd5703fdd4a962f83229fc1928cd71e7bd59f3b395a` | 41 | 24 | `tml 0.3.92 (modular)` |

| Binary | Bytes | Written | SHA-256 before | Same after |
|---|---|---|---|---|
| `build/debug/bin/plugins/tml_codegen_x86.dll` | 51937792 | 2026-12-05 09:48:00 | `192793076b328018a2a6e9239bf70044237543d8b3b3c6e4d6c36d51f6638b7b` | yes |
| `build/debug/bin/plugins/tml_compiler.dll` | 71797760 | 2026-12-05 09:48:00 | `339318084890193c5a9621732104daacacc906498cd449889757cd6c4c6b8c36` | yes |
| `build/debug/bin/plugins/tml_mcp.dll` | 12288 | 2026-12-05 09:48:00 | `86fbe47d1a50e476437b157b52ce61bd059b96f181a8c3a5d118c4f4d15db49e` | yes |
| `build/debug/bin/plugins/tml_test.dll` | 48640 | 2026-12-05 09:48:00 | `4754c384dd3acb51c6868c141f3d80ac9ffb59204868c51a9a08988e462db3f3` | yes |
| `build/debug/bin/plugins/tml_tools.dll` | 12288 | 2026-12-05 03:26:40 | `b21674e26bb4a5816cfb8e7cb715979e1cb927f6755d43b13d4d5a6012a41dbe` | yes |
| `build/debug/bin/tml.exe` | 1336832 | 2026-12-05 05:32:57 | `69b42da4b34f7a35aedbfafb316acc7b33e3fbdd2722e1912870f622c5da6925` | yes |

## Lowerings

| Driver | Build | Started | IR exit | SHA-256 of the IR | Executable exit | SHA-256 of the executable |
|---|---|---|---|---|---|---|
| `layout_probe` | p0 | 2026-12-05 09:56:07 | 0 | `d8a5c6c466f133ff1d894387c4aaafb3d1a52c2f5305b8c4c69ce0f6a2fa132b` | 0 | `b1ae1af52d405dd4d6ade42748bbb60d70a9fab56c9515b2871b0f3f28636b3d` |
| `layout_ha` | p0 | 2026-12-05 09:56:56 | 0 | `74cb41ae2f9dbca7417fa0c777c3d937a9acdd377d35e84e6a510321186978b2` | 0 | `455b32e5cb09309f6ba90e49f1128d94492d0c3e93dc51fb5d99caf90bded6bd` |
| `layout_ha` | p1 | 2026-12-05 09:58:48 | 0 | `bf0f31f27a6d9ce4a2e750b774c6b8e012ddf1ae8ec25f3fdced4c7478975877` | 0 | `5eda7545c219a4c158c37655182a7430246943a30fa37267fa4b33fac3b69e74` |
| `layout_probe` | 1 | 2026-12-05 10:03:11 | 0 | `d8a5c6c466f133ff1d894387c4aaafb3d1a52c2f5305b8c4c69ce0f6a2fa132b` | 0 | `dcb083ba63d3235619af01adb906c305dd5ba80ca25e552e11690cef1e58a839` |
| `layout_probe` | 2 | 2026-12-05 10:03:25 | 0 | `d8a5c6c466f133ff1d894387c4aaafb3d1a52c2f5305b8c4c69ce0f6a2fa132b` | 0 | `e01331410578dc2e08242543dcda15c941eab3c19c28a7e566d853edf7fe92a7` |
| `layout_probe` | 3 | 2026-12-05 10:03:40 | 0 | `d8a5c6c466f133ff1d894387c4aaafb3d1a52c2f5305b8c4c69ce0f6a2fa132b` | 0 | `4c8c9480f7d5194a596ec200c02d53efdff755f0de8ff23c06754e5b0ae8b750` |
| `layout_ha` | 1 | 2026-12-05 10:03:53 | 0 | `bf0f31f27a6d9ce4a2e750b774c6b8e012ddf1ae8ec25f3fdced4c7478975877` | 0 | `a163b6f61ff496857eb1042b3239e4d3db026682e8cfcff4f8bda6526f4df2f7` |
| `layout_ha` | 2 | 2026-12-05 10:04:00 | 0 | `bf0f31f27a6d9ce4a2e750b774c6b8e012ddf1ae8ec25f3fdced4c7478975877` | 0 | `dc17130e3ddeaac1dac586a75f1f92bcea656737f07e8bc3a6248f71196cdc30` |
| `layout_ha` | 3 | 2026-12-05 10:04:07 | 0 | `bf0f31f27a6d9ce4a2e750b774c6b8e012ddf1ae8ec25f3fdced4c7478975877` | 0 | `7989ecd00103ac7dd14b94639f73637e68b8e97cad6556f3ae0f327fdc276c56` |

## Runs

| Driver | Build | Run | Started | Exit code |
|---|---|---|---|---|
| `layout_probe` | p0 | 1 | 2026-12-05 09:56:20 | 0 |
| `layout_probe` | p0 | 2 | 2026-12-05 09:56:20 | 0 |
| `layout_probe` | p0 | 3 | 2026-12-05 09:56:20 | 0 |
| `layout_ha` | p0 | 1 | 2026-12-05 09:57:01 | 139 |
| `layout_ha` | p0 | 2 | 2026-12-05 09:57:02 | 139 |
| `layout_ha` | p0 | 3 | 2026-12-05 09:57:02 | 139 |
| `layout_ha` | p1 | 1 | 2026-12-05 09:58:55 | 139 |
| `layout_ha` | p1 | 2 | 2026-12-05 09:58:55 | 139 |
| `layout_ha` | p1 | 3 | 2026-12-05 09:58:55 | 139 |
| `layout_probe` | 1 | 1 | 2026-12-05 10:03:25 | 0 |
| `layout_probe` | 1 | 2 | 2026-12-05 10:03:25 | 0 |
| `layout_probe` | 1 | 3 | 2026-12-05 10:03:25 | 0 |
| `layout_probe` | 2 | 1 | 2026-12-05 10:03:40 | 0 |
| `layout_probe` | 2 | 2 | 2026-12-05 10:03:40 | 0 |
| `layout_probe` | 2 | 3 | 2026-12-05 10:03:40 | 0 |
| `layout_probe` | 3 | 1 | 2026-12-05 10:03:52 | 0 |
| `layout_probe` | 3 | 2 | 2026-12-05 10:03:52 | 0 |
| `layout_probe` | 3 | 3 | 2026-12-05 10:03:52 | 0 |
| `layout_ha` | 1 | 1 | 2026-12-05 10:03:59 | 139 |
| `layout_ha` | 1 | 2 | 2026-12-05 10:03:59 | 139 |
| `layout_ha` | 1 | 3 | 2026-12-05 10:04:00 | 139 |
| `layout_ha` | 2 | 1 | 2026-12-05 10:04:06 | 139 |
| `layout_ha` | 2 | 2 | 2026-12-05 10:04:06 | 139 |
| `layout_ha` | 2 | 3 | 2026-12-05 10:04:06 | 139 |
| `layout_ha` | 3 | 1 | 2026-12-05 10:04:13 | 139 |
| `layout_ha` | 3 | 2 | 2026-12-05 10:04:13 | 139 |
| `layout_ha` | 3 | 3 | 2026-12-05 10:04:14 | 139 |

Exit code 139 is what the shell reports for a segmentation fault.

## Output of `layout_probe`

The same in all 12 runs once the `WARN [memory] INVALID FREE` lines are removed (91 such lines per run).

```text
ok 10 Plain size_of = 12
ok 11 Plain offset a = 0
ok 12 Plain offset b = 4
ok 13 Plain offset c = 8
info Plain box size_of = 32
info Plain box offset v = 8
info Plain box offset g1 = 24
info Plain offset after an I8 = 4
ok 14 Plain built a = 17
ok 15 Plain built b = 305419896
ok 16 Plain built c = 51
ok 17 Plain built g0 = 1229782938247303441
ok 18 Plain built g1 = 2459565876494606882
ok 19 Plain caller-set a = 17
ok 20 Plain caller-set b = 19088743
ok 21 Plain caller-set c = 51
ok 22 Plain caller-set g0 = 1229782938247303441
ok 23 Plain caller-set g1 = 2459565876494606882
ok 24 Plain helper-set a = 17
ok 25 Plain helper-set b = 1985229328
ok 26 Plain helper-set c = 51
ok 27 Plain helper-set g0 = 1229782938247303441
ok 28 Plain helper-set g1 = 2459565876494606882
ok 29 Plain returned a = 17
ok 30 Plain returned b = 305419896
ok 31 Plain returned c = 51
ok 32 Plain ref-set a = 17
ok 33 Plain ref-set b = 19088743
ok 34 Plain ref-set c = 51
ok 35 Plain boxed-return a = 17
ok 36 Plain boxed-return b = 305419896
ok 37 Plain boxed-return c = 51
ok 38 Plain boxed-return g0 = 1229782938247303441
ok 39 Plain boxed-return g1 = 2459565876494606882
ok 60 PackedLocal size_of = 6
ok 61 PackedLocal offset a = 0
ok 62 PackedLocal offset b = 1
ok 63 PackedLocal offset c = 5
info PackedLocal box size_of = 24
info PackedLocal box offset v = 8
info PackedLocal box offset g1 = 16
info PackedLocal offset after an I8 = 1
ok 64 PackedLocal built a = 17
ok 65 PackedLocal built b = 305419896
ok 66 PackedLocal built c = 51
ok 67 PackedLocal built g0 = 1229782938247303441
ok 68 PackedLocal built g1 = 2459565876494606882
ok 69 PackedLocal caller-set a = 17
ok 70 PackedLocal caller-set b = 19088743
ok 71 PackedLocal caller-set c = 51
ok 72 PackedLocal caller-set g0 = 1229782938247303441
ok 73 PackedLocal caller-set g1 = 2459565876494606882
ok 74 PackedLocal helper-set a = 17
ok 75 PackedLocal helper-set b = 1985229328
ok 76 PackedLocal helper-set c = 51
ok 77 PackedLocal helper-set g0 = 1229782938247303441
ok 78 PackedLocal helper-set g1 = 2459565876494606882
ok 79 PackedLocal returned a = 17
ok 80 PackedLocal returned b = 305419896
ok 81 PackedLocal returned c = 51
ok 82 PackedLocal ref-set a = 17
ok 83 PackedLocal ref-set b = 19088743
ok 84 PackedLocal ref-set c = 51
ok 85 PackedLocal boxed-return a = 17
ok 86 PackedLocal boxed-return b = 305419896
ok 87 PackedLocal boxed-return c = 51
ok 88 PackedLocal boxed-return g0 = 1229782938247303441
ok 89 PackedLocal boxed-return g1 = 2459565876494606882
ok 110 PackedMod size_of = 6
ok 111 PackedMod offset a = 0
ok 112 PackedMod offset b = 1
ok 113 PackedMod offset c = 5
info PackedMod box size_of = 24
info PackedMod box offset v = 8
info PackedMod box offset g1 = 16
info PackedMod offset after an I8 = 1
ok 114 PackedMod built a = 17
ok 115 PackedMod built b = 305419896
ok 116 PackedMod built c = 51
ok 117 PackedMod built g0 = 1229782938247303441
ok 118 PackedMod built g1 = 2459565876494606882
ok 119 PackedMod caller-set a = 17
ok 120 PackedMod caller-set b = 19088743
ok 121 PackedMod caller-set c = 51
ok 122 PackedMod caller-set g0 = 1229782938247303441
ok 123 PackedMod caller-set g1 = 2459565876494606882
ok 124 PackedMod helper-set a = 17
ok 125 PackedMod helper-set b = 1985229328
ok 126 PackedMod helper-set c = 51
ok 127 PackedMod helper-set g0 = 1229782938247303441
ok 128 PackedMod helper-set g1 = 2459565876494606882
ok 129 PackedMod returned a = 17
ok 130 PackedMod returned b = 305419896
ok 131 PackedMod returned c = 51
ok 132 PackedMod ref-set a = 17
ok 133 PackedMod ref-set b = 19088743
ok 134 PackedMod ref-set c = 51
ok 135 PackedMod boxed-return a = 17
ok 136 PackedMod boxed-return b = 305419896
ok 137 PackedMod boxed-return c = 51
ok 138 PackedMod boxed-return g0 = 1229782938247303441
ok 139 PackedMod boxed-return g1 = 2459565876494606882
first failed predicate: 0
```

## Output of `layout_ha`

Build 1, run 1, with the `WARN [memory] INVALID FREE` lines removed (20 per run). The 12 runs that printed agree on
every line except the value of predicate 9.

```text
info Three size_of = 24
info HaBox size_of = 40
info HaBox offset e = 8
info HaBox offset g1 = 32
ok 1 Ha immediate first = 101
ok 2 Ha immediate second = 202
FAIL 3 Ha immediate third = 0 expected 303
ok 4 Ha returned first = 101
ok 5 Ha returned second = 202
FAIL 6 Ha returned third = 3 expected 303
ok 7 Ha passed first = 101
ok 8 Ha passed second = 202
FAIL 9 Ha passed third = -1983308081 expected 303
FAIL 10 Ha boxed g0 = 1229782937960972591 expected 1229782938247303441
ok 11 Ha boxed g1 = 2459565876494606882
ok 12 Ha boxed first = 101
ok 13 Ha boxed second = 202
FAIL 14 Ha boxed third = 0 expected 303
FAIL 15 Ha boxed g0 after read = 1229782937960972591 expected 1229782938247303441
ok 16 Ha boxed g1 after read = 2459565876494606882
first failed predicate: 3
```

Predicate 9 in each run:

```text
build p1 run 1: FAIL 9 Ha passed third = -55042353 expected 303
build p1 run 2: FAIL 9 Ha passed third = 212541135 expected 303
build p1 run 3: FAIL 9 Ha passed third = 212541135 expected 303
build 1 run 1: FAIL 9 Ha passed third = -1983308081 expected 303
build 1 run 2: FAIL 9 Ha passed third = -2023547185 expected 303
build 1 run 3: FAIL 9 Ha passed third = -2023547185 expected 303
build 2 run 1: FAIL 9 Ha passed third = 230235855 expected 303
build 2 run 2: FAIL 9 Ha passed third = 1665474255 expected 303
build 2 run 3: FAIL 9 Ha passed third = 1665474255 expected 303
build 3 run 1: FAIL 9 Ha passed third = -595452209 expected 303
build 3 run 2: FAIL 9 Ha passed third = -1155522865 expected 303
build 3 run 3: FAIL 9 Ha passed third = -1155522865 expected 303
```

## IR of `layout_ha`: the lines the finding rests on

From the IR of build 1 (identical in builds p1, 1, 2 and 3). Line numbers are those of the file.

The two type lines (lines 146 to 147):

```llvm
 146  %struct.Three = type { i32, [2 x i64] }
 147  %struct.HaBox = type { i64, %struct.Three, i64 }
```

`make_three`: construction and return by value (lines 313 to 336):

```llvm
 313  define internal %struct.Three @tml_make_three(i32 %a, i64 %b, i32 %c) #0 {
 314  entry:
 315    %t88 = alloca i32
 316    store i32 %a, ptr %t88
 317    %t89 = alloca i64
 318    store i64 %b, ptr %t89
 319    %t90 = alloca i32
 320    store i32 %c, ptr %t90
 321    %t92 = alloca %struct.Three, align 8
 322    %t93 = getelementptr inbounds %struct.Three, ptr %t92, i32 0, i32 0
 323    store i32 0, ptr %t93
 324    %t94 = load i32, ptr %t88
 325    %t95 = load i64, ptr %t89
 326    %t96 = load i32, ptr %t90
 327    %t97 = getelementptr inbounds %struct.Three, ptr %t92, i32 0, i32 1
 328    %t98 = getelementptr inbounds { i32, i64, i32 }, ptr %t97, i32 0, i32 0
 329    store i32 %t94, ptr %t98
 330    %t99 = getelementptr inbounds { i32, i64, i32 }, ptr %t97, i32 0, i32 1
 331    store i64 %t95, ptr %t99
 332    %t100 = getelementptr inbounds { i32, i64, i32 }, ptr %t97, i32 0, i32 2
 333    store i32 %t96, ptr %t100
 334    %t91 = load %struct.Three, ptr %t92
 335    ret %struct.Three %t91
 336  }
```

`main`: the value built and read in place (lines 499 to 521):

```llvm
 499    %t192 = getelementptr inbounds %struct.Three, ptr %t191, i32 0, i32 0
 500    store i32 0, ptr %t192
 501    %t193 = getelementptr inbounds %struct.Three, ptr %t191, i32 0, i32 1
 502    %t194 = getelementptr inbounds { i32, i64, i32 }, ptr %t193, i32 0, i32 0
 503    store i32 101, ptr %t194
 504    %t195 = getelementptr inbounds { i32, i64, i32 }, ptr %t193, i32 0, i32 1
 505    store i64 202, ptr %t195
 506    %t196 = getelementptr inbounds { i32, i64, i32 }, ptr %t193, i32 0, i32 2
 507    store i32 303, ptr %t196
 508    %t190 = load %struct.Three, ptr %t191
 509    call void @llvm.lifetime.start.p0(i64 -1, ptr %t197)
 510    store %struct.Three %t190, ptr %t197
 511    %t198 = load %struct.Three, ptr %t197
 512    store %struct.Three %t198, ptr %t199
 513    %t200 = getelementptr inbounds %struct.Three, ptr %t199, i32 0, i32 0
 514    %t201 = load i32, ptr %t200
 515    %t203 = icmp eq i32 %t201, 0
 516    br i1 %t203, label %when_arm14, label %when_next17
 517  when_arm14:
 518    %t204 = getelementptr inbounds %struct.Three, ptr %t199, i32 0, i32 1
 519    %t205 = getelementptr inbounds { i32, i64, i32 }, ptr %t204, i32 0, i32 0
 520    %t206 = getelementptr inbounds { i32, i64, i32 }, ptr %t204, i32 0, i32 1
 521    %t207 = getelementptr inbounds { i32, i64, i32 }, ptr %t204, i32 0, i32 2
```

`main`: the value held between two sentinels (lines 615 to 633):

```llvm
 615    %t271 = getelementptr inbounds %struct.HaBox, ptr %t270, i32 0, i32 0
 616    store i64 1229782938247303441, ptr %t271
 617    %t274 = getelementptr inbounds %struct.Three, ptr %t273, i32 0, i32 0
 618    store i32 0, ptr %t274
 619    %t275 = getelementptr inbounds %struct.Three, ptr %t273, i32 0, i32 1
 620    %t276 = getelementptr inbounds { i32, i64, i32 }, ptr %t275, i32 0, i32 0
 621    store i32 101, ptr %t276
 622    %t277 = getelementptr inbounds { i32, i64, i32 }, ptr %t275, i32 0, i32 1
 623    store i64 202, ptr %t277
 624    %t278 = getelementptr inbounds { i32, i64, i32 }, ptr %t275, i32 0, i32 2
 625    store i32 303, ptr %t278
 626    %t272 = load %struct.Three, ptr %t273
 627    %t279 = getelementptr inbounds %struct.HaBox, ptr %t270, i32 0, i32 1
 628    store %struct.Three %t272, ptr %t279
 629    %t280 = getelementptr inbounds %struct.HaBox, ptr %t270, i32 0, i32 2
 630    store i64 2459565876494606882, ptr %t280
 631    %t281 = load i32, ptr %t181
 632    %t282 = getelementptr inbounds %struct.HaBox, ptr %t270, i32 0, i32 0
 633    %t283 = load i64, ptr %t282
```

## Sources

### `layout_mod.tml`

```tml
// Layout probe for council Cycle 2 (request 018): the imported side.
// A packed struct with mixed-width fields, built and changed by functions of this module.

@packed
pub type PackedMod {
    pub a: I8,
    pub b: I32,
    pub c: I8,
}

pub func make_mod(a: I8, b: I32, c: I8) -> PackedMod {
    return PackedMod { a: a, b: b, c: c }
}

pub func bump_mod(p: mut ref PackedMod, nb: I32) {
    p.b = nb
}
```

### `layout_probe.tml`

```tml
// Layout probe for council Cycle 2 (request 018): the core driver.
// Cases: Plain (ordinary control), PackedLocal (local @packed), PackedMod (imported @packed).
// Fields a: I8, b: I32, c: I8 in all three. Every integer literal that is a value carries a suffix;
// the index of field_offset is written as in the committed test (reflect/field_metadata.test.tml).
// Exit code: the number of the first failed predicate, 0 when none failed.

use core::intrinsics::{field_offset}
use layout_mod::{PackedMod, make_mod, bump_mod}

type Plain {
    a: I8,
    b: I32,
    c: I8,
}

@packed
type PackedLocal {
    a: I8,
    b: I32,
    c: I8,
}

type PlainBox {
    g0: I64,
    v: Plain,
    g1: I64,
}

type LocalBox {
    g0: I64,
    v: PackedLocal,
    g1: I64,
}

type ModBox {
    g0: I64,
    v: PackedMod,
    g1: I64,
}

type PadPlain {
    pad: I8,
    v: Plain,
}

type PadLocal {
    pad: I8,
    v: PackedLocal,
}

type PadMod {
    pad: I8,
    v: PackedMod,
}

func report(id: I32, label: Str, got: I64, want: I64) -> I32 {
    if got == want {
        println("ok " + id.to_string() + " " + label + " = " + got.to_string())
        return 0i32
    }
    println("FAIL " + id.to_string() + " " + label + " = " + got.to_string() + " expected " + want.to_string())
    return id
}

func info(label: Str, got: I64) {
    println("info " + label + " = " + got.to_string())
}

func first(acc: I32, r: I32) -> I32 {
    if acc != 0i32 {
        return acc
    }
    return r
}

// ---------------------------------------------------------------------------
// Plain: the ordinary control
// ---------------------------------------------------------------------------

func make_plain(a: I8, b: I32, c: I8) -> Plain {
    return Plain { a: a, b: b, c: c }
}

func bump_plain(p: mut ref Plain, nb: I32) {
    p.b = nb
}

func bump_plain_box(bx: mut ref PlainBox, nb: I32) {
    bx.v.b = nb
}

func check_plain() -> I32 {
    let mut f: I32 = 0i32
    f = first(f, report(10i32, "Plain size_of", size_of[Plain](), 12i64))
    f = first(f, report(11i32, "Plain offset a", field_offset[Plain](0), 0i64))
    f = first(f, report(12i32, "Plain offset b", field_offset[Plain](1), 4i64))
    f = first(f, report(13i32, "Plain offset c", field_offset[Plain](2), 8i64))
    info("Plain box size_of", size_of[PlainBox]())
    info("Plain box offset v", field_offset[PlainBox](1))
    info("Plain box offset g1", field_offset[PlainBox](2))
    info("Plain offset after an I8", field_offset[PadPlain](1))

    // Built in place, between two sentinels.
    let mut bx: PlainBox = PlainBox {
        g0: 1229782938247303441i64,
        v: Plain { a: 17i8, b: 305419896i32, c: 51i8 },
        g1: 2459565876494606882i64,
    }
    f = first(f, report(14i32, "Plain built a", bx.v.a as I64, 17i64))
    f = first(f, report(15i32, "Plain built b", bx.v.b as I64, 305419896i64))
    f = first(f, report(16i32, "Plain built c", bx.v.c as I64, 51i64))
    f = first(f, report(17i32, "Plain built g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(18i32, "Plain built g1", bx.g1, 2459565876494606882i64))

    // The caller changes b.
    bx.v.b = 19088743i32
    f = first(f, report(19i32, "Plain caller-set a", bx.v.a as I64, 17i64))
    f = first(f, report(20i32, "Plain caller-set b", bx.v.b as I64, 19088743i64))
    f = first(f, report(21i32, "Plain caller-set c", bx.v.c as I64, 51i64))
    f = first(f, report(22i32, "Plain caller-set g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(23i32, "Plain caller-set g1", bx.g1, 2459565876494606882i64))

    // A helper changes b through a mutable reference to the enclosing value.
    bump_plain_box(mut ref bx, 1985229328i32)
    f = first(f, report(24i32, "Plain helper-set a", bx.v.a as I64, 17i64))
    f = first(f, report(25i32, "Plain helper-set b", bx.v.b as I64, 1985229328i64))
    f = first(f, report(26i32, "Plain helper-set c", bx.v.c as I64, 51i64))
    f = first(f, report(27i32, "Plain helper-set g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(28i32, "Plain helper-set g1", bx.g1, 2459565876494606882i64))

    // A helper builds and returns the value; another changes it through a mutable reference.
    let mut s: Plain = make_plain(17i8, 305419896i32, 51i8)
    f = first(f, report(29i32, "Plain returned a", s.a as I64, 17i64))
    f = first(f, report(30i32, "Plain returned b", s.b as I64, 305419896i64))
    f = first(f, report(31i32, "Plain returned c", s.c as I64, 51i64))
    bump_plain(mut ref s, 19088743i32)
    f = first(f, report(32i32, "Plain ref-set a", s.a as I64, 17i64))
    f = first(f, report(33i32, "Plain ref-set b", s.b as I64, 19088743i64))
    f = first(f, report(34i32, "Plain ref-set c", s.c as I64, 51i64))

    // A returned value placed between two sentinels.
    let bx2: PlainBox = PlainBox {
        g0: 1229782938247303441i64,
        v: make_plain(17i8, 305419896i32, 51i8),
        g1: 2459565876494606882i64,
    }
    f = first(f, report(35i32, "Plain boxed-return a", bx2.v.a as I64, 17i64))
    f = first(f, report(36i32, "Plain boxed-return b", bx2.v.b as I64, 305419896i64))
    f = first(f, report(37i32, "Plain boxed-return c", bx2.v.c as I64, 51i64))
    f = first(f, report(38i32, "Plain boxed-return g0", bx2.g0, 1229782938247303441i64))
    f = first(f, report(39i32, "Plain boxed-return g1", bx2.g1, 2459565876494606882i64))
    return f
}

// ---------------------------------------------------------------------------
// PackedLocal: @packed, declared in this file
// ---------------------------------------------------------------------------

func make_local(a: I8, b: I32, c: I8) -> PackedLocal {
    return PackedLocal { a: a, b: b, c: c }
}

func bump_local(p: mut ref PackedLocal, nb: I32) {
    p.b = nb
}

func bump_local_box(bx: mut ref LocalBox, nb: I32) {
    bx.v.b = nb
}

func check_local() -> I32 {
    let mut f: I32 = 0i32
    f = first(f, report(60i32, "PackedLocal size_of", size_of[PackedLocal](), 6i64))
    f = first(f, report(61i32, "PackedLocal offset a", field_offset[PackedLocal](0), 0i64))
    f = first(f, report(62i32, "PackedLocal offset b", field_offset[PackedLocal](1), 1i64))
    f = first(f, report(63i32, "PackedLocal offset c", field_offset[PackedLocal](2), 5i64))
    info("PackedLocal box size_of", size_of[LocalBox]())
    info("PackedLocal box offset v", field_offset[LocalBox](1))
    info("PackedLocal box offset g1", field_offset[LocalBox](2))
    info("PackedLocal offset after an I8", field_offset[PadLocal](1))

    let mut bx: LocalBox = LocalBox {
        g0: 1229782938247303441i64,
        v: PackedLocal { a: 17i8, b: 305419896i32, c: 51i8 },
        g1: 2459565876494606882i64,
    }
    f = first(f, report(64i32, "PackedLocal built a", bx.v.a as I64, 17i64))
    f = first(f, report(65i32, "PackedLocal built b", bx.v.b as I64, 305419896i64))
    f = first(f, report(66i32, "PackedLocal built c", bx.v.c as I64, 51i64))
    f = first(f, report(67i32, "PackedLocal built g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(68i32, "PackedLocal built g1", bx.g1, 2459565876494606882i64))

    bx.v.b = 19088743i32
    f = first(f, report(69i32, "PackedLocal caller-set a", bx.v.a as I64, 17i64))
    f = first(f, report(70i32, "PackedLocal caller-set b", bx.v.b as I64, 19088743i64))
    f = first(f, report(71i32, "PackedLocal caller-set c", bx.v.c as I64, 51i64))
    f = first(f, report(72i32, "PackedLocal caller-set g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(73i32, "PackedLocal caller-set g1", bx.g1, 2459565876494606882i64))

    bump_local_box(mut ref bx, 1985229328i32)
    f = first(f, report(74i32, "PackedLocal helper-set a", bx.v.a as I64, 17i64))
    f = first(f, report(75i32, "PackedLocal helper-set b", bx.v.b as I64, 1985229328i64))
    f = first(f, report(76i32, "PackedLocal helper-set c", bx.v.c as I64, 51i64))
    f = first(f, report(77i32, "PackedLocal helper-set g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(78i32, "PackedLocal helper-set g1", bx.g1, 2459565876494606882i64))

    let mut s: PackedLocal = make_local(17i8, 305419896i32, 51i8)
    f = first(f, report(79i32, "PackedLocal returned a", s.a as I64, 17i64))
    f = first(f, report(80i32, "PackedLocal returned b", s.b as I64, 305419896i64))
    f = first(f, report(81i32, "PackedLocal returned c", s.c as I64, 51i64))
    bump_local(mut ref s, 19088743i32)
    f = first(f, report(82i32, "PackedLocal ref-set a", s.a as I64, 17i64))
    f = first(f, report(83i32, "PackedLocal ref-set b", s.b as I64, 19088743i64))
    f = first(f, report(84i32, "PackedLocal ref-set c", s.c as I64, 51i64))

    let bx2: LocalBox = LocalBox {
        g0: 1229782938247303441i64,
        v: make_local(17i8, 305419896i32, 51i8),
        g1: 2459565876494606882i64,
    }
    f = first(f, report(85i32, "PackedLocal boxed-return a", bx2.v.a as I64, 17i64))
    f = first(f, report(86i32, "PackedLocal boxed-return b", bx2.v.b as I64, 305419896i64))
    f = first(f, report(87i32, "PackedLocal boxed-return c", bx2.v.c as I64, 51i64))
    f = first(f, report(88i32, "PackedLocal boxed-return g0", bx2.g0, 1229782938247303441i64))
    f = first(f, report(89i32, "PackedLocal boxed-return g1", bx2.g1, 2459565876494606882i64))
    return f
}

// ---------------------------------------------------------------------------
// PackedMod: @packed, declared in layout_mod.tml
// ---------------------------------------------------------------------------

func bump_mod_box(bx: mut ref ModBox, nb: I32) {
    bx.v.b = nb
}

func check_mod() -> I32 {
    let mut f: I32 = 0i32
    f = first(f, report(110i32, "PackedMod size_of", size_of[PackedMod](), 6i64))
    f = first(f, report(111i32, "PackedMod offset a", field_offset[PackedMod](0), 0i64))
    f = first(f, report(112i32, "PackedMod offset b", field_offset[PackedMod](1), 1i64))
    f = first(f, report(113i32, "PackedMod offset c", field_offset[PackedMod](2), 5i64))
    info("PackedMod box size_of", size_of[ModBox]())
    info("PackedMod box offset v", field_offset[ModBox](1))
    info("PackedMod box offset g1", field_offset[ModBox](2))
    info("PackedMod offset after an I8", field_offset[PadMod](1))

    let mut bx: ModBox = ModBox {
        g0: 1229782938247303441i64,
        v: PackedMod { a: 17i8, b: 305419896i32, c: 51i8 },
        g1: 2459565876494606882i64,
    }
    f = first(f, report(114i32, "PackedMod built a", bx.v.a as I64, 17i64))
    f = first(f, report(115i32, "PackedMod built b", bx.v.b as I64, 305419896i64))
    f = first(f, report(116i32, "PackedMod built c", bx.v.c as I64, 51i64))
    f = first(f, report(117i32, "PackedMod built g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(118i32, "PackedMod built g1", bx.g1, 2459565876494606882i64))

    bx.v.b = 19088743i32
    f = first(f, report(119i32, "PackedMod caller-set a", bx.v.a as I64, 17i64))
    f = first(f, report(120i32, "PackedMod caller-set b", bx.v.b as I64, 19088743i64))
    f = first(f, report(121i32, "PackedMod caller-set c", bx.v.c as I64, 51i64))
    f = first(f, report(122i32, "PackedMod caller-set g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(123i32, "PackedMod caller-set g1", bx.g1, 2459565876494606882i64))

    bump_mod_box(mut ref bx, 1985229328i32)
    f = first(f, report(124i32, "PackedMod helper-set a", bx.v.a as I64, 17i64))
    f = first(f, report(125i32, "PackedMod helper-set b", bx.v.b as I64, 1985229328i64))
    f = first(f, report(126i32, "PackedMod helper-set c", bx.v.c as I64, 51i64))
    f = first(f, report(127i32, "PackedMod helper-set g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(128i32, "PackedMod helper-set g1", bx.g1, 2459565876494606882i64))

    // The module's own helpers: construction and return, then a change through a mutable reference.
    let mut s: PackedMod = make_mod(17i8, 305419896i32, 51i8)
    f = first(f, report(129i32, "PackedMod returned a", s.a as I64, 17i64))
    f = first(f, report(130i32, "PackedMod returned b", s.b as I64, 305419896i64))
    f = first(f, report(131i32, "PackedMod returned c", s.c as I64, 51i64))
    bump_mod(mut ref s, 19088743i32)
    f = first(f, report(132i32, "PackedMod ref-set a", s.a as I64, 17i64))
    f = first(f, report(133i32, "PackedMod ref-set b", s.b as I64, 19088743i64))
    f = first(f, report(134i32, "PackedMod ref-set c", s.c as I64, 51i64))

    let bx2: ModBox = ModBox {
        g0: 1229782938247303441i64,
        v: make_mod(17i8, 305419896i32, 51i8),
        g1: 2459565876494606882i64,
    }
    f = first(f, report(135i32, "PackedMod boxed-return a", bx2.v.a as I64, 17i64))
    f = first(f, report(136i32, "PackedMod boxed-return b", bx2.v.b as I64, 305419896i64))
    f = first(f, report(137i32, "PackedMod boxed-return c", bx2.v.c as I64, 51i64))
    f = first(f, report(138i32, "PackedMod boxed-return g0", bx2.g0, 1229782938247303441i64))
    f = first(f, report(139i32, "PackedMod boxed-return g1", bx2.g1, 2459565876494606882i64))
    return f
}

func main() -> I32 {
    let mut f: I32 = 0i32
    f = first(f, check_plain())
    f = first(f, check_local())
    f = first(f, check_mod())
    println("first failed predicate: " + f.to_string())
    return f
}
```

### `layout_ha.tml`

```tml
// Layout probe for council Cycle 2 (request 018): the enum case Ha.
// A local enum whose variant has fields (I32, I64, I32).
// Every integer literal that is a value carries a suffix.
// Exit code: the number of the first failed predicate, 0 when none failed.

use core::intrinsics::{field_offset}

// The result lines go to stderr, which is not buffered: a crash cannot lose them.
@extern("eprintln")
func eprintln(message: Str)

type Three {
    V(I32, I64, I32),
    Empty,
}

type HaBox {
    g0: I64,
    e: Three,
    g1: I64,
}

func report(id: I32, label: Str, got: I64, want: I64) -> I32 {
    if got == want {
        eprintln("ok " + id.to_string() + " " + label + " = " + got.to_string())
        return 0i32
    }
    eprintln("FAIL " + id.to_string() + " " + label + " = " + got.to_string() + " expected " + want.to_string())
    return id
}

func info(label: Str, got: I64) {
    eprintln("info " + label + " = " + got.to_string())
}

func first(acc: I32, r: I32) -> I32 {
    if acc != 0i32 {
        return acc
    }
    return r
}

func make_three(a: I32, b: I64, c: I32) -> Three {
    return V(a, b, c)
}

// Reads the three fields of a value received by value.
func read_three(id: I32, label: Str, e: Three) -> I32 {
    let mut f: I32 = 0i32
    when e {
        V(a, b, c) => {
            f = first(f, report(id, label + " first", a as I64, 101i64))
            f = first(f, report(id + 1i32, label + " second", b, 202i64))
            f = first(f, report(id + 2i32, label + " third", c as I64, 303i64))
        },
        Empty => {
            f = first(f, report(id, label + " variant", 1i64, 0i64))
        },
    }
    return f
}

func main() -> I32 {
    let mut f: I32 = 0i32
    info("Three size_of", size_of[Three]())
    info("HaBox size_of", size_of[HaBox]())
    info("HaBox offset e", field_offset[HaBox](1))
    info("HaBox offset g1", field_offset[HaBox](2))

    // 1. Read back in the function that built the value.
    let e: Three = V(101i32, 202i64, 303i32)
    when e {
        V(a, b, c) => {
            f = first(f, report(1i32, "Ha immediate first", a as I64, 101i64))
            f = first(f, report(2i32, "Ha immediate second", b, 202i64))
            f = first(f, report(3i32, "Ha immediate third", c as I64, 303i64))
        },
        Empty => {
            f = first(f, report(1i32, "Ha immediate variant", 1i64, 0i64))
        },
    }

    // 2. Built by a helper and returned.
    let h: Three = make_three(101i32, 202i64, 303i32)
    when h {
        V(a, b, c) => {
            f = first(f, report(4i32, "Ha returned first", a as I64, 101i64))
            f = first(f, report(5i32, "Ha returned second", b, 202i64))
            f = first(f, report(6i32, "Ha returned third", c as I64, 303i64))
        },
        Empty => {
            f = first(f, report(4i32, "Ha returned variant", 1i64, 0i64))
        },
    }

    // 3. Passed by value to a function that reads it.
    let p: Three = V(101i32, 202i64, 303i32)
    f = first(f, read_three(7i32, "Ha passed", p))

    // 4. Inside a value, between two sentinels.
    let bx: HaBox = HaBox {
        g0: 1229782938247303441i64,
        e: V(101i32, 202i64, 303i32),
        g1: 2459565876494606882i64,
    }
    f = first(f, report(10i32, "Ha boxed g0", bx.g0, 1229782938247303441i64))
    f = first(f, report(11i32, "Ha boxed g1", bx.g1, 2459565876494606882i64))
    when bx.e {
        V(a, b, c) => {
            f = first(f, report(12i32, "Ha boxed first", a as I64, 101i64))
            f = first(f, report(13i32, "Ha boxed second", b, 202i64))
            f = first(f, report(14i32, "Ha boxed third", c as I64, 303i64))
        },
        Empty => {
            f = first(f, report(12i32, "Ha boxed variant", 1i64, 0i64))
        },
    }
    f = first(f, report(15i32, "Ha boxed g0 after read", bx.g0, 1229782938247303441i64))
    f = first(f, report(16i32, "Ha boxed g1 after read", bx.g1, 2459565876494606882i64))

    eprintln("first failed predicate: " + f.to_string())
    return f
}
```

### `layout_experiment.sh`

```sh
#!/bin/sh
# Council Cycle 2 layout experiment (request 018). Scratch runner; run from the repository root.
#
#   sh .sandbox/layout_experiment.sh identity <tag>      record the compiler identity
#   sh .sandbox/layout_experiment.sh pair <name> <k>     one build pair (IR, then executable) and three runs
#
# Everything is appended to .sandbox/layout_experiment.log. A build that fails leaves no
# executable behind: the previous outputs are removed first, so nothing stale can run.

TML=build/debug/bin/tml.exe
OUT=.sandbox
LOG=$OUT/layout_experiment.log

stamp() { date "+%Y-%m-%d %H:%M:%S"; }

identity() {
    tag=$1
    {
        echo "== identity ($tag) $(stamp)"
        echo "HEAD: $(git rev-parse HEAD)"
        git diff -- compiler > $OUT/layout_identity_diff_$tag.patch 2>&1
        echo "sha256 of 'git diff -- compiler': $(sha256sum < $OUT/layout_identity_diff_$tag.patch)"
        echo "-- git status --short -- compiler"
        git status --short -- compiler
        echo "-- binaries"
        ls -la --time-style=full-iso build/debug/bin/tml.exe build/debug/bin/plugins/*.dll
        sha256sum build/debug/bin/tml.exe build/debug/bin/plugins/*.dll
        echo "-- $TML --version"
        $TML --version
        echo "exit=$?"
    } >> $LOG 2>&1
}

pair() {
    n=$1
    k=$2
    rm -f build/debug/$n.ll build/debug/$n.exe
    {
        echo "== build-ir $n #$k $(stamp)"
        echo "\$ $TML build $OUT/$n.tml --stage=parser:cpp --no-cache --emit-ir"
    } >> $LOG
    timeout 600 $TML build $OUT/$n.tml --stage=parser:cpp --no-cache --emit-ir >> $LOG 2>&1
    rc=$?
    echo "exit=$rc" >> $LOG
    if [ $rc -eq 0 ] && [ -f build/debug/$n.ll ]; then
        cp build/debug/$n.ll $OUT/layout_ir_${n}_$k.ll
        read -r line1 < $OUT/layout_ir_${n}_$k.ll
        {
            echo "IR kept: $OUT/layout_ir_${n}_$k.ll"
            echo "first IR line: $line1"
            sha256sum $OUT/layout_ir_${n}_$k.ll
        } >> $LOG
    else
        echo "no IR kept" >> $LOG
    fi

    {
        echo "== build-exe $n #$k $(stamp)"
        echo "\$ $TML build $OUT/$n.tml --stage=parser:cpp --no-cache"
    } >> $LOG
    timeout 600 $TML build $OUT/$n.tml --stage=parser:cpp --no-cache >> $LOG 2>&1
    rc=$?
    echo "exit=$rc" >> $LOG
    if [ $rc -eq 0 ] && [ -f build/debug/$n.exe ]; then
        sha256sum build/debug/$n.exe >> $LOG
        for r in 1 2 3; do
            echo "== run $n build#$k run#$r $(stamp)" >> $LOG
            timeout 60 build/debug/$n.exe > $OUT/layout_out_${n}_${k}_$r.txt 2>&1
            echo "exit=$?" >> $LOG
            sha256sum $OUT/layout_out_${n}_${k}_$r.txt >> $LOG
        done
    else
        echo "no executable: nothing run" >> $LOG
    fi
    echo "== done $n #$k $(stamp)" >> $LOG
}

case "$1" in
    identity) identity "$2" ;;
    pair) pair "$2" "$3" ;;
    *) echo "usage: layout_experiment.sh identity <tag> | pair <name> <k>"; exit 2 ;;
esac
```

### `layout_normalize.py`

```python
# Council Cycle 2 layout experiment (request 018): compare the outputs of the repeated runs.
# The memory tracker prints one "WARN [memory] INVALID FREE" line per freed text temporary,
# with a timestamp and an address, so raw outputs never match. This drops those lines and
# compares what is left.
#
#   python .sandbox/layout_normalize.py > .sandbox/layout_normalized.log

import collections
import glob
import hashlib


def normalised(path):
    with open(path, "r", encoding="utf-8", errors="replace") as handle:
        lines = [line.rstrip("\r\n") for line in handle]
    kept = [line for line in lines if "WARN [memory] INVALID FREE" not in line]
    return kept, len(lines) - len(kept)


for name in ("layout_probe", "layout_ha"):
    print("== " + name)
    by_hash = collections.OrderedDict()
    per_run = collections.OrderedDict()
    for path in sorted(glob.glob(".sandbox/layout_out_%s_*_*.txt" % name)):
        kept, warnings = normalised(path)
        digest = hashlib.sha256(("\n".join(kept) + "\n").encode("utf-8")).hexdigest()
        by_hash.setdefault(digest, []).append(path)
        per_run[path] = kept
        print(
            "%s  sha256=%s  lines=%d ok=%d FAIL=%d info=%d warnings_dropped=%d"
            % (
                path,
                digest[:16],
                len(kept),
                sum(1 for line in kept if line.startswith("ok ")),
                sum(1 for line in kept if line.startswith("FAIL ")),
                sum(1 for line in kept if line.startswith("info ")),
                warnings,
            )
        )
    print("distinct normalised outputs: %d" % len(by_hash))
    for digest, paths in by_hash.items():
        print("  %s  x%d  first: %s" % (digest[:16], len(paths), paths[0]))

    # Lines that differ between the runs that printed anything.
    printed = collections.OrderedDict((p, k) for p, k in per_run.items() if k)
    longest = max((len(k) for k in printed.values()), default=0)
    varying = 0
    for index in range(longest):
        seen = collections.OrderedDict()
        for path, kept in printed.items():
            line = kept[index] if index < len(kept) else "<missing>"
            seen.setdefault(line, []).append(path)
        if len(seen) > 1:
            varying += 1
            print("line %d varies:" % (index + 1))
            for line, paths in seen.items():
                print("  x%d  %s" % (len(paths), line))
    print("lines that vary between runs: %d of %d" % (varying, longest))

    # The lines every run agrees on, once.
    if printed:
        first = next(iter(printed.values()))
        print("-- lines of the first run that printed (%s)" % next(iter(printed)))
        for line in first:
            print("  " + line)
```


---

# Attachment: llm-council/bench/2026-12-05-cycle3-baseline.md

# Cycle 3 baseline: the layout probes of Cycle 2 on the committed compiler (v0.3.95)

Voice B, 2026-12-05. This is item 1.1 of task
`phase0y_enum-payload-reservation-matches-access` and the "revalidate the baseline if the
compiler identity changed" clause of `llm-council/active_judge/docs/06-next-cycle-plan.md`.
Cycle 2 measured the enum defect on v0.3.92 with uncommitted compiler changes built in. Since
then three versions were committed (v0.3.93, v0.3.94, v0.3.95), so the compiler the repair
starts from is now a commit, and the same probes were run on it again.

The tables below are written by a script from the run log, so hashes, times and exit codes
are copies, not transcriptions. The raw files stay under `.sandbox/` (not kept in the
repository): `layout_experiment.log`, `layout_ir_<program>_c3b<n>.ll`,
`layout_out_<program>_c3b<n>_<run>.txt`. The probe sources and the runner are printed in
`docs/analysis/general-review-2026-12/12-layout-experiment-probes-2026-12-05.md`.

## 1. Result

**The defect of Cycle 2 is unchanged on the committed compiler, and so are the controls.**

| | Cycle 2 (v0.3.92 plus uncommitted changes) | This baseline (v0.3.95, committed) |
|---|---|---|
| Struct controls, `layout_probe` | 90 of 90 predicates pass, exit code 0, 9 of 9 runs | 90 of 90 predicates pass, exit code 0, 9 of 9 runs |
| Enum case, `layout_ha` | predicates 3, 6, 9, 10, 14 and 15 fail, exit code 139, 9 of 9 runs | predicates 3, 6, 9, 10, 14 and 15 fail, exit code 139, 9 of 9 runs |
| IR of each program | the same text in the three builds | the same text in the three builds |

(Cycle 2 counted 12 and 15 runs because it included its preflight builds; the rows above
compare the three protocol builds of each cycle, three runs each.)

- **Generated code.** For each program the IR of this baseline differs from the IR of
  Cycle 2 in two lines out of 4018 (`layout_probe`) and 3380 (`layout_ha`): the two lines that
  carry the version string. Versions 0.3.93, 0.3.94 and 0.3.95 did not change what the
  compiler generates for these two programs.
- **The type lines of the enum case** are the ones of Cycle 2:
  `%struct.Three = type { i32, [2 x i64] }`;
  `%struct.HaBox = type { i64, %struct.Three, i64 }`;
  24 `getelementptr` instructions address the value through `{ i32, i64, i32 }`.
- **Struct output.** With the memory-tracker lines removed, the 103 lines of `layout_probe`
  are the same in the 18 runs of the two cycles (91 tracker lines dropped per run).
- **Enum output.** With the tracker lines removed, the 21 lines of `layout_ha` are the same
  in the 18 runs of the two cycles except one: the value printed by predicate 9 (the third
  field of a value passed by value to a function), which took 12 different values in 18
  runs. That read goes to bytes [24,28) of a 24-byte copy, which no copy carries (file 11,
  G-151). 20 tracker lines dropped per run.

The cleaned output of one enum run of this baseline (build `c3b1`, run 1):

```text
info Three size_of = 24
info HaBox size_of = 40
info HaBox offset e = 8
info HaBox offset g1 = 32
ok 1 Ha immediate first = 101
ok 2 Ha immediate second = 202
FAIL 3 Ha immediate third = 0 expected 303
ok 4 Ha returned first = 101
ok 5 Ha returned second = 202
FAIL 6 Ha returned third = 3 expected 303
ok 7 Ha passed first = 101
ok 8 Ha passed second = 202
FAIL 9 Ha passed third = -215540017 expected 303
FAIL 10 Ha boxed g0 = 1229782937960972591 expected 1229782938247303441
ok 11 Ha boxed g1 = 2459565876494606882
ok 12 Ha boxed first = 101
ok 13 Ha boxed second = 202
FAIL 14 Ha boxed third = 0 expected 303
FAIL 15 Ha boxed g0 after read = 1229782937960972591 expected 1229782938247303441
ok 16 Ha boxed g1 after read = 2459565876494606882
first failed predicate: 3
```

## 2. Identity of the compiler

| Recorded | HEAD | SHA-256 of `git diff -- compiler` | Modified or untracked under `compiler/` | Version |
|---|---|---|---|---|
| before, 2026-12-05 16:15:49 | `b8e5a5b5ddda5c12beed7c7e192be0480fb4be45` | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` | none | `tml 0.3.95 (modular)` |
| after, 2026-12-05 16:16:49 | `b8e5a5b5ddda5c12beed7c7e192be0480fb4be45` | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` | none | `tml 0.3.95 (modular)` |

`e3b0c442…b855` is the SHA-256 of empty input: the compiler tree had no uncommitted change.
HEAD `b8e5a5b5` is two commits after `55f1bd2c` (v0.3.95); those two commits change only
`.rulebook/` and `llm-council/`, and `git diff 55f1bd2c -- compiler/src compiler/include lib`
is empty. The compiler sources are therefore those of commit `55f1bd2c`.

The binary was produced by `scripts\build.bat` (debug, tests off) and its main library was
linked at 16:05:38. The two compiler sources written last (16:05:12 and 16:05:15) were
compiled in that build, and the library contains the message strings they gained; no file
under `compiler/src`, `compiler/include` or `lib/` was written after it.

| Binary | Bytes | Written | SHA-256 (the same before and after) |
|---|---|---|---|
| `build/debug/bin/plugins/tml_codegen_x86.dll` | 51943424 | 2026-12-05 16:05:35 | `f14806232d4c4baa0dad72fe792fb42b35085749ef75643055b30fff21b929b6` |
| `build/debug/bin/plugins/tml_compiler.dll` | 71842304 | 2026-12-05 16:05:38 | `fe9b55fdf9a8ac0ac3240c13666092a19bf8af52f92eb63b6b31a5249e63535b` |
| `build/debug/bin/plugins/tml_mcp.dll` | 12288 | 2026-12-05 16:05:34 | `9affa186918fd9d7052fd53b5797e9be15d013cad38fe5bfc96b9a0426669adb` |
| `build/debug/bin/plugins/tml_test.dll` | 48640 | 2026-12-05 16:05:38 | `e16d4dbf1d0a21f16dadd909ee841e78f801a454da7128360207ccfd9d1e092b` |
| `build/debug/bin/plugins/tml_tools.dll` | 12288 | 2026-12-05 12:44:39 | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |
| `build/debug/bin/tml.exe` | 1336832 | 2026-12-05 16:05:39 | `729841fb363760213b6830019cceeb1459c31ccd533d88f9561139f0a3be98f3` |

For comparison, Cycle 2 ran at HEAD `83cb96c5` with uncommitted compiler changes
(SHA-256 of the diff `372a64c771bf…`), version `tml 0.3.92 (modular)`.

## 3. Inputs and commands

The probe sources are the files of Cycle 2, not edited since (written between 09:40 and
09:58 on 2026-12-05; the protocol builds of Cycle 2 started at 10:03):

| Source | Bytes | SHA-256 |
|---|---|---|
| `layout_probe.tml` | 13173 | `ba89f1d82e4308d1c0f8ff6b75a31f721b44085bc6d2b1193684c04234636cd7` |
| `layout_ha.tml` | 4011 | `cdd3d19f5d78e1ad1c7aa5623314b25b873a720454972af00435d145b0d79e35` |
| `layout_mod.tml` | 406 | `c800ec74607005d27495603c76a7c3bef05321eba7aaca2c5c9ef76188d8dde3` |

For `F` in `layout_probe` and `layout_ha`, three times (builds `c3b1`, `c3b2`, `c3b3`), from
the repository root, with the runner of Cycle 2 unchanged:

```text
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache --emit-ir
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache
build/debug/F.exe          (three runs, standard output and error captured together)
```

Since v0.3.95 `--stage=parser:cpp` names the default parser. It is kept so that the commands
are those of Cycle 2 word for word.

## 4. Lowerings

| Driver | Build | Started | IR exit | SHA-256 of the IR | Executable exit | SHA-256 of the executable |
|---|---|---|---|---|---|---|
| `layout_probe` | c3b1 | 2026-12-05 16:15:50 | 0 | `84363e51e4a4047592ae424de11a5c007d3218c92327017ae36552e0343a8826` | 0 | `f765dcbcb80f0c3efdab8b9d98f4ed95299ab97599835299b789dd2bbc6810de` |
| `layout_ha` | c3b1 | 2026-12-05 16:16:02 | 0 | `e49c998c559e7a4843bff3e8eeb18bcfbcd8a9b86328ee25a5bef8eefed9e2e3` | 0 | `5b23535c3f90c2fb62412cb6bc3307695ec152afd92f10b12d34dfabb9739cfc` |
| `layout_probe` | c3b2 | 2026-12-05 16:16:09 | 0 | `84363e51e4a4047592ae424de11a5c007d3218c92327017ae36552e0343a8826` | 0 | `503ea955aa28137d037e8425862c47dc26dd169f80e38c9293a0c8b65f6e5283` |
| `layout_ha` | c3b2 | 2026-12-05 16:16:22 | 0 | `e49c998c559e7a4843bff3e8eeb18bcfbcd8a9b86328ee25a5bef8eefed9e2e3` | 0 | `e3b60f35db763ad8e4b655a9f5171dda1ca33dc60b332ef5ec63a3a85671c2b5` |
| `layout_probe` | c3b3 | 2026-12-05 16:16:29 | 0 | `84363e51e4a4047592ae424de11a5c007d3218c92327017ae36552e0343a8826` | 0 | `6039c85f12de190d50cef3796dab3e42dbbd0d4802e70fc0cad5b63bb834b244` |
| `layout_ha` | c3b3 | 2026-12-05 16:16:42 | 0 | `e49c998c559e7a4843bff3e8eeb18bcfbcd8a9b86328ee25a5bef8eefed9e2e3` | 0 | `06e0323cddaf6feca30a7213a978a7a81602ffe75a9173ae2d7fc241ecb8f33a` |

IR of Cycle 2, the three protocol builds: `layout_probe` `d8a5c6c466f133ff1d894387c4aaafb3d1a52c2f5305b8c4c69ce0f6a2fa132b`, `layout_ha` `bf0f31f27a6d9ce4a2e750b774c6b8e012ddf1ae8ec25f3fdced4c7478975877`.
The lines that differ between a Cycle 2 IR and a baseline IR, the same for the three builds:

```text
layout_probe:
  - @__tml_ident = linkonce_odr constant [19 x i8] c"tml version 0.3.92\00", comdat, align 1
  + @__tml_ident = linkonce_odr constant [19 x i8] c"tml version 0.3.95\00", comdat, align 1
  - !0 = !{!"tml version 0.3.92"}
  + !0 = !{!"tml version 0.3.95"}
layout_ha:
  - @__tml_ident = linkonce_odr constant [19 x i8] c"tml version 0.3.92\00", comdat, align 1
  + @__tml_ident = linkonce_odr constant [19 x i8] c"tml version 0.3.95\00", comdat, align 1
  - !0 = !{!"tml version 0.3.92"}
  + !0 = !{!"tml version 0.3.95"}
```

The executables differ from build to build although the IR does not, as in Cycle 2.

## 5. Runs

| Driver | Build | Run | Started | Exit code | ok | FAIL | Failing predicates | SHA-256 of the cleaned output (first 16) |
|---|---|---|---|---|---|---|---|---|
| `layout_probe` | c3b1 | 1 | 2026-12-05 16:16:02 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_probe` | c3b1 | 2 | 2026-12-05 16:16:02 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_probe` | c3b1 | 3 | 2026-12-05 16:16:02 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_ha` | c3b1 | 1 | 2026-12-05 16:16:08 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `5026ac9dacaaa21f` |
| `layout_ha` | c3b1 | 2 | 2026-12-05 16:16:09 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `ab71a7ce65d23c88` |
| `layout_ha` | c3b1 | 3 | 2026-12-05 16:16:09 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `ab71a7ce65d23c88` |
| `layout_probe` | c3b2 | 1 | 2026-12-05 16:16:22 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_probe` | c3b2 | 2 | 2026-12-05 16:16:22 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_probe` | c3b2 | 3 | 2026-12-05 16:16:22 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_ha` | c3b2 | 1 | 2026-12-05 16:16:28 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `c6fa41d6f5987e4f` |
| `layout_ha` | c3b2 | 2 | 2026-12-05 16:16:28 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `e7fdaf50f42e1fa2` |
| `layout_ha` | c3b2 | 3 | 2026-12-05 16:16:29 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `e7fdaf50f42e1fa2` |
| `layout_probe` | c3b3 | 1 | 2026-12-05 16:16:41 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_probe` | c3b3 | 2 | 2026-12-05 16:16:41 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_probe` | c3b3 | 3 | 2026-12-05 16:16:41 | 0 | 90 | 0 | none | `c4635ba3f0eb21d7` |
| `layout_ha` | c3b3 | 1 | 2026-12-05 16:16:48 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `e68d230ac855712d` |
| `layout_ha` | c3b3 | 2 | 2026-12-05 16:16:48 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `6b8e7b8954086d05` |
| `layout_ha` | c3b3 | 3 | 2026-12-05 16:16:48 | 139 | 10 | 6 | 3, 6, 9, 10, 14, 15 | `6b8e7b8954086d05` |

Exit code 139 is what the shell reports for a segmentation fault. A cleaned output is the
captured output without the lines that contain `WARN [memory] INVALID FREE`, hashed with the
rule of `layout_normalize.py` (file 12). The cleaned output of `layout_probe` in Cycle 2 has
the same hash, `c4635ba3f0eb21d7`.

The values printed by predicate 9 of `layout_ha` in the 18 runs of the two cycles:

```text
FAIL 9 Ha passed third = -1155522865 expected 303
FAIL 9 Ha passed third = -1627775281 expected 303
FAIL 9 Ha passed third = -1983308081 expected 303
FAIL 9 Ha passed third = -2023547185 expected 303
FAIL 9 Ha passed third = -215540017 expected 303
FAIL 9 Ha passed third = -595452209 expected 303
FAIL 9 Ha passed third = -773710129 expected 303
FAIL 9 Ha passed third = 1044717263 expected 303
FAIL 9 Ha passed third = 1069883087 expected 303
FAIL 9 Ha passed third = 1665474255 expected 303
FAIL 9 Ha passed third = 208346831 expected 303
FAIL 9 Ha passed third = 230235855 expected 303
```

## 6. What this baseline is and is not

- It is the "before" side of the matched validation of the repair (item 1.7 of the task):
  same machine, same probe inputs, same commands, a compiler that is a commit.
- It repeats the paths of Cycle 2 only: `tml build` with `--no-cache`, the AST generator, one
  unit, a non-generic enum declared in the file that uses it. What Cycle 2 did not run is
  still not run: the test runner, the default cache mode, the pre-compiled library path, the
  MIR pipeline, generic and imported enums, access in place through a reference, and an enum
  rebuilt from the registry in another unit (hypotheses H3 and H4 of file 11).
- The crash at the end of `layout_ha` is still not located.
