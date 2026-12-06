**RECOMMENDATION:** Keep both events unresolved and keep gate locked. Diagnose preserved binaries before rebuilding; separate child termination, runner reporting, and test-program faults.

**HYPOTHESIS:** For intern, runner-associated delay during an armed watchdog interval leads competing explanations. For msgpack, known heap corruption makes fault handling and watchdog interaction leading suspects, but does not establish cause of termination.

## Evidence boundaries

**FACT — attachment 18, §§1.1, 2, 5:** Intern failed in two repaired runner runs and never in 710 direct runs. Runner runs rebuilt programs; direct runs reused preserved program or copies. Reference compiler had only one runner observation. These observations do not isolate runner behaviour or repair sensitivity.

**FACT — attachment 18, §§3.1, 3.3, 5:** Runner timeout text implies exit code 99 through reporting logic; raw child status and stderr were not retained. Runtime watchdog has only recorded runtime call terminating process with 99. Its ordinary function limit is 100 ms, while runner substitutes its own default 10000 ms into displayed message.

**FACT — attachment 18, §§2, 4:** Msgpack has identified double ownership/free faults. Direct whole-program runs catch heap corruption and continue; isolated files also show heap corruption. Later reported passes therefore cannot establish healthy execution.

**RECOMMENDATION:** Treat exit 99 as inferred historical evidence, not directly observed historical evidence. Attachment has no finding IDs for most observations; citations below use numbered sections. G-203 is cited only as reproduced in attachment 18.

## Competing mechanisms

### Intern

**HYPOTHESIS — preferred:** Runner launch, scheduling, or pipe-service behaviour delays execution while watchdog is armed. Ordinary execution may remain short while elapsed armed interval exceeds effective limit.

**HYPOTHESIS — competitor:** Shared start/done event protocol associates completion with wrong invocation under particular scheduling. Termination then need not mean current function exceeded its intended interval.

**HYPOTHESIS — competitor:** Generated program has intermittent fault or genuinely slow path, possibly repair-sensitive. Runner association could reflect different generated binaries, environment, or sampling rather than runner causation.

**FACT — strongest evidence against preferred mechanism, attachment 18, §§1.1, 2, 4:** Failure also occurred with only intern program under runner. Intern has no print calls, and preserved failing binary completed direct concurrent stress without exit 99. This weakens explanations requiring batch competition or heavy intern output.

**FACT — attachment 18, §3.3:** Runner duration includes delay until coordinator notices termination. It is not measurement of function execution or armed watchdog interval.

**RECOMMENDATION:** Do not attribute watchdog firing to runner duration alone. A late observation of already-ended child cannot explain earlier child-side termination.

### Msgpack

**HYPOTHESIS — preferred:** Heap corruption or its handling delays execution or disrupts completion/cancellation during armed interval. Runner conditions expose interaction.

**HYPOTHESIS — competitors:** Runner-associated delay independently trips watchdog; watchdog event association fails independently of corruption; corrupted state causes another termination path.

**FACT — strongest evidence against preferred mechanism, attachment 18, §§1.2, 2:** Heap corruption recurred without exit 99 in isolated runner repeats and 800 direct runs. Corruption alone is therefore insufficient as an observed explanation.

**FACT — attachment 18, §§2, 6:** Preserved msgpack executable came from added run, not original repaired batch D termination. Reproducing it cannot establish byte-identical reproduction of historical D event.

**RECOMMENDATION:** Keep known msgpack memory fault separate from unexplained termination. Neither use fault to dismiss termination nor use successful watchdog avoidance to excuse fault.

## Bounded experiment: preserved-binary launch pair

**RECOMMENDATION:** Set one-hour wall budget for this experiment, including harness work. These repeat counts and thresholds are proposed design choices, not measured facts.

### Baseline and preparation

**RECOMMENDATION:** On owner machine, from project root, record unchanged compiler, test binaries, source state, environment, working directory, and tool commands. Do not invoke `--no-cache`, rebuild programs, or overwrite preserved binaries during this pair.

**RECOMMENDATION:** Use following PowerShell commands to create local evidence folder and capture baseline. Stop if folder already exists, avoiding evidence overwrite.

```powershell
$ErrorActionPreference = 'Stop'
$out = Join-Path (Get-Location) 'docs\analysis\general-review-2026-12\gate-event-diagnosis'
if (Test-Path $out) { throw "Evidence directory already exists." }
New-Item -ItemType Directory -Path $out | Out-Null

git rev-parse HEAD | Set-Content "$out\head.txt"
git status --porcelain=v1 | Set-Content "$out\status.txt"
git diff --binary | Set-Content "$out\working-tree.diff"

Get-ChildItem Env: | Sort-Object Name |
    Format-List * | Out-File "$out\environment.txt"
Get-Location | Out-File "$out\cwd.txt"

$bins = @(
    'build\debug\cache\tests\std_intern.exe',
    'build\debug\cache\tests\std_msgpack.exe'
)
$bins | ForEach-Object {
    Get-Item $_ | Select-Object FullName, Length, LastWriteTimeUtc
} | Export-Csv "$out\programs.csv" -NoTypeInformation
Get-FileHash -Algorithm SHA256 -Path $bins |
    Export-Csv "$out\program-hashes.csv" -NoTypeInformation

Get-ChildItem build -Filter tml.exe -Recurse -File |
    ForEach-Object { Get-FileHash -Algorithm SHA256 $_.FullName } |
    Export-Csv "$out\compiler-candidates.csv" -NoTypeInformation
```

**FACT — attachment 18, §6:** Dossier supplies only abbreviated hashes: compiler `59f396b9...`, intern `d89e9235...`, msgpack `6dc0c028...`. Full hashes and exact compiler executable path are unavailable here.

**RECOMMENDATION:** B must identify compiler matching recorded candidate, retain its full SHA-256 and absolute path, and capture version/help output before using it. Do not invent full hashes or assume first discovered executable is correct.

### Cheapest separating pair

**RECOMMENDATION:** First inspect existing scratch tools and runner entry points for reusable launch-only support. If absent, request local diagnostic Python harness at:

```text
docs/analysis/general-review-2026-12/gate-event-diagnosis/launch_pair.py
```

**RECOMMENDATION:** Harness must run exact same executable bytes and `--run-all` arguments in alternating paired arms:

- **Direct arm:** Existing scratch-tool launch behaviour, with independently drained stdout and stderr.
- **Runner-launch arm:** Actual launch flags, job handling, pipe servicing, and coordinator sleep behaviour copied from inspected source without intentional changes.

**RECOMMENDATION:** Match working directory, stdin, full environment, and runner-derived `PATH` across arms. Record deliberate departures from historical direct launch. This removes environment as competing variable for this pair.

**RECOMMENDATION:** Harness is diagnostic runner surrogate, not gate runner and not user-program build path. Its advantage is unchanged child bytes; its limitation is absent compiler-parent and recent-build effects. Negative surrogate result does not clear actual runner.

**RECOMMENDATION:** Give proposed harness following exact interface; these commands become runnable only after B supplies and checks harness:

```powershell
python docs\analysis\general-review-2026-12\gate-event-diagnosis\launch_pair.py `
  --program build\debug\cache\tests\std_intern.exe `
  --pairs 12 --alternate-order --wall-budget-seconds 1200 `
  --output docs\analysis\general-review-2026-12\gate-event-diagnosis\intern `
  -- --run-all

python docs\analysis\general-review-2026-12\gate-event-diagnosis\launch_pair.py `
  --program build\debug\cache\tests\std_msgpack.exe `
  --pairs 12 --alternate-order --wall-budget-seconds 1200 `
  --output docs\analysis\general-review-2026-12\gate-event-diagnosis\msgpack `
  -- --run-all
```

**RECOMMENDATION:** Stop launching further pairs after first informative discordant pair or budget exhaustion. Budget expiration during child execution must produce explicitly labelled diagnostic abort, never watchdog classification.

**RECOMMENDATION:** Capture per invocation:

- Full executable hash, argv, environment, working directory, arm, launch order.
- Raw stdout and stderr separately, without replacing child text.
- Raw unsigned exit status and hexadecimal form.
- Launch, resume, pipe-read, process-exit observation timestamps; elapsed-time clock identity.
- Effective function limit where observed, otherwise source-derived limit labelled as such; runner option separately.
- Every JSON event, file start, outcome, and uncompleted file.
- Missing outcome as missing; no implicit pass.
- Pipe byte counts and service gaps, without interpreting gaps as blocked writes.

**RECOMMENDATION:** Preserve initial `--run-all` process accounting separately from any subsequent `--test-index=N` execution. Do not merge retries into uninterrupted program outcome.

### Prediction and decisions

**HYPOTHESIS — qualitative prediction:** Intern runner-launch arm will show greater launch-to-observation delay. If runner launch/service mechanics suffice, termination should favour that arm. Msgpack memory failures should remain visible in both arms; watchdog termination need not reproduce.

**RECOMMENDATION:** One runner-only exit 99 establishes runnable discriminator, not statistical rate estimate. Equal or direct-only failures change priority toward shared watchdog/program behaviour. No exit 99 in planned pairs leaves termination unresolved and weakens sufficiency of surrogate launch mechanics.

**RECOMMENDATION:** If discriminator appears, spend remaining budget on one paired change: preserve runner launch/job behaviour but use independent pipe draining. Disappearance suggests pipe-service involvement; persistence argues against pipe servicing as sufficient cause. Neither result alone attributes termination.

## Separate diagnostic instrumentation experiment

**RECOMMENDATION:** Run only after launch pair, under separate one-hour budget. Instrumentation is separately reported diagnostic work, not runner fix, runtime repair, enum change, or gate evidence.

**RECOMMENDATION:** Cheapest first change captures actual runner child output/status before timeout substitution and records process/file accounting before retry. Check existing `--verbose` and `--log` first; their sufficiency is unverified in dossier.

**RECOMMENDATION:** If rebuild required, use only `scripts\build.bat` with arguments verified from local script. Record exact invocation, build log, source diff, compiler SHA-256, generated program hashes, and all changed files. Existing attachments do not justify inventing build arguments.

**RECOMMENDATION:** Attribution needs additional trace points, not merely more stderr:

- Function identity and invocation sequence; configured timeout.
- Test-thread arm, function entry/return, done signal, panic/crash cancellation.
- Watchdog start-wait return, sampled timeout, done-wait entry/result, and fatal branch.
- Caught exception code, cancellation entry/exit, and handler completion.
- Runner launch/resume, pipe service, child exit, and retries.

**RECOMMENDATION:** Use preallocated diagnostic records outside child stdout/stderr pipes. Record timestamps, thread identity, event-operation results, and existing state observations. Do not alter synchronization protocol or use diagnostic sequence IDs to control it.

**HYPOTHESIS:** Instrumentation can alter scheduling and hide race. Instrumented non-reproduction cannot disprove original event.

**RECOMMENDATION:** To distinguish slow execution, descheduling, and blocked output, B must verify available local tracing/debugging tool can capture thread scheduling or stacks at relevant interval. Without such evidence, report “armed interval exceeded; location unknown,” not “pipe deadlock” or “CPU starvation.”

**RECOMMENDATION:** Attribute watchdog termination only when trace links watchdog timeout branch to process exit and active invocation. Attribute protocol fault only when trace demonstrates incorrect completion association or timeout after completed invocation. Attribute corruption interaction only when trace places fault handling/cancellation inside implicated interval; temporal proximity alone remains correlation.

## Repair sensitivity, final classifications, next request

**FACT — attachment 18, §§5–6:** Reference executable was not preserved, and no reference compiler binary exists. Existing evidence cannot supply same-input reference/repaired binary pair.

**RECOMMENDATION:** Defer reference rebuild until discriminator exists. Later repair comparison must hold source inputs, command, environment, and launch arm constant, build only through approved script, preserve unrelated changes, and remain separate bounded experiment. No library repair, enum edit, commit, or push belongs in current diagnosis.

**RECOMMENDATION:** Current classifications:

- **Intern:** Unexplained runner-associated event, consistent with child watchdog termination; historical raw status absent.
- **Msgpack:** Confirmed memory-faulting program with separate unexplained termination; later outcomes after caught corruption remain invalid gate passes.
- **Neither reproduced:** Unresolved, not cleared.
- **Diagnostic abort or missing outcome:** Incomplete evidence, not pass.

**RECOMMENDATION:** Next code request to B is preserved-binary launch harness plus raw accounting, not behavioural fix. Deliver runnable harness, exact commands, full hashes, paired raw outcomes, and explicit list of unsupported historical conditions.

**RECOMMENDATION:** Change preferred explanation when matched direct runs reproduce termination, runner-like launches fail to reproduce while actual runner does, or traces identify completed-function watchdog timeout, fault-handler delay, blocked output, or slow test execution. Until then, preserve competing mechanisms and locked gate.
