**RECOMMENDATION:** Treat both events as unexplained process terminations consistent with watchdog exit, not established runner timeouts or enum regressions. Prefer a same-binary, runner-versus-direct comparison before rebuilding anything; keep the gate locked and classify `std_msgpack` heap corruption independently of its termination.

## Evidence boundary

**FACT — file 18, §§3.3 and 5:** Exit code 99 for the two gate events is inferred from runner-generated text. Raw child output and raw exit status were not retained. The displayed 10000 ms comes from the runner’s option, not the test program’s watchdog.

**FACT — file 18, §§3.1 and 4:** Both `intern` test functions use the ordinary 100 ms watchdog limit. Runtime code has one identified call that terminates with code 99. Its watchdog waits on reusable start/done events.

**FACT — file 18, §§1.1, 2 and 2.1:** The failed `std_intern` executable subsequently avoided code 99 in direct launches. Those launches changed several conditions together. They do not isolate runner code, environment, compilation activity, launch freshness, or pipe servicing.

**FACT — file 18, §§2 and 4:** `std_msgpack` has independently reproduced heap corruption and a double-free finding, cited there as file 16, G-203. Passing later files after caught corruption does not establish an intact process.

**RECOMMENDATION:** Cite file 18 by section because attachment supplies no finding IDs for these events. Do not promote its inferred exit statuses to measured facts.

## Competing mechanisms

### `intern/basic`

**HYPOTHESIS — preferred:** Runner-associated conditions cause the watchdog’s wait to expire without establishing that the test function itself consumed the limit. Candidate conditions include delayed test-thread progress, output/flush stalls, or watchdog start/done sequencing. These remain distinct mechanisms until traced.

**HYPOTHESIS — competitor:** Test-program or generated-code behavior intermittently stalls or corrupts state. Runner launch conditions expose it more often; runner code need not be defective.

**HYPOTHESIS — competitor:** Fresh-build execution or environment differences matter more than runner execution itself. A repaired-compiler sensitivity remains possible.

**FACT — strongest evidence against a simple runner-load explanation, file 18, §§1.1 and 3.3:** A single-program repeat also failed. Batch competition from other test programs is therefore unnecessary.

**FACT — strongest evidence against treating total elapsed time as test duration, file 18, §§1.1 and 2:** A reference runner pass lasted 1,562 ms, while directly measured file execution took 3,000–5,000 microseconds. Existing elapsed measurements cover different boundaries.

**HYPOTHESIS — strongest challenge to the preferred mechanism:** Lack of direct failures may reflect an untested trigger rather than runner behavior. Existing direct runs cannot eliminate input-environment or generated-code sensitivity.

### `std_msgpack`

**HYPOTHESIS — preferred:** Termination involves the already-corrupt test process, potentially through delayed fault handling, output activity, damaged state, or watchdog sequencing during exceptional exit. This does not establish that corruption caused termination.

**HYPOTHESIS — competitor:** The termination mechanism is independent of heap corruption and shared with `intern`, such as runner-associated delay or watchdog behavior.

**FACT — strongest evidence against corruption being sufficient, file 18, §§1.2 and 2:** Repeated heap-corrupting executions did not reproduce the termination, including direct executions that consistently failed with exit code 1.

**FACT — file 18, §5:** The failing batch did not record the active test function, fault-handling duration, or concurrent programs. No causal ordering between corruption and watchdog termination was measured.

## Experiment A: preserve binaries and pair launch paths

**RECOMMENDATION:** Bound this experiment to one hour, including harness work. Do not rebuild test programs, change limits, repair libraries, alter enums, or rerun the full suite. If existing runner code cannot launch retained programs within that budget, deliver the direct baseline and the narrowly scoped diagnostic code request rather than substitute a rebuild comparison.

### Runnable direct baseline

**RECOMMENDATION:** Run from repository root. This creates only project-local diagnostic output, records complete executable hashes, preserves raw streams, and performs four direct launches per retained program. The harness deadline is separate from both existing test limits; reaching it means “diagnostic deadline,” not “test timeout.”

```powershell
New-Item -ItemType Directory -Force `
  docs/analysis/general-review-2026-12/open-gate-diag | Out-Null

@'
import hashlib, json, os, pathlib, subprocess, time

root = pathlib.Path.cwd()
out = root / "docs/analysis/general-review-2026-12/open-gate-diag"
cache = root / "build/debug/cache/tests"

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

compilers = sorted((root / "build").rglob("tml.exe"))
manifest = {
    "cwd": str(root),
    "compilers": [{"path": str(p), "sha256": sha(p)} for p in compilers],
    "programs": [],
    "inherited_PATH": os.environ.get("PATH", ""),
    "TML_environment": {
        k: v for k, v in os.environ.items() if k.startswith("TML_")
    },
}
for name in ("std_intern.exe", "std_msgpack.exe"):
    p = cache / name
    manifest["programs"].append({"path": str(p), "sha256": sha(p)})
(out / "manifest.json").write_text(json.dumps(manifest, indent=2))

for name in ("std_intern.exe", "std_msgpack.exe"):
    p = cache / name
    for repeat in range(1, 5):
        stem = out / (p.stem + ".direct." + str(repeat))
        env = os.environ.copy()
        env["PATH"] = str(cache) + os.pathsep + env.get("PATH", "")
        started = time.perf_counter()
        proc = subprocess.Popen(
            [str(p), "--run-all"], cwd=root, env=env,
            stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        deadline = False
        try:
            stdout, stderr = proc.communicate(timeout=60)
        except subprocess.TimeoutExpired:
            deadline = True
            proc.kill()
            stdout, stderr = proc.communicate()
        elapsed = time.perf_counter() - started
        stem.with_suffix(".stdout.bin").write_bytes(stdout)
        stem.with_suffix(".stderr.bin").write_bytes(stderr)
        record = {
            "argv": [str(p), "--run-all"],
            "sha256": sha(p),
            "exit_status": proc.returncode,
            "elapsed_seconds": elapsed,
            "harness_deadline_seconds": 60,
            "harness_deadline_reached": deadline,
            "watchdog_limit_ms_from_source": 100,
            "runner_launch": False,
            "PATH": env["PATH"],
        }
        stem.with_suffix(".json").write_text(json.dumps(record, indent=2))
'@ | Set-Content -Encoding UTF8 `
  docs/analysis/general-review-2026-12/open-gate-diag/direct_baseline.py

python docs/analysis/general-review-2026-12/open-gate-diag/direct_baseline.py
```

**RECOMMENDATION:** Before running, verify that expected output files do not already exist; preserve earlier evidence instead of overwriting it. Parse raw JSON events afterward into per-file start, outcome, reported duration, and missing-outcome records. Keep raw bytes authoritative.

**FACT — file 18, §6:** Attachment gives only abbreviated compiler and program hashes. Complete hashes cannot be supplied from this dossier. Manifest must record them, and B must identify which compiler path is actually used rather than choose among discovered binaries silently.

### Same-input runner pair

**RECOMMENDATION:** B should first inspect existing logging options and retained-program launch support. If insufficient, add a separately reported diagnostic entry point that:

- Accepts an explicit existing executable without compilation or cache substitution.
- Calls existing runner launch, pipe-drain, completion, and result-accounting code unchanged.
- Records child PID, exact arguments, working directory, complete environment, raw exit status, raw streams, and timestamps.
- Preserves raw output before runner result synthesis.
- Records pipe-read timing, bytes read, launch return, resume, process-exit detection, and any parent-requested termination.

**RECOMMENDATION:** This is diagnostic runner instrumentation, not a runner fix. Build compiler changes only through `scripts\build.bat`. B must derive exact diagnostic invocation and build arguments from this tree, then include those commands and resulting compiler hash in the report; do not invent an existing CLI option.

**RECOMMENDATION:** Pair four launches per mode and per executable, alternating order. Both modes must use identical executable hash, arguments, working directory, environment—including runner-equivalent `PATH`—and output-retention policy. Record ambient machine activity; do not introduce artificial load initially.

**RECOMMENDATION:** The diagnostic runner path differs from ordinary `tml test` by omitting compilation and selecting a retained executable. Justification: isolate execution from rebuild and binary differences while retaining production launch/drain code. Report that difference explicitly. Failure to reproduce does not clear ordinary runner execution.

**HYPOTHESIS — pre-result prediction:** `intern` will show greater runner-path delay, with direct launches avoiding code 99; `msgpack` will retain corruption failures in both modes. A direct `intern` code-99 termination contradicts runner exclusivity. No runner/direct difference in this bounded sample leaves the preferred mechanism unsupported, not disproved.

**RECOMMENDATION — decision thresholds:** One retained raw termination is enough to trigger attribution work. Zero terminations in all planned pairs means “not reproduced.” Stop there; do not expand into endless repeats. A measured child status other than 99 contradicts watchdog attribution for that new event and requires classification by its actual status.

## Experiment B: attribute termination, not merely launch association

**RECOMMENDATION:** Run only if Experiment A captures termination, or if its diagnostic work fits inside a separate one-hour cap. Preserve the original baseline binaries. Do not change timeout values or synchronization logic.

**HYPOTHESIS:** Existing machine-local debugger or tracing tools may expose thread waits, exceptions, and the termination call without changing runtime code. B must verify available tools, actual toolchain support, and usable capture commands before relying on this route.

**RECOMMENDATION:** First request a trace or debugger capture containing:

- Termination call site and calling thread.
- Test-thread stack when termination occurs.
- Active file and test function.
- Exception ordering, including caught heap corruption.
- Thread execution/wait intervals around watchdog expiry.
- Parent process actions during the same interval.

**RECOMMENDATION:** If existing tools cannot supply attribution, request narrowly scoped runtime instrumentation as a last resort. Its necessity is observing watchdog state unavailable from runner logs. Any C/C++ runtime change must be diagnostic-only, separately reported, built through `scripts\build.bat`, and excluded from repair acceptance.

**RECOMMENDATION:** Record monotonic timestamps, thread IDs, test-function identity, arm generation, start/done signals, wait begin/result, normal return, cancellation, exception entry/exit, and the actual termination call. Record effective watchdog value when read by the watchdog, not merely its source default. Prefer bounded preallocated trace storage; document how trace collection perturbs execution.

**RECOMMENDATION:** Do not use diagnostic generation IDs to change synchronization. Record only. Compare instrumented and uninstrumented behavior; disappearance under instrumentation leaves original event unresolved.

**RECOMMENDATION — attribution thresholds:**

- Classify **watchdog termination observed** only with captured watchdog call evidence, not code 99 alone.
- Classify **test progress exceeded active limit** only when timing and thread evidence show the active invocation remained unfinished across that limit.
- Classify **watchdog protocol defect supported** only when a trace associates expiry with the wrong invocation, or otherwise demonstrates inconsistent start/done handling.
- Classify **output stall supported** only when the test thread is observed blocked in output handling across the relevant interval and runner servicing evidence matches.
- Classify **corruption-related termination supported** only with causal trace evidence connecting damaged execution or fault handling to expiry. Corruption occurring earlier is insufficient.
- Otherwise classify **termination reproduced; mechanism unresolved**.

## Repair sensitivity and final disposition

**FACT — file 18, §§5–6:** Reference compiler has only one recorded runner pass for `intern`; its executable was not retained. Runner/runtime sources match across compared compilers, while the repair changes code generation.

**RECOMMENDATION:** Do not spend the first hour reconstructing reference compiler. If retained-program pairing fails to reproduce but fresh-build execution remains suspect, request a separate bounded reference-versus-repaired build comparison with identical launch conditions and complete artifact hashes. Build only through `scripts\build.bat`; stop at the time cap. No repair, enum change, commit, or push.

**RECOMMENDATION — evidence changing position:** Move toward test/generated-code cause if direct launches reproduce with matching environment and traces locate the fault inside test execution. Move toward runner cause if the same binary repeatedly diverges by launch mode and traces identify parent-induced delay or blocked output. Move toward repair sensitivity only after matched reference/repaired evidence; current observations do not establish it.

**RECOMMENDATION — deliverable:** B should return exact commands, source revision and diagnostic diff, complete compiler/program hashes, paired raw artifacts, per-file accounting, effective limits, classification for each event, and one next code request selected by captured evidence. Until then: `intern` remains unexplained termination; `msgpack` remains confirmed corruption plus unexplained termination. Missing outcomes and passes after caught heap corruption remain non-passes.
