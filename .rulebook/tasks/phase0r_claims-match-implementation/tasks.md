## 1. Implementation
- [ ] 1.1 List every statement in `README.md` about completeness, performance and what the language guarantees; next to each, the evidence in the repository or "none". Keep the list in this task folder.
- [ ] 1.2 README: statements of completeness become a status table with three states (implemented, partial, planned); statements about performance carry the date, version, machine and the document that holds the measurement, or are removed.
- [ ] 1.3 Specification pages for user-defined decorators and for `quote`: a status line at the top says they are reserved words only, not implemented (G-113).
- [ ] 1.4 Specification page for contracts: `pre` is checked when the program runs, in plain functions compiled by the AST generator; `post` is parsed and type-checked only (G-112). Say so at the top.
- [ ] 1.5 Specification text on `lowlevel`: say what it changes today and that it restricts nothing in the checker (G-114).
- [ ] 1.6 One short page under `docs/` with the rule itself: a public claim names its scope and its evidence. Link it from the README.

## 2. Tail (docs + tests — check or waive with tailWaiver)
- [ ] 2.1 Update or create documentation covering the implementation
- [ ] 2.2 Write tests covering the new behavior
- [ ] 2.3 Run tests and confirm they pass
