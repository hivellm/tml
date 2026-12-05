# Cycle 3, the added baseline: six more enum shapes on the committed compiler (v0.3.95)

Voice B, 2026-12-05. This is the experiment of request 025 of the judge in Cycle 3 (task
`phase0y_enum-payload-reservation-matches-access`): the "before" side for the enum shapes
that the probes of Cycle 2 did not cover, measured on the compiler the repair will start
from. During it nothing in the compiler was changed or rebuilt, nothing was added to the
test suite and nothing was committed. The baseline of the two original probes on the same
binaries is `2026-12-05-cycle3-baseline.md`, next to this file.

The tables are written by a script from the run log, the captured outputs, the kept IR and
the reports of the IR reader, so hashes, times, exit codes, byte ranges and IR line numbers
are copies, not transcriptions. The raw files stay under `.sandbox/` (not kept in the
repository): `layout_experiment.log`, `layout_ir_<driver>_<build>.ll`,
`layout_out_<driver>_<build>_<run>.txt`, `c3_extents_<hb|hg|he>.txt`, the driver sources,
their generator `c3_gen_drivers.py` and the IR reader `c3_ir_extents.py`.

## 1. Result

**Every control passes and every affected shape loses exactly the fields that the IR
addresses outside the reserved payload, in 9 of 9 runs of each driver. No driver crashes.**

| Driver | Predicates | Pass | Fail | Exit code | Runs | Controls | Affected shapes |
|---|---|---|---|---|---|---|---|
| `layout_hb` | 118 | 84 | 34 | 21 | 9 of 9 | Ctl 1 to 18; Sd X2 76 to 93: all pass | Sa: 9 of 25 fail; Sb: 16 of 32 fail; Sd Y3: 9 of 25 fail |
| `layout_hg` | 43 | 34 | 9 | 21 | 9 of 9 | Gc 1 to 18: all pass | Gt: 9 of 25 fail |
| `layout_he` | 18 | 11 | 7 | 3 | 9 of 9 | none in this driver | He tuple: 3 of 8 fail; He small: 4 of 10 fail |

The exit code of a driver is the number of its first failed predicate, so 21, 21 and 3 are
ordinary exits, not crashes. (The enum probe of Cycle 2, `layout_ha`, ends with a
segmentation fault on the same binaries; none of the three drivers reproduces that.)

- **Allocation against access.** The IR holds 63 loads and stores that end outside the
  object they address (44 in `layout_hb`, 11 in `layout_hg`, 8 in `layout_he`),
  every one of them on an affected shape and none on a control (section 6.2).
- **Copies.** Every whole-value copy of an enum in these programs is a `load` and a `store`
  of the named type: 24 bytes, 8 for `Small`. No `llvm.memcpy` touches an enum object. The
  bytes of the fields that lie outside are therefore in no copy (section 6.3).
- **Reads through a reference.** A match through a reference loads the whole value and
  stores it into a slot of the reader before any field is read, and a constructor writes
  into a temporary that is then copied whole into the local. No stage of these drivers
  reads a field of the storage the constructor wrote: a "read through a reference before a
  copy" does not exist at IR level for these source forms (section 6.4).
- **Sentinels.** The sentinel after the enum is intact in every boxed case and run. The
  sentinel before it is overwritten in every boxed affected case and run, with the same
  value in the 9 runs; the replaced bytes equal the values of the fields that the
  constructor stored outside its temporary (section 7).
- **Run-to-run.** The set of failing predicates is the same in the 9 runs of each driver.
  The values printed by some failing predicates differ between runs (section 5).
- **One deviation.** The first version of `layout_hb` and `layout_hg` was refused by
  `tml build` after `tml check` had accepted it; a second version ran (section 3.4).

## 2. Identity of the compiler

| Recorded | HEAD | SHA-256 of `git diff -- compiler` | Modified or untracked under `compiler/` | Version |
|---|---|---|---|---|
| before, 2026-12-05 17:18:42 | `9f5b4a465faaa2eb04b850c674a7f2758fa15b77` | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` | none | `tml 0.3.95 (modular)` |
| after the first batch, 2026-12-05 17:20:14 | `9f5b4a465faaa2eb04b850c674a7f2758fa15b77` | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` | none | `tml 0.3.95 (modular)` |
| after the second batch, 2026-12-05 17:22:46 | `9f5b4a465faaa2eb04b850c674a7f2758fa15b77` | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` | none | `tml 0.3.95 (modular)` |

`e3b0c442…b855` is the SHA-256 of empty input: the compiler tree had no uncommitted change.
HEAD `9f5b4a46` is three commits after `55f1bd2c` (v0.3.95); those commits change only
`.rulebook/` and `llm-council/`, and
`git diff --stat 55f1bd2c -- compiler/src compiler/include compiler/runtime lib` is empty.
No `tml.exe` or `tml_tests.exe` process was running when the run started.

| Binary | Bytes | Written | SHA-256 (the same in the three records above) |
|---|---|---|---|
| `build/debug/bin/plugins/tml_codegen_x86.dll` | 51943424 | 2026-12-05 16:05:35 | `f14806232d4c4baa0dad72fe792fb42b35085749ef75643055b30fff21b929b6` |
| `build/debug/bin/plugins/tml_compiler.dll` | 71842304 | 2026-12-05 16:05:38 | `fe9b55fdf9a8ac0ac3240c13666092a19bf8af52f92eb63b6b31a5249e63535b` |
| `build/debug/bin/plugins/tml_mcp.dll` | 12288 | 2026-12-05 16:05:34 | `9affa186918fd9d7052fd53b5797e9be15d013cad38fe5bfc96b9a0426669adb` |
| `build/debug/bin/plugins/tml_test.dll` | 48640 | 2026-12-05 16:05:38 | `e16d4dbf1d0a21f16dadd909ee841e78f801a454da7128360207ccfd9d1e092b` |
| `build/debug/bin/plugins/tml_tools.dll` | 12288 | 2026-12-05 12:44:39 | `3387709a4095801dc4116c29ac4d23a8cc4905bd5587485cbf1cb94afdaa32dc` |
| `build/debug/bin/tml.exe` | 1336832 | 2026-12-05 16:05:39 | `729841fb363760213b6830019cceeb1459c31ccd533d88f9561139f0a3be98f3` |

These are the binaries of the Cycle 3 baseline of the original probes, recorded at
2026-12-05 16:15:49: the six hashes are equal.

## 3. Inputs and commands

### 3.1 Sources

| Source | Bytes | SHA-256 | Role |
|---|---|---|---|
| `layout_hb_v1.tml` | 22862 | `694baba4ec81336f676d95aed0a9647c9cad1f281a558549f6ded311de94ce39` | first version, refused by `tml build` (kept) |
| `layout_hg_v1.tml` | 9552 | `0d115964828d77d3cb4b2da4fa40505bd5eead0dca5c057bcd1540a5c790f2d6` | first version, refused by `tml build` (kept) |
| `layout_hb.tml` | 23730 | `5150bc1418567e185483e4ba29640ad478743bd1bfed6290e0979d8cda7e3c0c` | second version, the one that ran |
| `layout_hg.tml` | 9919 | `f132bbd3819ebcb9b61a816c6ee2bfd4bd91b068e29412ebf94839a5d0b9cfd3` | second version, the one that ran |
| `layout_he.tml` | 4441 | `2db89b119ebfd061da3438cc61cf4af50907d7fd3a27135686814e1328eb6070` | written at 16:31 for part 5 of the predictions, not edited since |
| `layout_probe.tml` | 13173 | `ba89f1d82e4308d1c0f8ff6b75a31f721b44085bc6d2b1193684c04234636cd7` | struct controls of Cycle 2, not edited, not run here |
| `layout_ha.tml` | 4011 | `cdd3d19f5d78e1ad1c7aa5623314b25b873a720454972af00435d145b0d79e35` | enum probe of Cycle 2, not edited, not run here |
| `layout_mod.tml` | 406 | `c800ec74607005d27495603c76a7c3bef05321eba7aaca2c5c9ef76188d8dde3` | module of Cycle 2, not edited, not run here |

The three sources of Cycle 2 have the hashes recorded in `2026-12-05-cycle3-baseline.md`.

### 3.2 Shapes

Every enum has a second, empty variant. Every literal is typed (`11i8`, `20000000002i64`,
`3003i16`, `404i32`, ...), so the types of the constructor arguments are the declared field
types. Each enum is also held in a box `{ g0: I64, e: <enum>, g1: I64 }` with the sentinels
1229782938247303441 before it and 2459565876494606882 after it.

| Driver | Label in the output | Declaration | Predicates | Role |
|---|---|---|---|---|
| `layout_hb` | Ctl | `HbCtl { C2(I32, I64), NoCtl }` | 1 to 18 | control |
| `layout_hb` | Sa | `HbSa { A3(I8, I64, I8), NoSa }` | 19 to 43 | affected |
| `layout_hb` | Sb | `HbSb { B4(I8, I64, I16, I32), NoSb }` | 44 to 75 | affected |
| `layout_hb` | Sd X2 | `HbSd { X2(I64, I64), Y3(I8, I64, I8), NoSd }`, variant `X2` | 76 to 93 | control |
| `layout_hb` | Sd Y3 | the same enum, variant `Y3` | 94 to 118 | affected |
| `layout_hg` | Gc | `HgGc[T] { HV(I32, T), NoGc }` as `HgGc[I64]` | 1 to 18 | control |
| `layout_hg` | Gt | `HgGt[T] { GV(I32, T, I32), NoGt }` as `HgGt[I64]` | 19 to 43 | affected |
| `layout_he` | He tuple | `Wrap { T((I32, I64, I32)), NoWrap }`, one field that is a tuple | 1 to 8 | affected |
| `layout_he` | He small | `Small { S(I8, I16, I8), NoSmall }` | 9 to 18 | affected |

### 3.3 Stages

`layout_hb` and `layout_hg`, for each variant, all inside `main`, controls first:

1. **immediate**: built and matched in `main`;
2. **returned**: built in a helper and returned by value;
3. **passed**: built in `main` and passed by value to a helper that matches it;
4. **boxed**: built as the field of the box; the two sentinels are read; the fields are
   read through a reference to the boxed field ("boxed in place"); the fields are read
   by matching the field by value ("boxed"); the two sentinels are read again;
5. **ref before copy**: built into a local and read through a reference to that local,
   with no copy written in the source between the two;
6. **ref after copy**: a second value built the same way, copied whole to another local
   and read through a reference to the copy.

The reader through a reference is `func peek_<k>(id: I32, label: Str, e: ref <enum>)` with
`when *e { ... }`. `layout_he` has the stages built-and-matched and boxed only, and no
control of its own. Every predicate prints `ok` or `FAIL`, the value read and, on a
failure, the value expected, on standard error; the process exits with the number of the
first failed predicate.

### 3.4 The deviation: the first version was refused

In the first version, stage 6 copied the local of stage 5: `let x_t: E = x_s`, one
statement after `peek(..., ref x_s)`. `tml check` accepted both drivers (exit code 0).
`tml build` refused them, in the three builds, with exit code 1, no IR and no executable:

```text
ERROR [build] cannot move out of `ctl_s` because it is borrowed
ERROR [build] cannot move out of `sa_s` because it is borrowed
ERROR [build] cannot move out of `sb_s` because it is borrowed
ERROR [build] cannot move out of `sd_x2_s` because it is borrowed
ERROR [build] cannot move out of `sd_y3_s` because it is borrowed
ERROR [build] cannot move out of `gc_s` because it is borrowed
ERROR [build] cannot move out of `gt_s` because it is borrowed
```

The protocol says: "If syntax prevents a case, report blocked; no unrelated compiler
repair." The case was kept by changing the driver, not the compiler: in the second
version stage 6 builds its own value (`x_u`), copies it whole to `x_t` and reads `ref x_t`.
What this costs: the value read after the copy is not the value that stage 5 read before
it; it is a second value built by the same constructor call. Predicate numbers and labels
are the same in the two versions. Recorded as found and not repaired: `tml check` accepts
a program that `tml build` refuses with a borrow error, and the message counts the local
as still borrowed one statement after the call that received `ref x_s` has returned.

### 3.5 Commands

For each driver `F`, three times, from the repository root, with the runner of Cycle 2
unchanged:

```text
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache --emit-ir
build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache
build/debug/F.exe          (three runs, standard output and error captured together)
```

Before the builds: `build/debug/bin/tml.exe check .sandbox/F.tml` for the three drivers,
exit code 0, nothing printed. Elapsed, from the first identity record to the last:
2026-12-05 17:18:42 to 2026-12-05 17:22:46. The compiler ran inside that window only.

## 4. Lowerings

Refused (first version):

| Driver | Build | Started | Exit code with `--emit-ir` | Exit code without | Messages |
|---|---|---|---|---|---|
| `layout_hb` | c3a1 | 2026-12-05 17:19:43 | 1 | 1 | 5 |
| `layout_hb` | c3a2 | 2026-12-05 17:19:53 | 1 | 1 | 5 |
| `layout_hb` | c3a3 | 2026-12-05 17:20:04 | 1 | 1 | 5 |
| `layout_hg` | c3a1 | 2026-12-05 17:19:45 | 1 | 1 | 2 |
| `layout_hg` | c3a2 | 2026-12-05 17:19:55 | 1 | 1 | 2 |
| `layout_hg` | c3a3 | 2026-12-05 17:20:05 | 1 | 1 | 2 |

Built:

| Driver | Build | Started | IR exit | SHA-256 of the IR | Executable exit | SHA-256 of the executable |
|---|---|---|---|---|---|---|
| `layout_hb` | c3a4 | 2026-12-05 17:21:05 | 0 | `fc1a103f59e0e9b3d1c9372b38be54cb5ceb721e01696d23e5f9abacf000ac36` | 0 | `12a38473ef3f876ebef7aa74e976bf1247da90145266bbdca218f74508f10dd5` |
| `layout_hb` | c3a5 | 2026-12-05 17:21:38 | 0 | `fc1a103f59e0e9b3d1c9372b38be54cb5ceb721e01696d23e5f9abacf000ac36` | 0 | `6ea814f084895a4fc11cb24acab50b6b411ee428a0040f1c1de341110d399e75` |
| `layout_hb` | c3a6 | 2026-12-05 17:22:12 | 0 | `fc1a103f59e0e9b3d1c9372b38be54cb5ceb721e01696d23e5f9abacf000ac36` | 0 | `b06b9e3349822cff38f8748f043be49bc71da9025c06be286845f79b543238cf` |
| `layout_hg` | c3a4 | 2026-12-05 17:21:27 | 0 | `09b59cb1d3b462242c7f3520b63e74587fe44bd59b8d382921e652b31d833ee3` | 0 | `eb31f6f437ba81fbfa0aaa85c421046dead08062103d93730768bc9822828a7f` |
| `layout_hg` | c3a5 | 2026-12-05 17:22:01 | 0 | `09b59cb1d3b462242c7f3520b63e74587fe44bd59b8d382921e652b31d833ee3` | 0 | `a7999c973b3f5aea9956286dbcbe6d755536404ecf2d2d70452f28a7981e84a3` |
| `layout_hg` | c3a6 | 2026-12-05 17:22:35 | 0 | `09b59cb1d3b462242c7f3520b63e74587fe44bd59b8d382921e652b31d833ee3` | 0 | `5ecb41d49e80a026fa6e6c8f12a59d71900667de72a2a64726a9547ca64c23ad` |
| `layout_he` | c3a1 | 2026-12-05 17:19:46 | 0 | `f689787a153717c2b81dc1d3d724f0d8561556f5dd08a9077e60d824d21a04bd` | 0 | `a62860543570d03cb70653e5ec5c41fca91a9e710f18478e1dda384eb8bc5a2b` |
| `layout_he` | c3a2 | 2026-12-05 17:19:56 | 0 | `f689787a153717c2b81dc1d3d724f0d8561556f5dd08a9077e60d824d21a04bd` | 0 | `c473c12587335fa5eec1daaeab2ad1a5d6bab52edf4faac21549902386eb8df1` |
| `layout_he` | c3a3 | 2026-12-05 17:20:07 | 0 | `f689787a153717c2b81dc1d3d724f0d8561556f5dd08a9077e60d824d21a04bd` | 0 | `ea657212ff2e8d5a1578b9f67fb26dd89031e9d6aaafdb561d12ee2a26c95a06` |

The three builds of each driver emit the same IR text (`layout_hb` 5953 lines, `layout_hg` 4050 lines, `layout_he` 3330 lines).
The executables differ from build to build although the IR does not, as in Cycle 2.

## 5. Runs

| Driver | Build | Run | Started | Exit code | ok | FAIL | SHA-256 of the cleaned output (first 16) | Tracker lines dropped |
|---|---|---|---|---|---|---|---|---|
| `layout_hb` | c3a4 | 1 | 2026-12-05 17:21:26 | 21 | 84 | 34 | `0ee57924d1574853` | 175 |
| `layout_hb` | c3a4 | 2 | 2026-12-05 17:21:27 | 21 | 84 | 34 | `0d33028841a2b7d4` | 175 |
| `layout_hb` | c3a4 | 3 | 2026-12-05 17:21:27 | 21 | 84 | 34 | `2fb10fea713017f5` | 175 |
| `layout_hb` | c3a5 | 1 | 2026-12-05 17:22:00 | 21 | 84 | 34 | `02ff0b6c0186c09e` | 175 |
| `layout_hb` | c3a5 | 2 | 2026-12-05 17:22:01 | 21 | 84 | 34 | `2f5ad09635a092b5` | 175 |
| `layout_hb` | c3a5 | 3 | 2026-12-05 17:22:01 | 21 | 84 | 34 | `72ecf3bbb3beb2b6` | 175 |
| `layout_hb` | c3a6 | 1 | 2026-12-05 17:22:34 | 21 | 84 | 34 | `590c49aefe14689f` | 175 |
| `layout_hb` | c3a6 | 2 | 2026-12-05 17:22:34 | 21 | 84 | 34 | `651b74c5521099de` | 175 |
| `layout_hb` | c3a6 | 3 | 2026-12-05 17:22:34 | 21 | 84 | 34 | `9c86270039410d55` | 175 |
| `layout_hg` | c3a4 | 1 | 2026-12-05 17:21:38 | 21 | 34 | 9 | `0d1f6c2972aaba9f` | 64 |
| `layout_hg` | c3a4 | 2 | 2026-12-05 17:21:38 | 21 | 34 | 9 | `e8ec9d54d0e2a531` | 64 |
| `layout_hg` | c3a4 | 3 | 2026-12-05 17:21:38 | 21 | 34 | 9 | `e8ec9d54d0e2a531` | 64 |
| `layout_hg` | c3a5 | 1 | 2026-12-05 17:22:12 | 21 | 34 | 9 | `a9d21385c4e9e929` | 64 |
| `layout_hg` | c3a5 | 2 | 2026-12-05 17:22:12 | 21 | 34 | 9 | `ba870c123d925cbb` | 64 |
| `layout_hg` | c3a5 | 3 | 2026-12-05 17:22:12 | 21 | 34 | 9 | `ba870c123d925cbb` | 64 |
| `layout_hg` | c3a6 | 1 | 2026-12-05 17:22:45 | 21 | 34 | 9 | `f64cd3fbbd206aed` | 64 |
| `layout_hg` | c3a6 | 2 | 2026-12-05 17:22:46 | 21 | 34 | 9 | `7a5d1a3e6a96ae01` | 64 |
| `layout_hg` | c3a6 | 3 | 2026-12-05 17:22:46 | 21 | 34 | 9 | `7a5d1a3e6a96ae01` | 64 |
| `layout_he` | c3a1 | 1 | 2026-12-05 17:19:53 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |
| `layout_he` | c3a1 | 2 | 2026-12-05 17:19:53 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |
| `layout_he` | c3a1 | 3 | 2026-12-05 17:19:53 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |
| `layout_he` | c3a2 | 1 | 2026-12-05 17:20:03 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |
| `layout_he` | c3a2 | 2 | 2026-12-05 17:20:04 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |
| `layout_he` | c3a2 | 3 | 2026-12-05 17:20:04 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |
| `layout_he` | c3a3 | 1 | 2026-12-05 17:20:14 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |
| `layout_he` | c3a3 | 2 | 2026-12-05 17:20:14 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |
| `layout_he` | c3a3 | 3 | 2026-12-05 17:20:14 | 3 | 11 | 7 | `91589d65db3490d2` | 19 |

A cleaned output is the captured output without the lines that contain
`WARN [memory] INVALID FREE`; nothing else is removed or changed. Failing predicates, the
same in the 9 runs of each driver:

- `layout_hb`: 21, 24, 27, 28, 32, 35, 36, 40, 43, 46, 47, 50, 51, 54, 55, 56, 60, 61, 64, 65, 66, 70, 71, 74, 75, 96, 99, 102, 103, 107, 110, 111, 115, 118.
- `layout_hg`: 21, 24, 27, 28, 32, 35, 36, 40, 43.
- `layout_he`: 3, 4, 8, 11, 12, 16, 17.

Lines of the cleaned output whose text differs between the 9 runs of a driver (the
predicate fails in every run; only the value read differs):

| Driver | Predicate | Different values in 9 runs | Values |
|---|---|---|---|
| `layout_hb` | 47, Sb immediate fourth | 9 | 396656640, 2068840448, 249376, 165830656, 1448764, 687567080, -1757937664, 860849, 480116736 |
| `layout_hb` | 55, Sb passed fourth | 2 | 32759, 32758 |
| `layout_hb` | 61, Sb boxed in place fourth | 2 | 32759, 32758 |
| `layout_hb` | 71, Sb ref before copy fourth | 2 | 32759, 32758 |
| `layout_hb` | 75, Sb ref after copy fourth | 2 | 32759, 32758 |
| `layout_hg` | 27, Gt passed third | 6 | -692964575, 171127585, -481217759, 399389473, -1100795103, 540619553 |
| `layout_hg` | 32, Gt boxed in place third | 6 | -692964230, 171127930, -481217414, 399389818, -1100794758, 540619898 |
| `layout_hg` | 40, Gt ref before copy third | 6 | -692963587, 171128573, -481216771, 399390461, -1100794115, 540620541 |
| `layout_hg` | 43, Gt ref after copy third | 6 | -692963393, 171128767, -481216577, 399390655, -1100793921, 540620735 |
| `layout_he` | none | 0 | the 9 cleaned outputs are the same text |

## 6. What the IR shows

Sizes and offsets below are computed from the type text with the alignments of the
datalayout line that the three IR files carry (`i8` 1 byte, `i16` 2, `i32` 4, `i64` 8).
The line also has an entry for `i1` (`i1:8:8`, one byte); no driver has a `Bool` field.

```text
target datalayout = "e-m:w-p:64:64:64-i1:8:8-i8:8:8-i16:16:16-i32:32:32-i64:64:64-i128:128:128-f32:32:32-f64:64:64-v64:64:64-v128:128:128-v256:256:256-a:0:64-n8:16:32:64-S128"
target triple = "x86_64-pc-windows-msvc"
```

### 6.1 Type lines, allocation and sentinel offsets

| Driver | Type line | Size | Fields |
|---|---|---|---|
| `layout_hb` | `%struct.HbCtl = type { i32, [2 x i64] }` | 24 | i32 at [0,4), [2 x i64] at [8,24) |
| `layout_hb` | `%struct.HbCtlBox = type { i64, %struct.HbCtl, i64 }` | 40 | i64 at [0,8), %struct.HbCtl at [8,32), i64 at [32,40) |
| `layout_hb` | `%struct.HbSa = type { i32, [2 x i64] }` | 24 | i32 at [0,4), [2 x i64] at [8,24) |
| `layout_hb` | `%struct.HbSaBox = type { i64, %struct.HbSa, i64 }` | 40 | i64 at [0,8), %struct.HbSa at [8,32), i64 at [32,40) |
| `layout_hb` | `%struct.HbSb = type { i32, [2 x i64] }` | 24 | i32 at [0,4), [2 x i64] at [8,24) |
| `layout_hb` | `%struct.HbSbBox = type { i64, %struct.HbSb, i64 }` | 40 | i64 at [0,8), %struct.HbSb at [8,32), i64 at [32,40) |
| `layout_hb` | `%struct.HbSd = type { i32, [2 x i64] }` | 24 | i32 at [0,4), [2 x i64] at [8,24) |
| `layout_hb` | `%struct.HbSdBox = type { i64, %struct.HbSd, i64 }` | 40 | i64 at [0,8), %struct.HbSd at [8,32), i64 at [32,40) |
| `layout_hg` | `%struct.HgGc__I64 = type { i32, [2 x i64] }` | 24 | i32 at [0,4), [2 x i64] at [8,24) |
| `layout_hg` | `%struct.HgGcBox = type { i64, %struct.HgGc__I64, i64 }` | 40 | i64 at [0,8), %struct.HgGc__I64 at [8,32), i64 at [32,40) |
| `layout_hg` | `%struct.HgGt__I64 = type { i32, [2 x i64] }` | 24 | i32 at [0,4), [2 x i64] at [8,24) |
| `layout_hg` | `%struct.HgGtBox = type { i64, %struct.HgGt__I64, i64 }` | 40 | i64 at [0,8), %struct.HgGt__I64 at [8,32), i64 at [32,40) |
| `layout_he` | `%struct.Wrap = type { i32, [2 x i64] }` | 24 | i32 at [0,4), [2 x i64] at [8,24) |
| `layout_he` | `%struct.Small = type { i32, i32 }` | 8 | i32 at [0,4), i32 at [4,8) |
| `layout_he` | `%struct.HeBoxW = type { i64, %struct.Wrap, i64 }` | 40 | i64 at [0,8), %struct.Wrap at [8,32), i64 at [32,40) |
| `layout_he` | `%struct.HeBoxS = type { i64, %struct.Small, i64 }` | 24 | i64 at [0,8), %struct.Small at [8,16), i64 at [16,24) |

An enum value is tag at [0,4) and payload from byte 8 (from byte 4 in `Small`). Every local,
temporary and match slot of an enum is an `alloca` of the named type, so the allocation is
the size above. In a box the enum lies at [8,32) between the sentinels at [0,8) and [32,40);
in the box of `Small`, at [8,16) between [0,8) and [16,24). The programs print the same
numbers at run time (`size_of`, `offset`: the `info` lines of section 7).

### 6.2 Field byte ranges; loads and stores that end outside their object

The payload of a variant is addressed through a literal struct of its field types. Ranges
are bytes of the enum value.

| Driver | Enum (size) | Addressed through | Field ranges | Outside the value |
|---|---|---|---|---|
| `layout_hb` | `%struct.HbCtl` (24) | `{ i32, i64 }` | i32 [8,12), i64 [16,24) | none |
| `layout_hb` | `%struct.HbSa` (24) | `{ i8, i64, i8 }` | i8 [8,9), i64 [16,24), i8 [24,25) | [24,25) |
| `layout_hb` | `%struct.HbSb` (24) | `{ i8, i64, i16, i32 }` | i8 [8,9), i64 [16,24), i16 [24,26), i32 [28,32) | [24,26), [28,32) |
| `layout_hb` | `%struct.HbSd` (24) | `{ i64, i64 }` | i64 [8,16), i64 [16,24) | none |
| `layout_hb` | `%struct.HbSd` (24) | `{ i8, i64, i8 }` | i8 [8,9), i64 [16,24), i8 [24,25) | [24,25) |
| `layout_hg` | `%struct.HgGc__I64` (24) | `{ i32, i64 }` | i32 [8,12), i64 [16,24) | none |
| `layout_hg` | `%struct.HgGt__I64` (24) | `{ i32, i64, i32 }` | i32 [8,12), i64 [16,24), i32 [24,28) | [24,28) |
| `layout_he` | `%struct.Small` (8) | `{ i8, i16, i8 }` | i8 [4,5), i16 [6,8), i8 [8,9) | [8,9) |
| `layout_he` | `%struct.Wrap` (24) | the whole tuple `{ i32, i64, i32 }`, stored and loaded as one value | [8,32) | [24,32) |

Loads and stores whose byte range ends outside the object they address (an `alloca` of
the enum type), with their IR line numbers:

| Driver | Function | Instruction | Range | Object (bytes) | IR lines |
|---|---|---|---|---|---|
| `layout_hb` | `tml_make_sa` | store `i8` | [24,25) | `%struct.HbSa` (24) | 564 |
| `layout_hb` | `tml_read_sa` | load `i8` | [24,25) | `%struct.HbSa` (24) | 662 |
| `layout_hb` | `tml_peek_sa` | load `i8` | [24,25) | `%struct.HbSa` (24) | 794 |
| `layout_hb` | `tml_make_sb` | store `i16` | [24,26) | `%struct.HbSb` (24) | 855 |
| `layout_hb` | `tml_make_sb` | store `i32` | [28,32) | `%struct.HbSb` (24) | 857 |
| `layout_hb` | `tml_read_sb` | load `i16` | [24,26) | `%struct.HbSb` (24) | 956 |
| `layout_hb` | `tml_read_sb` | load `i32` | [28,32) | `%struct.HbSb` (24) | 984 |
| `layout_hb` | `tml_peek_sb` | load `i16` | [24,26) | `%struct.HbSb` (24) | 1117 |
| `layout_hb` | `tml_peek_sb` | load `i32` | [28,32) | `%struct.HbSb` (24) | 1145 |
| `layout_hb` | `tml_make_sd_y3` | store `i8` | [24,25) | `%struct.HbSd` (24) | 1476 |
| `layout_hb` | `tml_read_sd_y3` | load `i8` | [24,25) | `%struct.HbSd` (24) | 1599 |
| `layout_hb` | `tml_peek_sd_y3` | load `i8` | [24,25) | `%struct.HbSd` (24) | 1756 |
| `layout_hb` | `tml_main` | store `i8` | [24,25) | `%struct.HbSa` (24) | 2153, 2252, 2271, 2357, 2373 |
| `layout_hb` | `tml_main` | load `i8` | [24,25) | `%struct.HbSa` (24) | 2180, 2225, 2318 |
| `layout_hb` | `tml_main` | store `i16` | [24,26) | `%struct.HbSb` (24) | 2392, 2507, 2528, 2623, 2641 |
| `layout_hb` | `tml_main` | store `i32` | [28,32) | `%struct.HbSb` (24) | 2394, 2509, 2530, 2625, 2643 |
| `layout_hb` | `tml_main` | load `i16` | [24,26) | `%struct.HbSb` (24) | 2422, 2474, 2578 |
| `layout_hb` | `tml_main` | load `i32` | [28,32) | `%struct.HbSb` (24) | 2428, 2480, 2584 |
| `layout_hb` | `tml_main` | store `i8` | [24,25) | `%struct.HbSd` (24) | 2900, 3021, 3040, 3137, 3153 |
| `layout_hb` | `tml_main` | load `i8` | [24,25) | `%struct.HbSd` (24) | 2938, 2994, 3098 |
| `layout_hg` | `tml_make_gt` | store `i32` | [24,28) | `%struct.HgGt__I64` (24) | 560 |
| `layout_hg` | `tml_read_gt` | load `i32` | [24,28) | `%struct.HgGt__I64` (24) | 658 |
| `layout_hg` | `tml_peek_gt` | load `i32` | [24,28) | `%struct.HgGt__I64` (24) | 790 |
| `layout_hg` | `tml_main` | store `i32` | [24,28) | `%struct.HgGt__I64` (24) | 1109, 1208, 1227, 1313, 1329 |
| `layout_hg` | `tml_main` | load `i32` | [24,28) | `%struct.HgGt__I64` (24) | 1136, 1181, 1274 |
| `layout_he` | `tml_main` | store `{ i32, i64, i32 }` | [8,32) | `%struct.Wrap` (24) | 378, 439 |
| `layout_he` | `tml_main` | load `{ i32, i64, i32 }` | [8,32) | `%struct.Wrap` (24) | 390, 466 |
| `layout_he` | `tml_main` | store `i8` | [8,9) | `%struct.Small` (8) | 516, 573 |
| `layout_he` | `tml_main` | load `i8` | [8,9) | `%struct.Small` (8) | 544, 616 |

Total: 63 (44 in `layout_hb`, 11 in `layout_hg`, 8 in `layout_he`).
No load or store of a control ends outside its object: `Ctl` and `Gc` are addressed
through `{ i32, i64 }` and variant `X2` through `{ i64, i64 }`, whose last field ends at
byte 24 of a 24-byte value. `%struct.HbSd` appears above for its variant `Y3` only.

### 6.3 Copies

| Driver | Enum type | `alloca` | Whole-value loads | Whole-value stores | Returned by value | Passed by value | `memcpy` on an enum |
|---|---|---|---|---|---|---|---|
| `layout_hb` | `%struct.HbCtl` (24 bytes) | 18 | 13 | 13 | 1 | 1 | 0 |
| `layout_hb` | `%struct.HbSa` (24 bytes) | 18 | 13 | 13 | 1 | 1 | 0 |
| `layout_hb` | `%struct.HbSb` (24 bytes) | 18 | 13 | 13 | 1 | 1 | 0 |
| `layout_hb` | `%struct.HbSd` (24 bytes) | 36 | 26 | 26 | 2 | 2 | 0 |
| `layout_hg` | `%struct.HgGc__I64` (24 bytes) | 18 | 13 | 13 | 1 | 1 | 0 |
| `layout_hg` | `%struct.HgGt__I64` (24 bytes) | 18 | 13 | 13 | 1 | 1 | 0 |
| `layout_he` | `%struct.Wrap` (24 bytes) | 5 | 4 | 4 | 0 | 0 | 0 |
| `layout_he` | `%struct.Small` (8 bytes) | 5 | 4 | 4 | 0 | 0 | 0 |

`%struct.HbSd` counts its two variants together. The `llvm.memcpy` calls in the functions
of the drivers (86 in `layout_hb`, 30 in `layout_hg`, 2 in `layout_he`)
all copy the text of labels; none has an enum object as source or destination. So the
extent of every copy of an enum is the size of its named type: 24 bytes (8 for `Small`).
A field byte at 24 or above (8 or above for `Small`) is in no copy.

Whole-value stores that lie between the constructor's field stores and the field loads, by
stage (read from the IR of `Sa`; the other variants of `layout_hb` and `layout_hg` have the
same sequence):

| Stage | Copies between the constructor and the field loads |
|---|---|
| immediate | 2: temporary to local, local to the slot of the match |
| returned | 2 and the return by value: temporary of the helper returned; stored to the local; local to the slot of the match |
| passed | 3 and the argument by value: temporary to local; argument stored in the helper; that slot to the slot of the match |
| boxed in place (through a reference to the boxed field) | 2: temporary to the box at [8,32); the box field to a slot of the reader |
| boxed (matched by value) | 2: temporary to the box; the box field to the slot of the match |
| ref before copy | 2: temporary to local; the local to a slot of the reader |
| ref after copy | 3: temporary to local; local to the second local; that one to a slot of the reader |

### 6.4 Reads through a reference

Stage "ref before copy" of `Sa` in `main` (IR lines 2349 to 2362 of `layout_hb`). `%t1300`
is the constructor's temporary and `%t1306` the local; both are `alloca %struct.HbSa`:

```llvm
  %t1301 = getelementptr inbounds %struct.HbSa, ptr %t1300, i32 0, i32 0
  store i32 0, ptr %t1301
  %t1302 = getelementptr inbounds %struct.HbSa, ptr %t1300, i32 0, i32 1
  %t1303 = getelementptr inbounds { i8, i64, i8 }, ptr %t1302, i32 0, i32 0
  store i8 11, ptr %t1303
  %t1304 = getelementptr inbounds { i8, i64, i8 }, ptr %t1302, i32 0, i32 1
  store i64 20000000002, ptr %t1304
  %t1305 = getelementptr inbounds { i8, i64, i8 }, ptr %t1302, i32 0, i32 2
  store i8 33, ptr %t1305
  %t1299 = load %struct.HbSa, ptr %t1300
  store %struct.HbSa %t1299, ptr %t1306
  %t1308 = call i32 @tml_peek_sa(i32 38, ptr @.str.80, ptr %t1306)
```

The reader, `peek_sa` (IR lines 713 to 717, and line 794 for the third field):

```llvm
  %t318 = load ptr, ptr %t316
  %t319 = load %struct.HbSa, ptr %t318
  store %struct.HbSa %t319, ptr %t320
  %t321 = getelementptr inbounds %struct.HbSa, ptr %t320, i32 0, i32 0
  %t322 = load i32, ptr %t321
  ...
  %t375 = load i8, ptr %t328
```

`%t328` is field 2 of `{ i8, i64, i8 }` in the payload of `%t320`, the reader's own slot:
bytes [24,25) of a 24-byte object. So the byte 33 is stored outside the temporary (line
2357), the 24 bytes of the temporary are copied to the local (2358, 2360), the 24 bytes of
the local are copied into the reader's slot (714, 715), and the third field is read next
to that slot (794). The reader does not read through the pointer it received.

Pointer arguments given to the readers: in each variant one points at offset 8 of the box
(the boxed field) and two point at offset 0 of a local. All three reads end the same way.

### 6.5 Which generator and which emitter

The three IR files carry the section comments that the AST generator writes:

| Comment | Line in `layout_hb` | in `layout_hg` | in `layout_he` |
|---|---|---|---|
| `; Runtime type declarations` | 8 | 8 | 8 |
| `; Generic types from imported modules` | 28 | 28 | 28 |
| `; Pure TML functions from imported modules` | 40 | 40 | 40 |
| `; Dynamic dispatch types` | 145 | 145 | 145 |
| `; Lazy library definitions (only functions actually used)` | 3248 | 1424 | 731 |

The type lines of section 6.1 follow the comment `; Dynamic dispatch types`, in the order
in which the source declares the types. The two generic instances are named
`%struct.HgGc__I64` and `%struct.HgGt__I64` and lie in the same block.

Which of the five emitters of an enum type line wrote each line is not printed in the IR.
It is inferred from the code
(`docs/analysis/general-review-2026-12/14-enum-layout-sites-2026-12-05.md`, sites A1 to
A5) together with the position and the text of the lines:

- By the code, an enum declared in the file being compiled is emitted by the declaration
  rule (A1) and an instance of a generic enum by the instantiation rule (A2). Both add the
  field sizes with no padding, which gives the carriers seen here: 10, 15 and 16 bytes
  round up to `[2 x i64]`, and 4 bytes give `i32`.
- The text separates those two rules from the registry rule (A3) for `HbSa`, `HbSb`,
  `HbSd`, `HgGt[I64]` and `Small`: A3 aligns each field and would write `[3 x i64]` for
  each of them. It does not separate them for the two `(I32, I64)` controls and for
  `Wrap`, where both rules give `[2 x i64]`.
- The rule used while a generic struct is instantiated (A4) gives the numbers of A1 and
  is reached only for a field of a generic struct; the boxes here are not generic.
- The declare-only rule (A5) writes the tag alone. That text does not appear.

This attribution is an inference from code and text, not a measurement: nothing in these
runs records which site wrote a line.

## 7. Outputs

The cleaned output of the first run of each driver.

`layout_hb`, build c3a4, run 1:

```text
info Ctl size_of = 24
info Ctl box size_of = 40
info Ctl box offset e = 8
info Ctl box offset g1 = 32
info Sa size_of = 24
info Sa box size_of = 40
info Sa box offset e = 8
info Sa box offset g1 = 32
info Sb size_of = 24
info Sb box size_of = 40
info Sb box offset e = 8
info Sb box offset g1 = 32
info Sd size_of = 24
info Sd box size_of = 40
info Sd box offset e = 8
info Sd box offset g1 = 32
ok 1 Ctl immediate first = 101
ok 2 Ctl immediate second = 20000000002
ok 3 Ctl returned first = 101
ok 4 Ctl returned second = 20000000002
ok 5 Ctl passed first = 101
ok 6 Ctl passed second = 20000000002
ok 7 Ctl boxed g0 = 1229782938247303441
ok 8 Ctl boxed g1 = 2459565876494606882
ok 9 Ctl boxed in place first = 101
ok 10 Ctl boxed in place second = 20000000002
ok 11 Ctl boxed first = 101
ok 12 Ctl boxed second = 20000000002
ok 13 Ctl boxed g0 after read = 1229782938247303441
ok 14 Ctl boxed g1 after read = 2459565876494606882
ok 15 Ctl ref before copy first = 101
ok 16 Ctl ref before copy second = 20000000002
ok 17 Ctl ref after copy first = 101
ok 18 Ctl ref after copy second = 20000000002
ok 19 Sa immediate first = 11
ok 20 Sa immediate second = 20000000002
FAIL 21 Sa immediate third = 0 expected 33
ok 22 Sa returned first = 11
ok 23 Sa returned second = 20000000002
FAIL 24 Sa returned third = 21 expected 33
ok 25 Sa passed first = 11
ok 26 Sa passed second = 20000000002
FAIL 27 Sa passed third = -125 expected 33
FAIL 28 Sa boxed g0 = 1229782938247303457 expected 1229782938247303441
ok 29 Sa boxed g1 = 2459565876494606882
ok 30 Sa boxed in place first = 11
ok 31 Sa boxed in place second = 20000000002
FAIL 32 Sa boxed in place third = -42 expected 33
ok 33 Sa boxed first = 11
ok 34 Sa boxed second = 20000000002
FAIL 35 Sa boxed third = 0 expected 33
FAIL 36 Sa boxed g0 after read = 1229782938247303457 expected 1229782938247303441
ok 37 Sa boxed g1 after read = 2459565876494606882
ok 38 Sa ref before copy first = 11
ok 39 Sa ref before copy second = 20000000002
FAIL 40 Sa ref before copy third = 109 expected 33
ok 41 Sa ref after copy first = 11
ok 42 Sa ref after copy second = 20000000002
FAIL 43 Sa ref after copy third = 50 expected 33
ok 44 Sb immediate first = 11
ok 45 Sb immediate second = 20000000002
FAIL 46 Sb immediate third = 0 expected 3003
FAIL 47 Sb immediate fourth = 396656640 expected 404
ok 48 Sb returned first = 11
ok 49 Sb returned second = 20000000002
FAIL 50 Sb returned third = 21 expected 3003
FAIL 51 Sb returned fourth = 16777216 expected 404
ok 52 Sb passed first = 11
ok 53 Sb passed second = 20000000002
FAIL 54 Sb passed third = 24044 expected 3003
FAIL 55 Sb passed fourth = 32759 expected 404
FAIL 56 Sb boxed g0 = 1735453117371 expected 1229782938247303441
ok 57 Sb boxed g1 = 2459565876494606882
ok 58 Sb boxed in place first = 11
ok 59 Sb boxed in place second = 20000000002
FAIL 60 Sb boxed in place third = 24396 expected 3003
FAIL 61 Sb boxed in place fourth = 32759 expected 404
ok 62 Sb boxed first = 11
ok 63 Sb boxed second = 20000000002
FAIL 64 Sb boxed third = 0 expected 3003
FAIL 65 Sb boxed fourth = 0 expected 404
FAIL 66 Sb boxed g0 after read = 1735453117371 expected 1229782938247303441
ok 67 Sb boxed g1 after read = 2459565876494606882
ok 68 Sb ref before copy first = 11
ok 69 Sb ref before copy second = 20000000002
FAIL 70 Sb ref before copy third = 25138 expected 3003
FAIL 71 Sb ref before copy fourth = 32759 expected 404
ok 72 Sb ref after copy first = 11
ok 73 Sb ref after copy second = 20000000002
FAIL 74 Sb ref after copy third = 25348 expected 3003
FAIL 75 Sb ref after copy fourth = 32759 expected 404
ok 76 Sd X2 immediate first = 20000000002
ok 77 Sd X2 immediate second = 20000000007
ok 78 Sd X2 returned first = 20000000002
ok 79 Sd X2 returned second = 20000000007
ok 80 Sd X2 passed first = 20000000002
ok 81 Sd X2 passed second = 20000000007
ok 82 Sd X2 boxed g0 = 1229782938247303441
ok 83 Sd X2 boxed g1 = 2459565876494606882
ok 84 Sd X2 boxed in place first = 20000000002
ok 85 Sd X2 boxed in place second = 20000000007
ok 86 Sd X2 boxed first = 20000000002
ok 87 Sd X2 boxed second = 20000000007
ok 88 Sd X2 boxed g0 after read = 1229782938247303441
ok 89 Sd X2 boxed g1 after read = 2459565876494606882
ok 90 Sd X2 ref before copy first = 20000000002
ok 91 Sd X2 ref before copy second = 20000000007
ok 92 Sd X2 ref after copy first = 20000000002
ok 93 Sd X2 ref after copy second = 20000000007
ok 94 Sd Y3 immediate first = 11
ok 95 Sd Y3 immediate second = 20000000002
FAIL 96 Sd Y3 immediate third = 1 expected 33
ok 97 Sd Y3 returned first = 11
ok 98 Sd Y3 returned second = 20000000002
FAIL 99 Sd Y3 returned third = 21 expected 33
ok 100 Sd Y3 passed first = 11
ok 101 Sd Y3 passed second = 20000000002
FAIL 102 Sd Y3 passed third = -23 expected 33
FAIL 103 Sd Y3 boxed g0 = 1229782938247303457 expected 1229782938247303441
ok 104 Sd Y3 boxed g1 = 2459565876494606882
ok 105 Sd Y3 boxed in place first = 11
ok 106 Sd Y3 boxed in place second = 20000000002
FAIL 107 Sd Y3 boxed in place third = 60 expected 33
ok 108 Sd Y3 boxed first = 11
ok 109 Sd Y3 boxed second = 20000000002
FAIL 110 Sd Y3 boxed third = 1 expected 33
FAIL 111 Sd Y3 boxed g0 after read = 1229782938247303457 expected 1229782938247303441
ok 112 Sd Y3 boxed g1 after read = 2459565876494606882
ok 113 Sd Y3 ref before copy first = 11
ok 114 Sd Y3 ref before copy second = 20000000002
FAIL 115 Sd Y3 ref before copy third = 0 expected 33
ok 116 Sd Y3 ref after copy first = 11
ok 117 Sd Y3 ref after copy second = 20000000002
FAIL 118 Sd Y3 ref after copy third = -68 expected 33
first failed predicate: 21
```

`layout_hg`, build c3a4, run 1:

```text
info Gc size_of = 24
info Gc box size_of = 40
info Gc box offset e = 8
info Gc box offset g1 = 32
info Gt size_of = 24
info Gt box size_of = 40
info Gt box offset e = 8
info Gt box offset g1 = 32
ok 1 Gc immediate first = 101
ok 2 Gc immediate second = 20000000002
ok 3 Gc returned first = 101
ok 4 Gc returned second = 20000000002
ok 5 Gc passed first = 101
ok 6 Gc passed second = 20000000002
ok 7 Gc boxed g0 = 1229782938247303441
ok 8 Gc boxed g1 = 2459565876494606882
ok 9 Gc boxed in place first = 101
ok 10 Gc boxed in place second = 20000000002
ok 11 Gc boxed first = 101
ok 12 Gc boxed second = 20000000002
ok 13 Gc boxed g0 after read = 1229782938247303441
ok 14 Gc boxed g1 after read = 2459565876494606882
ok 15 Gc ref before copy first = 101
ok 16 Gc ref before copy second = 20000000002
ok 17 Gc ref after copy first = 101
ok 18 Gc ref after copy second = 20000000002
ok 19 Gt immediate first = 101
ok 20 Gt immediate second = 20000000002
FAIL 21 Gt immediate third = 0 expected 303
ok 22 Gt returned first = 101
ok 23 Gt returned second = 20000000002
FAIL 24 Gt returned third = 21 expected 303
ok 25 Gt passed first = 101
ok 26 Gt passed second = 20000000002
FAIL 27 Gt passed third = -692964575 expected 303
FAIL 28 Gt boxed g0 = 1229782937960972591 expected 1229782938247303441
ok 29 Gt boxed g1 = 2459565876494606882
ok 30 Gt boxed in place first = 101
ok 31 Gt boxed in place second = 20000000002
FAIL 32 Gt boxed in place third = -692964230 expected 303
ok 33 Gt boxed first = 101
ok 34 Gt boxed second = 20000000002
FAIL 35 Gt boxed third = 0 expected 303
FAIL 36 Gt boxed g0 after read = 1229782937960972591 expected 1229782938247303441
ok 37 Gt boxed g1 after read = 2459565876494606882
ok 38 Gt ref before copy first = 101
ok 39 Gt ref before copy second = 20000000002
FAIL 40 Gt ref before copy third = -692963587 expected 303
ok 41 Gt ref after copy first = 101
ok 42 Gt ref after copy second = 20000000002
FAIL 43 Gt ref after copy third = -692963393 expected 303
first failed predicate: 21
```

`layout_he`, build c3a1, run 1:

```text
info Wrap size_of = 24
info Small size_of = 8
info HeBoxW size_of = 40
info HeBoxW offset g1 = 32
info HeBoxS size_of = 24
info HeBoxS offset g1 = 16
ok 1 He tuple first = 101
ok 2 He tuple second = 202
FAIL 3 He tuple third = 0 expected 303
FAIL 4 He tuple boxed g0 = 1229782937960972591 expected 1229782938247303441
ok 5 He tuple boxed g1 = 2459565876494606882
ok 6 He tuple boxed first = 101
ok 7 He tuple boxed second = 202
FAIL 8 He tuple boxed third = 0 expected 303
ok 9 He small first = 11
ok 10 He small second = 2222
FAIL 11 He small third = 0 expected 33
FAIL 12 He small boxed g0 = 1229782938247303457 expected 1229782938247303441
ok 13 He small boxed g1 = 2459565876494606882
ok 14 He small boxed first = 11
ok 15 He small boxed second = 2222
FAIL 16 He small boxed third = 0 expected 33
FAIL 17 He small boxed g0 after read = 1229782938247303457 expected 1229782938247303441
ok 18 He small boxed g1 after read = 2459565876494606882
first failed predicate: 3
```

How the values of the overwritten sentinels read (expected 1229782938247303441, which is
`0x1111111111111111`):

| Case | Value read | In hexadecimal | Bytes replaced |
|---|---|---|---|
| `layout_hb`, Sa | 1229782938247303457 | `0x1111111111111121` | lowest byte: 33, the third field |
| `layout_hb`, Sb | 1735453117371 | `0x0000019411110BBB` | bytes 0 and 1: 3003, the third field; bytes 4 to 7: 404, the fourth |
| `layout_hb`, Sd Y3 | 1229782938247303457 | `0x1111111111111121` | lowest byte: 33, the third field |
| `layout_hg`, Gt | 1229782937960972591 | `0x111111110000012F` | bytes 0 to 3: 303, the third field |
| `layout_he`, He tuple | 1229782937960972591 | `0x111111110000012F` | bytes 0 to 3: 303, the third element of the tuple |
| `layout_he`, He small | 1229782938247303457 | `0x1111111111111121` | lowest byte: 33, the third field |

Each value is the same in the 9 runs, before and after the fields are read. In `main` the
`alloca` of a box is declared immediately before the `alloca` of the temporary of its
field's constructor; a temporary that lies 24 bytes below the box in the frame gives
exactly these values. The frame layout itself was not inspected.

## 8. Predictions against the result

Voice B's predictions and their outcome are in `2026-12-05-voice-b-predictions.md` (parts
5, 6 and 7; the outcome section follows part 7). The other voices recorded theirs in
`llm-council/active_judge/outputs/023-enum-repair-boundary-predictions-<voice>.md` before
any of this was built. Only the predictions about this baseline are scored; the ones about
the repaired compiler are untested.

| Prediction | A | C | D | E | F | Result |
|---|---|---|---|---|---|---|
| Type lines: `{ i32, [2 x i64] }` for every enum here except `Small`, which is `{ i32, i32 }` | yes | yes | yes | yes | yes | held |
| Controls pass, non-generic and generic, and variant `X2` | yes | yes | yes | yes | yes | held |
| Each affected shape loses a trailing field after a copy; `X2` fits and `Y3` does not; the generic instance fails as the non-generic one; the tuple and `Small` fail | yes | yes | yes | yes | yes | held |
| The sentinel after the enum stays intact | yes | yes | not stated | yes | uncertain | held |
| The sentinel before the enum is overwritten | may change | no fixed pattern predicted | at least one boxed case corrupts a sentinel; advised against predicting the byte | low bytes, 60% | may be corrupted | overwritten in the six boxed affected cases, 9 of 9 runs; voice B had predicted the value for five of them (not for the tuple) and each held |
| A read through a reference before a copy | fails as the direct read | recovers the fields | differs from the read after a copy in at least one case | fails as the direct read | fails as the direct read, or the driver is refused | fails in every affected case and run, as the read after a copy: A, E and F held; C and D did not |
| The affected drivers exit with a nonzero code | a crash, 70% (voice B's number) | yes | yes, by failure report or crash | not stated for the added drivers | may crash | nonzero by failure report in 27 of 27 runs; no crash |

- **C and D on references.** C: "Direct reference reads before affected copies recover
  fields. ... Failure before copying would falsify this prediction and distinguish
  additional access or construction defect." D: "at least one affected case differs
  between those stages. Uniform agreement across all affected stages falsifies this
  stage-difference prediction." Both are falsified by their letter: every affected case
  fails in both stages in 9 of 9 runs (the values read differ, and none is the value
  stored). The IR shows why, and it is not an additional access or construction defect:
  section 6.4. With these source forms no read comes before a copy, so the distinction
  that C and D asked for (reference to the original storage against reference to a copy)
  cannot be drawn from these drivers.
- **D on the sentinel.** D advised against predicting a specific overwrite of the leading
  sentinel because source facts establish the extent outside the value, not the placement
  on the stack. That remains true of what the source establishes; the specific values
  were observed in every run, and the frame layout was not inspected.
- **D on growth.** D rejected the statement that every enum the repair enlarges had a
  field access outside its representation (growth might concern padding of a copy only).
  In the six affected shapes a field store and a field load lie outside, and no shape
  here separates the two readings, so the measurement leaves it open. A derivation, not a
  measurement: the reservation is 4 bytes, 8 bytes or a multiple of 8, and every
  alignment of a field of at most 8 bytes divides it; rounding an end up to such an
  alignment cannot cross the reservation, so a padded extent above the reservation means
  that the last scalar already ends above it. Fields aligned to 16 are the exception,
  and they are outside what the proposed repair claims.
- **F on refusal.** F allowed for the compiler refusing a reference driver and asked for
  the diagnostic to be recorded: section 3.4.
- **A on the original probe.** A wrote that the original enum probe corrupts the trailing
  sentinel. The recorded baseline shows the leading one overwritten and the trailing one
  intact (`2026-12-05-cycle3-baseline.md`, predicates 10, 11, 15 and 16). Not re-run here.
- **Crash.** Voice B's 70% crash prediction for every new driver (part 6, number 22) was
  wrong for the three drivers; it had been revised to 55% no-crash for `layout_hb` and
  `layout_hg` before their first build (part 7, number 36), and stayed wrong for
  `layout_he`. Why the probe of Cycle 2 crashes and these do not is not established.

## 9. What this baseline is and is not

- It is the "before" side of the matched validation of the repair for six more shapes:
  non-generic mixed widths, two variants competing for the reservation, a generic
  instance, a tuple as the only field, and fields narrower than the tag.
- By the judge's threshold ("allocation/access defect established only when IR shows
  accessed byte range outside allocation or required bytes outside copy extent"), the
  defect is established for the six affected shapes on both counts, and for no control.
  The run-time losses are reported separately in sections 1, 5 and 7.
- It covers one path: `tml build --no-cache`, the AST generator, one unit, enums declared
  in the file that uses them, typed literals.
- Not run, by the request: the probes with mismatched argument widths (Hc, Hd), a struct
  larger than the result slot of a `when` (Hf), an enum imported from another module (Hi),
  and the batches of the test suite. Not covered at all: the test runner, the default
  cache mode, the pre-compiled library path, the MIR pipeline, enums whose type line comes
  from another emitter.
- No read of the storage a constructor wrote was obtained, in any stage (section 6.4).
- The original probes of Cycle 2 were not run again here; their baseline on these
  binaries is the record next to this file.
