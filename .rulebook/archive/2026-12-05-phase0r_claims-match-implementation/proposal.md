# Proposal: phase0r_claims-match-implementation

## Why
The README states that every language feature is implemented. Two features the specification describes, user-defined decorators and `quote`, exist only as reserved words (December 2026 review, G-113); contracts are partly implemented and nothing says so (G-112); `lowlevel` restricts nothing in the checker (G-114); the README overstates the state of the project (G-073). The council recommended that each public claim name its scope and its evidence (`llm-council/active_judge/docs/owner-pending-claim-policy.md`).

## What Changes
README and the specification pages of those features say what exists, what is partial and what is planned. Documents only; no compiler change.

## Impact
- Affected specs: README.md and the docs/specs pages on decorators, quote, contracts and lowlevel
- Affected code: none
- Breaking change: NO
- User benefit: A reader of the front page learns what works today, and later edits have a rule to follow
