# Reply 003, voice B: feasibility review, Cycle 1 Question A

Written 2026-12-05 02:48. Labels: FACT (source), HYPOTHESIS, RECOMMENDATION. Paths with no top folder are under `compiler/src/`. I read code, git history and the timing run's logs; no benchmark run, no tracked file changed.

## 0. A fact that reorders the question

- FACT (`.sandbox/perf_fp1_root.out`, `.sandbox/perf_corestr_fp_cold.out`): every fast-path bootstrap today logs `Deferred bodies captured: 0 methods, 0 funcs; skipped (not AST-cached): 3283 methods, 1881 funcs across 187 modules`.
- FACT (code): a body is kept only if `GlobalASTCache::should_cache(module)` (`codegen/llvm/core/generate_support.cpp:786-807`), which is `PackageRegistry::is_package_module` (`codegen/llvm/core/generate_cache.cpp:80-89`). The registry stays empty when loading the root `tml.toml` fails (`package/package_registry.cpp:81-91`).
- FACT (code trace, not executed): `SimpleTomlParser::parse_package_section` (`cli/builder/build_config.cpp:423-478`) consumes one comment line per pass. After two consecutive comment lines it reads an empty key, meets `#` where it wants `=`, and returns nothing; `parse()` then fails (873-876) and prints nothing. Commit 1683ae1b (2026-07-20) put five comment lines between `[package]` and `[workspace]` in the root `tml.toml`.
- FACT (code): with `should_cache` false, each search for a library method implementation lexes and parses every module's source again (`codegen/llvm/core/generic_instantiate_impl.cpp:813-882`). `GlobalModuleCache::should_cache` uses the same test (`types/module.cpp:526-539`).
- FACT (debug logs `.sandbox/perf_{tiny_r1,json_cold,hm_cold}.jsonl`): 184 lines "Not in local impls, searching 63 modules", no "AST cache hit" line. Tiny file: 54 searches of about 86 ms = 4,660 ms of about 7,300 ms spent on library bodies. `json.test.tml`: 7,294 of 11,494 ms.
- FACT (same logs): `--suite=core/str` (33 files, fast-path on by default): 2 passed, 31 failed, 24 compile errors, all `[K001] use of undefined value '@tml_N4core3str...'`; 53.1 s and 52.4 s. The July document reported 33/33.
- HYPOTHESIS: the manifest comment causes both, and every number in file 01 was taken in this degraded state. The fast-path was enabled on 2026-07-18 (0f56cdd0) and lost its bodies 32 hours later; every run of 32 files or more, the full run included, takes it by default.

## 1. Fast-path controls, cache layers, cold runs

- FACT: the only control is the environment variable `TML_STDLIB_FASTPATH=1|0` (`testing/testing_compile_parallel.cpp:78-95`); default on at 32 files or more, never with coverage. Identical inputs in both arms; the log names the arm taken.
- FACT: the bootstrap is per process and cannot be saved (raw pointers into the in-process AST cache, `compiler/include/codegen/llvm/llvm_ir_gen.hpp:334-340`). Measured today: 39.5, 41.4, 41.1 s.
- FACT: `--no-cache` skips only the result cache; `no_cache` is copied into the compile config (`testing/testing_coordinator.cpp:816,1330`) and never read.
- FACT: when fast-path state exists the compiler turns the incremental cache off (`testing/testing_compile.cpp:605-612`) and deletes all of `obj_cache` (`testing/testing_compile_parallel.cpp:96-107`). The on-arm is always cold and destroys a cache by design; the timing run copied `obj_cache` to `.sandbox/` first and back afterwards (`.sandbox/perf_audit.txt`: 274 earlier objects intact).
- Cold off-arm without deleting anything: (a) a file this binary never compiled; (b) the same folder under another spelling of its path (`cd /e/hivellm/tml`), since the absolute path is in the keys; measured equal to (a) (10,729 against 10,636 ms) and repeatable with a new spelling. Proof in each log: `incr: GREEN=0 RED=1` and `[obj-cache] ... exists=0 hit=0`. Not feasible: `tml cache invalidate <file>` rewrites `incr/incr.bin`; the live file is `incr.<hash>.bin` (`cli/commands/cmd_cache.cpp:663`, `query/query_incr.cpp:844-857`).

## 2. Binary provenance, optimised build, cost of a compiler edit

- FACT: debug `tml_compiler.dll` is dated 2026-07-24 22:26:11; no source under `compiler/` or `lib/` is newer, the 19 uncommitted compiler files included. It is a build of the working tree, not HEAD.
- FACT: `build/release` dates from 2026-07-17 (v0.3.67). A release build through `scripts/build.bat` writes beside debug (lines 158-159), replaces those binaries, and kills `tml.exe`, `tml_daemon.exe` and `tml_mcp.exe` (191-197).
- FACT: both configurations use `build/debug/cache` (`testing/testing_coordinator.cpp:1044-1045`). The first run of a different compiler binary deletes every cached suite EXE (`testing/testing_test_cache.cpp:560-585`) and refuses the incremental file (`query/query_incr.cpp:444-450`), as any rebuild does; switching binaries therefore gives cold runs.
- FACT (recorded in `.ninja_log`): clean release build, 512 steps, 107.8 s wall on 2026-07-17, without configure and the tools step. ESTIMATE: 3 to 5 minutes in all; it fits the hour.
- FACT (recorded): one object takes a median 4.2 s in debug, 6.6 s in release; the DLL link about 2 s in both. Matched edit cost is measurable (re-stamp one source file, build each configuration); the recorded times suffice for now.

## 3. Routing, and what the fast-path changes

- FACT: 2,007 test files; 1,989 import `test` and 8 import only `core`. Either import selects the AST generator (`query/query_core.cpp:803-811, 1008-1009`): 1,997 of 2,007 = 99.5% as a floor, counted by import line.
- FACT: the fast-path lives in `compiler/src/testing/`; no user build uses it. It builds no library object (`testing/testing_compile.cpp:445-452, 1105`). Each test object still gets its own internal-linkage copy of every library body it references, plus its generic instantiations. Only the per-file registration of types and signatures is skipped; a snapshot taken from `compiler/runtime/test_bootstrap.tml` is restored instead. `library_decls_only` is never true (`testing/testing_compile_parallel.cpp:291`).
- Correction: "library code generated once per artifact" describes the unbuilt F-007 design. The existing path's risks: registration from another module set than a user build, restore defects, silent loss of bodies (today's state).
- Deliberate failure: a scratch copy under `.sandbox/` with one false assertion, run with `cwd=.sandbox`. The link fails from that folder, so it proves a non-zero exit only.
- Restoring a tracked file: put the original text back with the editor; `git diff -- <file>` must print nothing. No `checkout`, `restore` or `stash`.

## 4. Instrumentation and corrections

- Without a build: `--profile` (per suite), JSON log timestamps per stage, `[IMPL_INST]` debug lines, `incr` GREEN/RED. Tracy is compiled out; `xperf` is installed but the shell is not elevated.
- CRC against `tests.json`: not separable. The hash (`testing/testing_coordinator.cpp:1028`) and the load (1043-1061) fall between the same two log lines, 1.74-1.76 s apart. An outside CRC times another implementation; splitting needs a build.
- Corrections. The bootstrap is now measured: one file costs 43.3 s with it, 12.1 s without. A JIT removes the link (0.10-0.42 s per EXE) and process start, not test execution or IR generation. No release build was started or cancelled; 107.8 s is a July record.

## 5. Recommended experiment

E1: no build, about 12 minutes, one tracked file edited and restored.
1. Move the five comment lines of the root `tml.toml` to the top of the file, where consecutive comments are handled (`cli/builder/build_config.cpp:825-831, 915-920`).
2. Same debug binary, a fresh path spelling per cold run, flags `--no-cache --profile --log-filter=test=debug,build=debug,incr=debug --log-format=json --log-file=.sandbox/e1_<tag>.jsonl`, command `build/debug/bin/tml.exe test <target>`:
   - `compiler/tests/compiler/int_literal_inference.test.tml`, `TML_STDLIB_FASTPATH=0`
   - `lib/std/tests/json/json.test.tml`, `=0`
   - `--suite=std/json`, `=0`
   - `--suite=core/str --no-fail-fast`, default (on), then `=0`
3. Baselines: 10.7-12.1 s; 15.6 s; 107.0 s; 53.1 and 52.4 s with 2 of 33 passing.
4. Metrics: process wall, IR-generation ms per file, bootstrap ms, bodies captured, compile errors, tests passed.
5. Gates: cold proven in each log; same test names and outcomes in both `core/str` arms; `obj_cache` copied to `.sandbox/` and back around the on-arm.
6. Decision: the manifest is the cause if bodies captured exceeds 0 and `core/str` loses its undefined-value errors. The speed claim holds if the tiny file falls under 8 s. The fast-path earns its place at 33 files if on beats off by 25% or more.
7. Restore `tml.toml`. Keeping the repair is a repository change and belongs to the owner.

Fallback if E1 is refused: the optimised build (`cmd //c "scripts\\build.bat release"`, timed, then the tiny file and `std/json` cold on both binaries); it would describe the degraded state. RECOMMENDATION: no fast-path timing before E1; today it measures a broken path.

## 6. Predictions and provenance

- Measurements A (what IR generation is made of), B (rerun after an edit) and C (fast-path on and off, tiny file) were requested before this cycle and are complete: commands in `.sandbox/perf_runs.log`.
- My predictions for them: `llm-council/bench/2026-12-05-voice-b-predictions.md`, written at 02:19:15. A, B and a first C pair had run at 02:08-02:11 but were unreported: blind predictions, not ahead in time. Outcome: 7 held, 1 wrong (IR is 11,155 lines; I said 15,000-30,000), 1 unchecked. B: one edited assertion costs the full cold price, 13.5 s against 2.7-2.9 s.
- Predictions for E1, recorded at 02:43 in the same file before any repaired run: more than 3,000 methods captured; `core/str` compile errors from 24 to at most 2; tiny file 5.8-7.6 s (wrong at 9.5 s or more); `json.test.tml` 8.0-10.5 s; `std/json` 50-75 s; `core/str` on 55-80 s and 20-45% faster than off.
- The voices' fast-path predictions assumed a path that does not work today; they should be restated before E1 runs.
