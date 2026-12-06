# 01 — What exists today, set against the first README

**Purpose.** Facts for the council's analysis of the premise, asked for by the
owner on 2026-12-06. Nothing was measured for this file: it restates, and every
item names its source.

- "review file NN, G-NNN" is a finding of `docs/analysis/general-review-2026-12/`.
- STATUS is `llm-council/STATUS.md`.
- README is the current `README.md` (v0.3.95).
- COUNTED means counted on 2026-12-06 by listing the repository.

## P-01 — How the project describes itself today

README, first line: "TML is a batteries-included programming language built for
the AI era. It ships a native MCP server inside the compiler, integrated
documentation, built-in test/coverage/bench/fuzz tooling, an embedded LLVM
backend with native OS linker integration, a persistent compilation daemon,
Tracy profiler integration, and self-documenting syntax designed for
deterministic LLM code generation."

Status table of the same README (written 2026-12-05):

| Area | State |
|---|---|
| Lexer, parser, type checker, borrow checker | Implemented |
| LLVM code generation | Partial: two generators; memory-model and invalid-IR defects open |
| Standard library and tooling | Partial |
| Contracts, `pre:` | Partial: checked at run time, in plain functions of one of the two generators |
| Contracts, `post(result):` | Type-checked only; no code is emitted |
| `lowlevel` | Changes how references are typed inside the block; nothing is refused outside one |
| User-defined decorators, `quote` | Reserved words only |
| Stable IDs, effects, capabilities | No implementation found |

## P-02 — Size (review file 04, measured 2026-12-05 at v0.3.90)

| Item | Value |
|---|---|
| Commits | 2,116 between 2025-12-21 and 2026-07-23; 1,721 carry a model co-author line |
| Compiler, C++ | 663 files, 287,131 lines |
| Runtime, C | 74 files, 30,512 lines |
| Library, TML, without tests | 606 files, 152,895 lines |
| Tests | 2,012 files, 186,865 lines, 14,768 test functions |
| Self-hosted compiler written in TML, frozen since July | 251 files, 52,821 lines |
| Markdown | 1,673 files, 250,699 lines |

## P-03 — What the language surface has that the first README did not

- **A vocabulary of its own**, from a proposal of 2025-12-21 titled "Complete
  Departure from Rust" (review file 03, G-042). The project's instructions for
  models carry this table permanently:

  | Rust | TML |
  |---|---|
  | `<T>` | `[T]` |
  | `\|x\| expr` | `do(x) expr` |
  | `&&` `\|\|` `!` | `and` `or` `not` |
  | `fn` / `match` | `func` / `when` |
  | `for` / `while` / `loop` | `loop` (unified) |
  | `trait` | `behavior` |
  | `Option` / `Result` | `Maybe` / `Outcome` |
  | `Some` / `None` | `Just` / `Nothing` |
  | `unsafe` | `lowlevel` |

  The same proposal renamed `clone`, `Box`, `Rc` and `Arc` to `duplicate`,
  `Heap`, `Shared` and `Sync`. The lexer also has `for` and `while` next to
  `loop` (review file 03, G-042 and G-043).
- **A second object model**: C#-style classes, added on 2026-01-13, next to
  behaviors. Used in two areas of the library and in four test files (review
  file 03, G-045; STATUS).
- **More syntax**, each named in the project's instructions for models as the
  form to prefer: optional chaining `?.`, `let ... else`, pattern guards,
  struct update `..value`, destructuring `let`, `for i in a to b`, template
  literals, and built-in `@` decorators (`@test`, `@derive`, `@auto`,
  `@packed`, `@repr`, `@inline`) (COUNTED: `.claude/rules/` and
  `AGENTS.override.md`; README for the decorators).
- **Rules that exist because of compiler defects**: for example "`Bool` struct
  fields must be `I64` to avoid layout bugs" (review file 04, G-069).

## P-04 — The libraries (COUNTED: top-level entries of each source folder)

- `lib/core`, 35 entries: alloc, array, ascii, async, async_iter, cell, char,
  data, encoding, ffi, fmt, future, hash, intrinsics, io, iter, net, num, ops,
  prelude, ptr, random, range, reflect, runtime, simd, slice, str, sync, task,
  time, traits, types, unicode.
- `lib/std`, 50 entries: aio, alloc, bigint, cli, collections, console, crypto,
  db, debug, di, env, events, exception, ffi, file, hash, http, ia, inspector,
  interfaces, intern, io, ir_diff, iter, json, log, math, msgpack, net, object,
  oop, os, profiler, protobuf, random, regex, runtime, search, semver, sqlite,
  stream, sync, text, thread, time, traits, types, uuid, zlib.
- Other packages: backtrace, chart, coverage, postgresql, test.

## P-05 — State of the base

- **Tests** (STATUS; reference runs of 2026-12-05 on v0.3.95, without the
  frozen compiler's tests): of 2,036 test files, 1,810 pass and 225 do not (94
  do not compile or link, 95 crash, 30 run out of time, 6 fail a check); 1 has
  no result. In two identical runs of 490 of those files, 18 ended differently.
- **Two code generators**, chosen file by file. The older one, which the
  project's documents call legacy, compiles at least 99.5% of the test files
  (review file 07, G-110).
- **Layout decided in several places**: a struct's in at least five (G-111);
  an enum's size in five places by four rules, with one measured defect that
  loses data (review files 11 and 14).
- **Memory**: a value kept in a local `Maybe` is never dropped (G-177); which
  library function a call reaches can depend on the order of a hash table
  (G-179); the HTTP route table reads memory it has freed (G-180).
- **The one real application written in TML**, a database, was abandoned and
  rewritten in Rust; the task that would run it again as an acceptance test has
  no item done (review file 04, G-068).
- **Speed of the loop**: a first run of the smallest test file takes about 8
  seconds, most of it library code generated again for every file (review file
  01; STATUS).

## P-06 — What exists specifically for models

- A server inside the compiler that models call directly (type-check, test,
  emit IR, search the documentation), structured test output and documentation
  tools. In the usage data of April 2026 these are the parts with measured
  uptake (review file 04, "What the earlier work got right").
- In the same data more than half of one developer's 3,251 tool calls in 30
  days were test runs (review file 03, G-044).
- No measurement of models writing TML against any other language exists
  (review file 03, G-041).

## P-07 — The queue (COUNTED: 54 task folders under `.rulebook/tasks/`)

- **20 tasks of the stabilisation line**: repairs, measurements, acceptance,
  and performance work on the existing compiler and library (for example alias
  attributes, a new allocator, a SIMD hash map).
- **34 feature tasks**, by group:
  - the project's own native backend, to replace LLVM as the default on
    Windows: 13 tasks;
  - AI: 6 tasks (CUDA, model loading, inference, LoRA fine-tuning, distributed
    runs, benchmark and serving);
  - databases: 4 tasks (MongoDB; Redis and MySQL; performance; parity with an
    ORM of another ecosystem);
  - HTTP: 4 tasks (performance, benchmark, integration with the database
    layer, an io_uring backend);
  - a package manager: 2 tasks;
  - a front end for a subset of C++: 1 task;
  - automatic parallelisation, cross-compilation, self-hosting, a Cranelift
    backend: 4 tasks.
- On 2026-12-05 the 48 tasks then in the queue held 946 open checklist items
  against 60 done (review file 04, G-068).

## P-08 — What the council said about the premise in Cycle 1 (2026-12-05)

- **Recommendation** (`llm-council/active_judge/docs/owner-pending-project-premise.md`):
  keep both goals, a language for code written by models and native output in
  Rust's class, as goals and not as advantages already shown; do not narrow
  the project to its toolchain on that day's evidence.
- **Dissent**: voice A would suspend the choice and call the project an
  experimental platform; voice E preferred "toolchain first".
- **Voice B's note on the method** (STATUS): Jev was offered one cautious
  option against extreme ones each time, and the judge wrote the documents
  with its step limit reached. "Read them as 'nothing found forces a change',
  not as 'the alternatives were examined and today's state won'."
- The owner did not answer that row. On 2026-12-06 the owner asked the
  question this folder is about.
