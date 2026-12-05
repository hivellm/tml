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
