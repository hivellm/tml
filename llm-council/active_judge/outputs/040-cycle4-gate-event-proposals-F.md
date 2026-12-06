I favor runner-launch environment or scheduling interaction for `std_intern`, not enum repair. I favor watchdog firing during heap-corruption handling for `std_msgpack`, but current record cannot prove either mechanism.

**FACT — file 18, sections 1.1, 2, 3.1, 3.3.** Both gate texts map to runner handling of process exit code 99; runtime has one such termination path, watchdog `TerminateProcess(..., 99)`. Actual exit code and program stderr under runner were not retained.

**FACT — file 18, sections 1.1, 2, 5.** `std_intern` ended under runner in repaired D and repeat 3, passed in two isolated runner repeats, and had zero exit-99 results in 710 direct starts. Direct test work reported 3,000 to 5,000 microseconds. Runner records only whole-program time.

**FACT — file 18, sections 1.2, 2, 4, G-203.** `std_msgpack` has deterministic double-free behavior in file 0. It produced caught heap corruption in isolated repeats and direct runs, but one repaired-D batch showed timeout text for file 0. Caught heap corruption plus later file passes is not a pass.

**FACT — file 18, sections 2.1 and 5.** Runner and direct launch differ in parent, suspended launch, job object, pipe-drain loop, `PATH`, concurrent programs, compiler presence, and freshness of executable. No recorded experiment varied one difference alone.

## `std_intern`

**HYPOTHESIS — preferred mechanism.** Runner-style launch delays test main thread after watchdog arm for over 100 ms. Candidate causes: suspended/job launch behavior, runner parent pressure, pipe/event-loop interaction, inherited environment, or OS scheduling. This needs measurement. `basic.test.tml` has no print calls, so pipe fullness is weaker than launch or scheduling mechanisms.

**HYPOTHESIS — competing mechanism.** Runtime watchdog event protocol has race or stale-event defect. A normal fast test can falsely time out when `g_wd_start_event` and `g_wd_done_event` ordering crosses test boundaries.

**HYPOTHESIS — competing mechanism.** Freshly built executable or compiler-repair output differs from retained executable. Direct testing mostly used retained repeat-3 output or copies of it.

**FACT — file 18, sections 1.1, 2, 5.** Strongest evidence against preferred runner-launch mechanism: isolated runner repeat 3 failed while isolated repeats 1 and 2 passed, and one first run of a copied executable took 129 ms but passed. Thus neither batch concurrency nor process age alone is necessary or sufficient.

**RECOMMENDATION.** First run paired launch probe against existing `std_intern.exe`, same machine, same executable SHA-256, same `--run-all`, same working directory, and same effective `PATH` recorded for every launch. Run 20 plain launches and 20 runner-faithful launches. Runner-faithful means `CREATE_SUSPENDED | CREATE_NEW_PROCESS_GROUP`, job object with `JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE`, runner-style stdout/stderr pipes, resume after job assignment, and runner-style 5 ms pipe polling. Do not rebuild program.

**RECOMMENDATION.** Use fixed diagnostic files inside existing project build-output location, not temporary directory. Per launch record: executable full SHA-256; `tml.exe` full SHA-256 if used; command line; working directory; full effective `PATH`; launch flags; job settings; raw stdout; raw stderr; exit code; wall elapsed time; resume timestamp; first byte and last byte from each pipe; process-exit observation timestamp; JSON event lines; per-file accounting.

**RECOMMENDATION.** Decision threshold: one confirmed exit code 99 in runner-faithful launches and zero in matched plain launches supports runner-launch interaction. One confirmed exit code 99 in plain launches supports runtime/program mechanism instead. Zero code-99 results in both arms leaves event unresolved; do not call it pass. Stop after 20 paired launches unless a code-99 result occurs earlier. This is bounded and should fit within one hour because it uses existing built program, not `tml test` rebuilds.

**QUALITATIVE PREDICTION.** If preferred mechanism holds, code 99 appears only or mainly in runner-faithful arm. Raw stderr contains watchdog fatal text. Last stdout JSON event identifies file, but not necessarily individual `@test`.

## `std_msgpack`

**HYPOTHESIS — preferred mechanism.** File-0 double free enters caught heap-corruption path; one batch delayed completion long enough for watchdog to kill process. This explains timeout text and known corruption without treating later-file execution as success.

**HYPOTHESIS — competing mechanism.** Watchdog event race is independent of heap corruption. File 0 was only file active when process died.

**HYPOTHESIS — competing mechanism.** Runner falsely attributes timeout to file 0 after another failure. This is weaker because runner assigns code-99 text to started file lacking an outcome, but raw event output was discarded.

**FACT — file 18, sections 1.2, 2, 5.** Strongest evidence against heap-corruption-delay mechanism: isolated `std_msgpack` runs repeatedly hit same heap corruption without watchdog termination, including 800 direct runs. The batch timeout occurred once only. No measurement identifies active test function, fault-handling duration, or concurrent work at time of termination.

**RECOMMENDATION.** Use same paired probe design on existing `std_msgpack.exe`, with `--run-all`, then separately `--test-index=0`. Run 20 matched plain and runner-faithful launches for each command. Classify every run separately as: exit 99; caught heap corruption with exit 1; other crash; clean exit 0; or missing/invalid output. Do not classify exit 1 with later-file passes as pass.

**RECOMMENDATION.** Add diagnostic-only watchdog tracing, separately reported and not merged as repair. Gate it with environment variable `TML_WD_PROBE=1`. Build only through:

```bat
scripts\build.bat
```

Instrumentation must not change limit, event ordering, runner behavior, library code, enum code, or test outcome handling. It must emit to captured stderr:

```text
WD set-limit timeout_ms=<value> qpc=<value>
WD arm sequence=<value> qpc=<value>
WD wait-start sequence=<value> qpc=<value>
WD wait-done sequence=<value> timeout_ms=<value> qpc=<value>
WD done sequence=<value> qpc=<value>
WD timeout sequence=<value> qpc=<value>
WD terminate exit_code=99 sequence=<value> qpc=<value>
```

**RECOMMENDATION.** Add runner diagnostic tee only under separate gate, for example `TML_RUNNER_PROBE=1`. Tee raw pipe bytes before event parsing. Record process creation, job assignment, resume, each pipe read, exit observation, and final parsed file state. Keep normal behavior unchanged when variable absent. This is diagnostic work, not runner fix.

**RECOMMENDATION.** Attribution threshold for `std_msgpack`: call watchdog termination proven only when raw stderr contains `WD timeout` followed by `WD terminate exit_code=99`, and process exit code is 99. Call heap-corruption involvement supported only when raw stdout/stderr shows file-0 start plus corruption report before watchdog timeout. If watchdog trace shows arm but no timeout/terminate record, do not attribute exit 99 to watchdog until trace loss is explained.

**QUALITATIVE PREDICTION.** If heap-corruption handling causes termination, `--test-index=0` shows corruption before timeout in failing runner-faithful run, and watchdog interval from `WD arm` to `WD timeout` exceeds configured 100 ms. If watchdog race causes it, timeout may occur without a matching long fault-handling interval and may appear in `std_intern`.

## Same-machine baseline and command set

**RECOMMENDATION.** Before probes, create manifest from existing artifacts:

```bat
Get-FileHash build\debug\cache\tests\std_intern.exe -Algorithm SHA256
Get-FileHash build\debug\cache\tests\std_msgpack.exe -Algorithm SHA256
Get-FileHash build\debug\tml.exe -Algorithm SHA256
git rev-parse HEAD
git status --short
```

**FACT — file 18, section 6.** Known partial hashes are `std_intern.exe` `d89e9235...`, `std_msgpack.exe` `6dc0c028...`, and v0.3.96 `tml.exe` `59f396b9...`. Full hashes are required in probe report; attachment does not provide them.

**RECOMMENDATION.** Direct baseline commands:

```bat
build\debug\cache\tests\std_intern.exe --run-all
build\debug\cache\tests\std_msgpack.exe --run-all
build\debug\cache\tests\std_msgpack.exe --test-index=0
```

Probe must invoke these exact program arguments in both arms. It must preserve raw output rather than replace it with runner summary.

**RECOMMENDATION.** After existing-binary probes, run at most one instrumented normal runner reproduction per event:

```bat
tml test --filter=lib/std/tests/intern/basic.test.tml --no-cache --no-fail-fast --no-color --test-threads=1
tml test --filter=lib/std/tests/msgpack/ --no-cache --no-fail-fast --no-color --test-threads=1
```

This tests fresh-build/compiler-parent path. It is not same-binary comparison, so report it separately. Record rebuilt program SHA-256 and compiler SHA-256. Do not infer repair sensitivity from it alone.

## Classification and next code request

**RECOMMENDATION.** Current classification: `std_intern` is unresolved probable watchdog termination under runner conditions. `std_msgpack` is unresolved watchdog termination coincident with known file-0 heap corruption. Neither is enum-repair evidence. Neither is closed by direct-run passes.

**FACT — file 18, sections 1 and 6.** v0.3.95 has one runner pass, no retained binary, and no isolated rate measurement. Repair sensitivity is unmeasured.

**RECOMMENDATION.** Concrete next code request to voice B: add gated watchdog and runner raw-pipe probe only; build with `scripts\build.bat`; make no repair commit or push; run paired existing-binary probe; return manifest, exact commands, full hashes, raw stdout/stderr, exit status, elapsed time, effective limit, launch timestamps, watchdog trace, and per-file accounting.

**RECOMMENDATION.** Evidence changing position: code 99 in plain direct arm changes `std_intern` preference toward runtime/program defect. `WD timeout` after file-0 corruption changes `std_msgpack` preference toward corruption-delay mechanism. Missing watchdog termination trace with reliable captured stderr changes both toward runner classification or instrumentation defect. A clean, independently verified v0.3.95-versus-v0.3.96 same-launch comparison could establish repair sensitivity; current record cannot.
