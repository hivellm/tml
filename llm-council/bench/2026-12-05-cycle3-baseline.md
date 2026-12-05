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
