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
