**Position.** Run core three probes **plus** Ha. Ha is the only case that exercises duplicated layout authority; the three struct probes cannot reach the handwritten sizing at all. Bool earns no budget; MIR twin is optional control, second priority.

**Why Ha over struct-only.**

FACT (reply 015 §3): `size_of` emits `getelementptr T, ptr null, i32 1` plus `ptrtoint` — LLVM's own layout of that unit's type line. `compute_llvm_type_byte_size` is reachable only via two enum-payload rebuild sites (`llvm_types.cpp:864-909`, `llvm_struct_decl.cpp:186-222`), never from struct allocation, access, or `size_of`. Consequence: struct probes alone test packed-flag propagation across module boundary, nothing else. Duplicated-authority question goes untested without enum.

Ha fits one-hour cap. One enum in existing driver, no extra file, no extra command. Marginal minutes against B's 45-minute estimate, hard stop 60.

FACT (reply 015 §3 table): three divergent sizing rules coexist — `gen_enum_decl` plain sum, registry rebuild padded sum, MIR plain sum with struct counting 8 — while access (`call_enum.cpp:734-751`, `when.cpp:889-959`) uses LLVM padded `{T1,T2,...}` layout through `getelementptr`. Ha `V(I32, I64, I32)`: reservation 16 bytes (4+8+4), access layout `{ i32, i64, i32 }` = 24 bytes, third field at offset 16. Reservation 16, access writes at offset 16: overflow past reserved slot. This is sharpest duplicated-authority test available in scope.

**Bool: no budget.** FACT (reply 015 §1): Bool field is `i8` at declaration, `i1` at registry rebuild — one byte either way, text difference only, excluded by thresholds. Information value near zero. Drop.

**MIR twin (`layout_plain.tml`).** Tests generator routing, not layout authority. FACT (reply 015 §2): AST output carries `source_filename`, MIR preamble does not — proxy for routing. Twin adds value only if council wants direct MIR-vs-AST agreement check. RECOMMENDATION: include only if preflight finishes early; priority below Ha. HYPOTHESIS: twin takes MIR 80% (B's figure), passes, adds nothing to authority question.

**Predictions, before any run.**

- `Plain`: type line `{ i8, i32, i8 }`, size 12, offsets 0/4/8, all predicates pass 3/3. Confidence 95%. Proves me wrong: any offset not 0/4/8, or size not 12.
- `PackedLocal`: `<{ i8, i32, i8 }>`, size 6, offsets 0/1/5, pass 3/3. Confidence 80%. Risk FACT (reply 015 §8): `field_offset` on packed type unchecked — failure there is unrelated failure, not mismatch. Proves wrong: ordinary type line locally — packed flag lost at declaration site.
- `PackedMod`: packed line, size 6, pass — 60%. Ordinary line, size 12, predicates still passing — 25% (consistent rebuild within importing unit; mismatch confined to requested layout, FACT reply 015 §4 limit). Unrelated compile failure — 15% (sibling `use` untested, FACT reply 015 §1).
- Ha: third field fails readback, or sentinel-after clobbered, 3/3 — 65%. 35% I misread reservation rule or registry site not reached. Proves wrong: IR shows reservation ≥ 24, or third field reads back clean with intact sentinels 3/3.

**Overflow containment evidence.** Do not assume failed immediate readback. HYPOTHESIS: padded access writes third field at offset 16 in 16-byte slot — may clobber adjacent stack, may silently corrupt later read, may read back fine if `alloca` over-allocated. Required evidence, both channels:

1. Sentinels: I64 pattern values allocated immediately before and after enum value. Write all three enum fields, then read sentinels. Sentinel-after changed = confirmed overflow past reservation. Sentinels intact plus third-field readback wrong = overlap or reservation-across-layout mismatch inside slot. Both clean plus readback correct = tested agreement, my prediction wrong.
2. IR: record `alloca` type of enum slot, `getelementptr` type used for third-field store and load, enum type line reservation. If store GEP uses `{ i32, i64, i32 }` while reservation is `[2 x i64]` or `i64`+`i32` sum 16, mismatch is visible in IR regardless of runtime behavior. If runtime passes but IR shows this divergence, classify reproducible physical mismatch (latent), not agreement.

**Baseline, control, metrics, thresholds.**

Baseline: one machine, one compiler identity (FACT reply 015 §7: `git rev-parse HEAD`, SHA-256 of `git diff -- compiler`, DLL hashes), `Plain` struct in same driver as control. Commands FACT (reply 015 §2): `build/debug/bin/tml.exe build .sandbox/F.tml --stage=parser:cpp --no-cache --emit-ir` for `.ll`, same without `--emit-ir` for executable; typed literals `17i8`, `305419896i32`, `51u8`; three repetitions each, hash three `.ll`.

Metrics per case per repeat: compile/link/run status, per-predicate result, `size_of`, `field_offset` per field, type line, `alloca`/GEP types for T, `target datalayout`, `source_filename` presence, `.ll` hash.

Categorical acceptance thresholds:
- **Reproducible physical mismatch:** same divergence 3/3 with identical `.ll` hashes.
- **Tested agreement:** all predicates pass 3/3, hashes identical.
- **Unrelated failure:** probe syntax or compile error — fix probe only, never compiler, at most two rewrites (FACT reply 015 §7 preflight).
- **Instability:** differing results or differing hashes across repeats — report, do not interpret.
- **Not measurable:** preflight failure of sibling import form, or `field_offset` unsupported on packed — record "not measured", continue.

**Coverage limit.** `source_filename` proxy covers driver routing only; says nothing about which of five import emission sites wrote the type line (FACT reply 015 §2, §5). No compiler rebuild demanded; site recorded "not observed". Known documented gaps stay labeled known: `align_of` returns 8 for every struct (FACT reply 015 §3); alignment observable only through offsets.

**Calculator correction accepted.** Earlier claims that struct `size_of` contradicts the calculator are void: struct probes cannot reach it (FACT reply 015 §3). Ha is the only in-scope route. HYPOTHESIS risk: local enum may bypass registry rebuild sites; then Ha still tests decl plain-sum against padded access — duplicated authority, still worth running.

**What changes my position.** PackedMod ordinary line with all access predicates passing and sentinels intact: consistent rebuild, mismatch limited to requested layout, severity lower than assumed. Ha passing 3/3 with clean sentinels: reservation rule misread, enum authority not divergent. Any hash divergence: instability, no conclusion drawn from that case.
