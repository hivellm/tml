# Cycle 6, stage B1: the preparation (request 060)

Recorded 2026-12-06 between 05:56 and 06:12, by voice B. Preparation only: no B1 run, no B2,
C or D, and `tml.exe` was never started. One build of the fixture target, two ordinary runs
of the fixture's own cases, one check of the six roles against the oracle, one install and
restore round trip without a run. Scratch files only in `.sandbox/` (single files, no new
folder). Nothing committed or pushed. The protocol is `2026-12-06-cycle6-protocol-proposal.md`
section 1; the facts behind it are in `2026-12-06-cycle6-feasibility.md`.

## 1. Timeline

| Time | Step | Result |
|---|---|---|
| 05:56:36 | identity manifest "before" | 61 entries; cache folder 494 files |
| 05:57-06:00 | an agent edits the fixture, one build of `tml_process_tests` | build exit 0: one file compiled, one link |
| 06:01:01 | manifest "after_build" | 3 entries differ: the fixture's source, program and symbol file |
| 06:03:56 | oracle written | 6 roles x 3 modes, 36 stream files, index `530b1de7...` |
| 06:05:59 | roles against the oracle (copies in `.sandbox`, removed) | 18 of 18 equal |
| 06:06:07-06:06:18 | fixture's own cases, default rule (old) | 18 of 21 pass, the 3 timing cases fail |
| 06:06:32-06:06:36 | fixture's own cases, `TML_EXPERIMENT_POLL_ARM=w0` | 21 of 21 pass |
| 06:06:47-06:06:49 | install, status, restore (no run) | restored: true |
| 06:06:49 | `run` without an authorisation argument | refused, nothing started |
| 06:06:58 | manifest "after" | the same 3 entries differ; nothing else |

## 2. The fixture change

File `compiler/tests/testing/testing_process_drain_test.cpp` (untracked, the Cycle 5
fixture): 712 lines, SHA-256 `a92efbf152fea37f...` before; 830 lines, `bc6a175376c0c160...`
after. Removing exactly the added lines (41, 332-445, 816-818) from the new file gives back
the old file byte for byte (checked by hash), so the change is these three regions and
nothing else. The include of `<cctype>` (for `std::tolower`) was the agent's own addition.
The role is chosen from the text after the last `_c6_` in the program's own file name
(`.exe` removed without regard to case), before `run_child_mode` and `InitGoogleTest`, so
the fixture's own cases, whose children are started under the fixture's own name, are
untouched. Every byte goes out through the existing `write_raw` (`WriteFile` on the standard
handles), standard output first, then standard error.

The exact diff (patience algorithm):

```diff
--- a/compiler/tests/testing/testing_process_drain_test.cpp
+++ b/compiler/tests/testing/testing_process_drain_test.cpp
@@ -38,6 +38,7 @@
 #include "testing/testing_process.hpp"
 
 #include <algorithm>
+#include <cctype>
 #include <chrono>
 #include <cstdint>
 #include <cstdio>
@@ -328,6 +329,120 @@ bool run_child_mode(int argc, char** argv, int& exit_code) {
     return true;
 }
 
+// EXPERIMENTAL (council Cycle 6, B1): synthetic test programs for the real runner, chosen by the
+// file name of a copy. Remove with the run_c6_role call in main.
+
+/// The argument shape a synthetic test program was started with.
+enum class C6Mode { RunAll, Index0, Unexpected };
+
+/// One line of `kind` ("out" or "err") of `role`, numbered `k`, padded to 98 characters, then CRLF.
+std::string c6_line(const char* kind, const std::string& role, int k) {
+    char number[16];
+    std::snprintf(number, sizeof(number), "%04d", k);
+    std::string line = std::string("c6 ") + kind + " " + role + " line " + number + " ";
+    if (line.size() < 98) {
+        line.append(98 - line.size(), '.');
+    }
+    return line + "\r\n";
+}
+
+/// The standard-output and standard-error bytes of one role in one mode.
+struct C6Bytes {
+    std::string out;
+    std::string err;
+    int exit_code = 0;
+    bool known = false;
+};
+
+/// Looks up the bytes a role writes in a mode; `known` is false for any other combination.
+C6Bytes c6_bytes_for(const std::string& role, C6Mode mode) {
+    const std::string ss =
+        "{\"event\":\"suite_start\",\"name\":\"c6\",\"test_count\":1,\"file_count\":1}\r\n";
+    const std::string ts = "{\"event\":\"test_start\",\"index\":0,\"name\":\"c6_case\","
+                           "\"file\":\"c6_case.test.tml\"}\r\n";
+    const std::string tp = "{\"event\":\"test_pass\",\"index\":0,\"duration_us\":1000}\r\n";
+    const std::string se = "{\"event\":\"suite_end\",\"passed\":1,\"failed\":0,\"crashed\":0,"
+                           "\"timed_out\":0,\"skipped\":0,\"duration_us\":1000}\r\n";
+    const std::string tail_out = "c6-tail-out " + role;
+    const std::string tail_err = "c6-tail-err " + role;
+
+    C6Bytes bytes;
+    bytes.known = true;
+    if (mode == C6Mode::RunAll && (role == "g217_ok" || role == "g217_exit3")) {
+        bytes.out = ss + ts + c6_line("out", role, 1) + c6_line("out", role, 2) +
+                    c6_line("out", role, 3) + tp + se + tail_out;
+        bytes.err = c6_line("err", role, 1) + c6_line("err", role, 2) + tail_err;
+        bytes.exit_code = role == "g217_ok" ? 0 : 3;
+    } else if (mode == C6Mode::RunAll && (role == "retry_ok" || role == "retry_exit3")) {
+        bytes.out = ss;
+        bytes.err = c6_line("err", role, 1);
+        bytes.exit_code = 3;
+    } else if (mode == C6Mode::Index0 && (role == "retry_ok" || role == "retry_exit3")) {
+        bytes.out = ts + tp;
+        bytes.exit_code = role == "retry_ok" ? 0 : 3;
+    } else if (mode == C6Mode::RunAll && role == "silent_exit0") {
+        bytes.exit_code = 0;
+    } else if (mode == C6Mode::RunAll && role == "unresolved_exit3") {
+        bytes.out = ss + ts;
+        bytes.err = c6_line("err", role, 1) + c6_line("err", role, 2) + tail_err;
+        bytes.exit_code = 3;
+    } else {
+        bytes.known = false;
+    }
+    return bytes;
+}
+
+/// When this program is a copy named `<prefix>_c6_<role>.exe`, acts as a synthetic test program
+/// for that role and returns true. Returns false for any other file name.
+bool run_c6_role(int argc, char** argv, int& exit_code) {
+    std::string name = self_path();
+    const size_t slash = name.find_last_of("\\/");
+    if (slash != std::string::npos) {
+        name = name.substr(slash + 1);
+    }
+    if (name.size() >= 4) {
+        std::string suffix = name.substr(name.size() - 4);
+        for (char& c : suffix) {
+            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
+        }
+        if (suffix == ".exe") {
+            name.resize(name.size() - 4);
+        }
+    }
+    const std::string marker = "_c6_";
+    const size_t at = name.rfind(marker);
+    if (at == std::string::npos) {
+        return false;
+    }
+    const std::string role = name.substr(at + marker.size());
+
+    C6Mode mode = C6Mode::Unexpected;
+    if (argc == 2 && std::strcmp(argv[1], "--run-all") == 0) {
+        mode = C6Mode::RunAll;
+    } else if (argc == 2 && std::strcmp(argv[1], "--test-index=0") == 0) {
+        mode = C6Mode::Index0;
+    }
+
+    C6Bytes bytes = c6_bytes_for(role, mode);
+    if (!bytes.known) {
+        bytes.out.clear();
+        bytes.err = "C6-UNEXPECTED " + role;
+        for (int i = 1; i < argc; ++i) {
+            bytes.err += std::string(" ") + argv[i];
+        }
+        bytes.err += "\r\n";
+        bytes.exit_code = 97;
+    }
+    if (!bytes.out.empty()) {
+        write_raw(Stream::Out, bytes.out.data(), bytes.out.size());
+    }
+    if (!bytes.err.empty()) {
+        write_raw(Stream::Err, bytes.err.data(), bytes.err.size());
+    }
+    exit_code = bytes.exit_code;
+    return true;
+}
+
 // ============================================================================
 // Parent side: polling the coordinator's way
 // ============================================================================
@@ -698,6 +813,9 @@ int main(int argc, char** argv) {
     g_argv0 = argc > 0 ? argv[0] : "";
 
     int child_exit_code = 0;
+    if (run_c6_role(argc, argv, child_exit_code)) {
+        return child_exit_code;
+    }
     if (run_child_mode(argc, argv, child_exit_code)) {
         return child_exit_code;
     }
```

Build: `cmd //c "scripts\\build.bat --tests --target tml_process_tests"`, exit 0; the log
shows `[1/2] Building CXX object ...testing_process_drain_test.cpp.obj` and `[2/2] Linking
CXX executable ...tml_process_tests.exe`; the script's unrelated workspace tool `ir-diff`
printed "SKIP (build failed, non-fatal)", as in earlier builds. Program
`build/debug/bin/tml_process_tests.exe`: 1,968,640 bytes, SHA-256
`e248d91e8793728c26be165473a95bd0972406d8388d3a387eb8d934703d573a` (was 1,959,936 bytes,
`39a39936f9fcbcc0...`). The earlier program was not kept; its source is reconstructible
exactly, as shown above.

## 3. The oracle and how it was derived

`.sandbox/c6_make_oracle.py` builds the bytes from the table of protocol section 1.2 only
(SS, TS, TP, SE; OUT(k) and ERR(k) as `c6 out|err <role> line <kkkk> ` filled with `.` to 98
characters plus CR LF; TAIL_OUT and TAIL_ERR without a line end; the unexpected answer
`C6-UNEXPECTED <role>` plus each argument, CR LF, exit 97). It never reads the fixture's code.
The outcomes the code gives come from feasibility section 1 (classification), section 2
(arguments, route) and section 10 (report fields); the trace classes are the tokens of the
x1 trace (`none`, `timeout`, `crashed`, `failed`, `passed`) and `requeued` is the growth of
the queue at the program's end. FNV-1a 64 is printed the way the x1 trace prints it
(lower-case hexadecimal, no padding). Mode `noargs` (no argument) was added for the check of
section 4 only; the runner never starts a program that way.

| Role | Mode | Exit | stdout bytes, FNV-1a 64 | stderr bytes, FNV-1a 64 |
|---|---|---|---|---|
| `g217_ok` | run_all | 0 | 617, `3ba19ba8ba03b0fe` | 219, `1a9c04460c64e784` |
| `g217_ok` | index0 | 97 | 0, `cbf29ce484222325` | 38, `b0f8171a46ed1345` |
| `g217_ok` | noargs | 97 | 0, `cbf29ce484222325` | 23, `1b0a4a32468d682f` |
| `g217_exit3` | run_all | 3 | 620, `5957e7cfdb91378a` | 222, `4ab04189f2fdb119` |
| `g217_exit3` | index0 | 97 | 0, `cbf29ce484222325` | 41, `ca9418be91537908` |
| `g217_exit3` | noargs | 97 | 0, `cbf29ce484222325` | 26, `e93e7249b980ecd4` |
| `retry_ok` | run_all | 3 | 67, `c49f080db366c55` | 100, `43a0616f39951ce8` |
| `retry_ok` | index0 | 0 | 129, `4ffa4b129fba00d2` | 0, `cbf29ce484222325` |
| `retry_ok` | noargs | 97 | 0, `cbf29ce484222325` | 24, `fca516c5146ad59e` |
| `retry_exit3` | run_all | 3 | 67, `c49f080db366c55` | 100, `852f15f1b5464cff` |
| `retry_exit3` | index0 | 3 | 129, `4ffa4b129fba00d2` | 0, `cbf29ce484222325` |
| `retry_exit3` | noargs | 97 | 0, `cbf29ce484222325` | 27, `3de30d74ec70cd7` |
| `silent_exit0` | run_all | 0 | 0, `cbf29ce484222325` | 0, `cbf29ce484222325` |
| `silent_exit0` | index0 | 97 | 0, `cbf29ce484222325` | 43, `fde747ae80d93f0f` |
| `silent_exit0` | noargs | 97 | 0, `cbf29ce484222325` | 28, `12b184175c9a77d` |
| `unresolved_exit3` | run_all | 3 | 144, `cff856ff7078f53b` | 228, `321b7cee127393c3` |
| `unresolved_exit3` | index0 | 97 | 0, `cbf29ce484222325` | 47, `b44ce59f38633f22` |
| `unresolved_exit3` | noargs | 97 | 0, `cbf29ce484222325` | 32, `335829d9615042d2` |

| Role | Correct outcome | Report the code gives | Trace lines the code gives (test index, exit, class, requeued) |
|---|---|---|---|
| `g217_ok` | pass | passed true, duration 1000 | -1, 0, passed, 0 |
| `g217_exit3` | not a pass | passed true, duration 1000 | -1, 3, passed, 0 |
| `retry_ok` | pass | passed true, duration 1000 | -1, 3, none, 1; 0, 0, passed, 0 |
| `retry_exit3` | not a pass | passed true, duration 1000 | -1, 3, none, 1; 0, 3, passed, 0 |
| `silent_exit0` | not a pass (no outcome) | passed true, duration 0 | -1, 0, passed, 0 |
| `unresolved_exit3` | crash | passed false, duration 0, error "[X003] CRASH: " + the 228 bytes of standard error | -1, 3, crashed, 0 |

Validity of a later run (request 060): identities as recorded; the six route lines; no
compilation; `g217_ok` passed with duration 1000. The pass of `retry_ok` and `retry_exit3`
needs the second launch; a missing launch or report entry counts as no outcome.

## 4. The roles against the oracle (a preparation check, not a B1 measurement)

`python .sandbox/c6_runner_stage.py selfcheck`: each role copied to
`.sandbox/c6chk_c6_<role>.exe` and started three times (`--run-all`, `--test-index=0`, no
argument) with `PATH` set to the `.sandbox` folder only, so a copy runs alone as it will in
the cache folder. All 18 combinations equal the oracle in standard output, standard error
and exit status. The six copies were removed after a hash check; none is left.

## 5. The fixture's own cases (ordinary target tests, recorded apart from B1)

`build/debug/bin/tml_process_tests.exe`, console to `.sandbox/c6_060_fixture_tests.log`:
default rule (old): 21 cases, 18 pass; the three timing cases (256 KiB on standard output,
on standard error, on both; the child must end within 600 ms) fail, their children ending
917, 878 and 862 ms after launch, as in Cycle 5. The same with
`TML_EXPERIMENT_POLL_ARM=w0` (`.sandbox/c6_060_fixture_tests_w0.log`): 21 of 21 pass, the
children of the three timing cases ending 32, 36 and 50 ms after launch. The protocol's "its own cases green" held
only under W0; under the default rule the three timing cases fail by design.

## 6. Placeholders, cache route, driver

- Placeholders `compiler/tests/runner_output_burst/c6_<role>.test.tml`, 265 bytes each: one
  `@test` function `test_c6_placeholder() -> I32` that prints `C6-PLACEHOLDER-COMPILED` and
  returns 0 (the shape of the folder's own test; `println` as in the core built-in tests).
  Never compiled: a compile would overwrite the copy and the run stops.
- Names (`testing_discovery.cpp`): with `--no-suite` each file is a suite named
  `<key>_<file name without .test.tml>`, so `compiler_runner_output_burst_c6_<role>`; the
  copies are `build/debug/cache/tests/compiler_runner_output_burst_c6_<role>.exe`. Discovery
  sets the test count to 1 and only a compile recounts it, so an uncompiled suite has one
  test.
- Driver `.sandbox/c6_runner_stage.py`, written for this stage (the checks of
  `c5_runner_series.py`, which is unchanged). Every hash of record is read from the manifest
  of 05:56. `install` refuses any existing parked file, placeholder or copy, and a
  `tests.json` that is not of record. `swap b0|x1` puts the two kept libraries in place and
  checks them. `run <O|old|w0> <n> auth=<request>` refuses without the authorisation
  argument, refuses unless `tml.exe` is of record, the libraries match the arm, no
  `tests.json` is in place and all copies and placeholders are there; it runs the
  protocol's command; it stops on a missing route line, a build line or the placeholder's
  text, a recompilation count other than 0, or a changed copy (S1); it removes a trial
  `tests.json`; it reads the report and, for old and W0, the trace, and compares both with
  the oracle; a run is valid only with no stop and `g217_ok` passed with duration 1000.
  `restore` is section 7.
- Prepared commands, in the locked order, from the project folder (`<NNN>` = the request
  that authorises the runs):

      python .sandbox/c6_runner_stage.py install
      python .sandbox/c6_runner_stage.py run O 1 auth=<NNN>    (then O 2, O 3)
      python .sandbox/c6_runner_stage.py swap x1
      python .sandbox/c6_runner_stage.py run old 1 auth=<NNN>  (then w0 1, old 2, w0 2, old 3, w0 3)
      python .sandbox/c6_runner_stage.py swap b0
      python .sandbox/c6_runner_stage.py restore
      python .sandbox/c6_060_identity.py after_b1
      python .sandbox/c6_060_compare.py before after_b1

  Each run starts `build/debug/bin/tml.exe test --filter=runner_output_burst/c6_ --no-suite
  --no-fail-fast --no-color --output json:.sandbox/c6_b1_<arm>_<n>.json`, console to
  `.sandbox/c6_b1_<arm>_<n>.log`; old and W0 also set `TML_EXPERIMENT_POLL_ARM=<arm>` and
  `TML_EXPERIMENT_POLL_TRACE=.sandbox/c6_b1_trace_<arm>_<n>.txt`. One row per role per run
  goes to `.sandbox/c6_b1_results.tsv`.

## 7. Identities and restoration

Manifest (`.sandbox/c6_060_identity.py`), before (05:56:36) and after (06:06:58), equal in
everything but the fixture's source, program and symbol file: `tml.exe` 1,336,832 bytes
`59f396b9c1681dc3...`; `plugins/tml_compiler.dll` `fa0fc7b35179be36...` and
`plugins/tml_test.dll` `6ff6cf1b...` (b0); the eight kept b0 copies and the two kept x1
libraries `d1f3d0d260947505...` and `a103c47877cc1e1b...`; `tests.json` 2,470,888 bytes
`a3ddd6a39e818a2e...`; `.sandbox/c6_tests_cache_original.json` absent; cache folder 494
files and 2 folders, 203,284,465 bytes, newest file time and list hash unchanged; git HEAD
`078c4a5f`, diff hash, staged diff (empty) and the 50 status entries unchanged.

Restoration (`restore`, tried once at 06:06:48): removes a trial `tests.json`; removes each
copy only if its hash is the fixture's and each placeholder only if its bytes are ours (any
other file is left and named); puts the parked `tests.json` back and removes the parked
file only when both hashes are of record; then checks the libraries (b0), `tml.exe`, that
no copy or placeholder is left, and that the cache folder equals the record of 05:56 by
name, size and hash. Result: restored, 494 files now and then.

## 8. Deviations

1. Protocol section 0 names `.sandbox/c5_bin_x1__tml_test.dll` and places `tml_test.dll`
   under `build/debug/bin/`; the files are `.sandbox/c5_bin_x1__plugins__tml_test.dll` and
   `build/debug/bin/plugins/tml_test.dll` (hashes as stated). The preregistered text is left
   as it is; the driver uses the right paths.
2. Protocol section 0 counts 496 files in the cache folder: 496 entries, of which 494 files
   and 2 folders.
3. The fixture's own cases are not all green under the default rule (section 5); both runs
   are recorded.
4. Added checks not in the protocol: the roles against the oracle (section 4), the run
   under W0 (section 5), mode `noargs`, the reconstruction of the old source, and the
   authorisation guard of `run`.
5. The driver was written new rather than copied from `c5_runner_series.py`.
6. The agent added `#include <cctype>`.
7. The Cycle 5 fixture program was replaced by the build and not kept (section 2).
8. One documentation lookup (`println`) through the project's documentation server; no
   compile.

## 9. Elapsed time and what remains

Request at 05:54:21; preparation done at 06:07, record and reply at 06:12: about 18 minutes
of the hour. Nothing of the preparation remains. Stage B1 itself needs an authorisation;
its run takes, by the Cycle 5 runs of one program, a few seconds per run, about 10 minutes
with the swaps, the restoration and the manifests.
