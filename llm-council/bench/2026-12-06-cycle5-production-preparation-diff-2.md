# Cycle 5, request 053: the exact diff, part 2 of 2 (2026-12-06)

Belongs to `llm-council/bench/2026-12-06-cycle5-production-preparation.md`. `git diff` of
`compiler/src/testing/testing_coordinator.cpp`, taken at 04:09. Lines marked EXPERIMENTAL are the
removable trace and arm selection.

```diff
diff --git a/compiler/src/testing/testing_coordinator.cpp b/compiler/src/testing/testing_coordinator.cpp
index 704bcca7..257aae6b 100644
--- a/compiler/src/testing/testing_coordinator.cpp
+++ b/compiler/src/testing/testing_coordinator.cpp
@@ -21,6 +21,7 @@ TML_MODULE("test")
 #include "testing/testing_coverage.hpp"
 #include "testing/testing_discovery.hpp"
 #include "testing/testing_dispatcher_gen.hpp"
+#include "testing/testing_poll_pacer.hpp"
 #include "testing/testing_process.hpp"
 #include "testing/testing_protocol.hpp"
 #include "testing/testing_test_cache.hpp"
@@ -39,6 +40,18 @@ TML_MODULE("test")
 #include <thread>
 #include <unordered_map>
 
+// EXPERIMENTAL (council Cycle 5): processor time of the coordinator thread for
+// the poll trace of execute_suites_parallel. Remove together with the trace.
+#ifdef _WIN32
+#ifndef WIN32_LEAN_AND_MEAN
+#define WIN32_LEAN_AND_MEAN
+#endif
+#ifndef NOMINMAX
+#define NOMINMAX
+#endif
+#include <windows.h>
+#endif
+
 namespace fs = std::filesystem;
 
 namespace tml::testing {
@@ -216,6 +229,16 @@ execute_suites_parallel(const std::vector<Suite>& suites,
             .count();
     };
 
+    // EXPERIMENTAL (council Cycle 5) poll trace: what the trace keeps for one
+    // running program. Remove together with the trace.
+    struct PollTraceCounters {
+        int64_t last_visit_us = 0;
+        int64_t max_gap_us = 0;
+        int64_t max_pass_us = 0;
+        uint64_t visits = 0;
+        size_t max_read = 0;
+    };
+
     // Launch and poll subprocesses
     struct RunningProc {
         int suite_index;
@@ -224,12 +247,100 @@ execute_suites_parallel(const std::vector<Suite>& suites,
         std::string accumulated_stdout;
         std::string accumulated_stderr;
         int64_t start_us;
+        PollTraceCounters trace; // EXPERIMENTAL poll trace
     };
 
     std::vector<RunningProc> running;
     size_t next_pending = 0;
 
+    // Pacing between two passes of the poll loop (testing_poll_pacer.hpp).
+    // EXPERIMENTAL (council Cycle 5): the rule is taken from the environment
+    // while the candidate rules are compared. With TML_EXPERIMENT_POLL_ARM unset
+    // it is the rule in use before: a 5 ms sleep after every pass in which no
+    // program ended.
+    PollPacer pacer(PollPacer::rule_from_environment());
+
+    // ------------------------------------------------------------------------
+    // EXPERIMENTAL (council Cycle 5) poll trace. Not a permanent interface.
+    // Active only when TML_EXPERIMENT_POLL_TRACE names a file: one `poll_trace`
+    // line per ended program and one `poll_trace_summary` line per call are
+    // appended to it, as tab-separated key=value pairs. With the variable unset
+    // nothing is written and no clock is read for it.
+    // To remove: this block, PollTraceCounters, every `if (tracing)` block
+    // below and the <windows.h> include at the top of this file.
+    // ------------------------------------------------------------------------
+    std::ofstream poll_trace;
+    if (const char* trace_path = std::getenv("TML_EXPERIMENT_POLL_TRACE");
+        trace_path != nullptr && *trace_path != '\0') {
+        poll_trace.open(trace_path, std::ios::app | std::ios::binary);
+    }
+    const bool tracing = poll_trace.is_open();
+
+    // Raw values of one ended program, taken before its outcome is classified.
+    struct PollTraceEnd {
+        int exit_code = 0;
+        bool timed_out = false;
+        size_t stdout_bytes = 0;
+        size_t stderr_bytes = 0;
+        size_t final_stdout_bytes = 0;
+        size_t final_stderr_bytes = 0;
+        size_t wait_stdout_bytes = 0;
+        uint64_t stdout_fnv = 0;
+        uint64_t stderr_fnv = 0;
+        int passed = 0;
+        int failed = 0;
+        int crashed = 0;
+        int timeouts = 0;
+        size_t pending = 0;
+    };
+    // FNV-1a, 64 bits.
+    auto trace_fnv1a64 = [](const std::string& s) {
+        uint64_t h = 0xcbf29ce484222325ULL;
+        for (unsigned char c : s) {
+            h = (h ^ static_cast<uint64_t>(c)) * 0x100000001b3ULL;
+        }
+        return h;
+    };
+    // Tests of a suite that carry the time-limit error code.
+    auto trace_count_timeouts = [](const SuiteRunResult& r) {
+        int n = 0;
+        for (const auto& t : r.tests) {
+            if (t.error.rfind("[X002]", 0) == 0) {
+                ++n;
+            }
+        }
+        return n;
+    };
+    // Processor time of the calling thread: microseconds (kernel + user, as the
+    // system accounts it) and cycles. Zero where not implemented.
+    auto trace_thread_cpu_us = []() -> int64_t {
+#ifdef _WIN32
+        FILETIME created, exited, kernel, user;
+        if (GetThreadTimes(GetCurrentThread(), &created, &exited, &kernel, &user)) {
+            auto ticks = [](const FILETIME& ft) {
+                return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
+            };
+            return static_cast<int64_t>((ticks(kernel) + ticks(user)) / 10);
+        }
+#endif
+        return 0;
+    };
+    auto trace_thread_cycles = []() -> uint64_t {
+#ifdef _WIN32
+        ULONG64 cycles = 0;
+        if (QueryThreadCycleTime(GetCurrentThread(), &cycles)) {
+            return cycles;
+        }
+#endif
+        return 0;
+    };
+    const int64_t trace_loop_start_us = tracing ? now_us() : 0;
+    const int64_t trace_cpu_start_us = tracing ? trace_thread_cpu_us() : 0;
+    const uint64_t trace_cycles_start = tracing ? trace_thread_cycles() : 0;
+
     while (!should_stop.load(std::memory_order_relaxed)) {
+        const int64_t trace_pass_start_us = tracing ? now_us() : 0;
+
         // Launch new processes up to max_concurrent
         while (static_cast<int>(running.size()) < max_concurrent && next_pending < pending.size() &&
                !should_stop.load(std::memory_order_relaxed)) {
@@ -330,7 +441,8 @@ execute_suites_parallel(const std::vector<Suite>& suites,
             auto proc = Process::launch(opts);
             if (proc) {
                 running.push_back(
-                    {work.suite_index, work.test_index, std::move(*proc), "", "", now_us()});
+                    {work.suite_index, work.test_index, std::move(*proc), "", "", now_us(), {}});
+                pacer.note_launch();
             } else {
                 auto& r = results[work.suite_index];
                 if (work.test_index < 0) {
@@ -354,18 +466,37 @@ execute_suites_parallel(const std::vector<Suite>& suites,
 
         // Poll running processes
         bool any_done = false;
+        // Progress made in this pass, for the pacing rule: a chunk was returned,
+        // bytes drained inside is_done() are waiting, or a program ended.
+        bool progressed = false;
         for (auto it = running.begin(); it != running.end();) {
+            int64_t trace_visit_us = 0;
+            if (tracing) {
+                trace_visit_us = now_us();
+                const int64_t previous_us =
+                    it->trace.visits == 0 ? it->start_us : it->trace.last_visit_us;
+                it->trace.max_gap_us = std::max(it->trace.max_gap_us, trace_visit_us - previous_us);
+                it->trace.last_visit_us = trace_visit_us;
+                it->trace.visits++;
+            }
+
             auto chunk = it->proc.read_stdout();
             if (!chunk.empty()) {
                 it->accumulated_stdout += chunk;
+                progressed = true;
             }
             auto err_chunk = it->proc.read_stderr();
             if (!err_chunk.empty()) {
                 it->accumulated_stderr += err_chunk;
+                progressed = true;
+            }
+            if (tracing) {
+                it->trace.max_read = std::max({it->trace.max_read, chunk.size(), err_chunk.size()});
             }
 
             if (it->proc.is_done()) {
                 any_done = true;
+                progressed = true;
                 auto final_chunk = it->proc.read_stdout();
                 if (!final_chunk.empty()) {
                     it->accumulated_stdout += final_chunk;
@@ -385,6 +516,26 @@ execute_suites_parallel(const std::vector<Suite>& suites,
                 int ti = it->test_index;
                 auto& sr = results[si];
 
+                // EXPERIMENTAL poll trace: the raw values, before classification.
+                PollTraceEnd trace_end;
+                if (tracing) {
+                    trace_end.exit_code = proc_result.exit_code;
+                    trace_end.timed_out = proc_result.timed_out;
+                    trace_end.stdout_bytes = it->accumulated_stdout.size();
+                    trace_end.stderr_bytes = it->accumulated_stderr.size();
+                    trace_end.final_stdout_bytes = final_chunk.size();
+                    trace_end.final_stderr_bytes =
+                        final_err.size() + proc_result.stderr_output.size();
+                    trace_end.wait_stdout_bytes = proc_result.stdout_output.size();
+                    trace_end.stdout_fnv = trace_fnv1a64(it->accumulated_stdout);
+                    trace_end.stderr_fnv = trace_fnv1a64(it->accumulated_stderr);
+                    trace_end.passed = sr.passed;
+                    trace_end.failed = sr.failed;
+                    trace_end.crashed = sr.crashed;
+                    trace_end.timeouts = trace_count_timeouts(sr);
+                    trace_end.pending = pending.size();
+                }
+
                 if (ti < 0) {
                     // ----------------------------------------------------------------
                     // run-all mode: parse a multi-test NDJSON stream.
@@ -671,15 +822,85 @@ execute_suites_parallel(const std::vector<Suite>& suites,
                     }
                 }
 
+                // EXPERIMENTAL poll trace: one line for the ended program. The
+                // outcome token is read from what the code above assigned.
+                if (tracing) {
+                    const int64_t end_handling_us = now_us() - trace_visit_us;
+                    const int d_timeout = trace_count_timeouts(sr) - trace_end.timeouts;
+                    const int d_crashed = sr.crashed - trace_end.crashed;
+                    const int d_failed = sr.failed - trace_end.failed;
+                    const int d_passed = sr.passed - trace_end.passed;
+                    const char* outcome = "none";
+                    if (d_timeout > 0) {
+                        outcome = "timeout";
+                    } else if (d_crashed > 0) {
+                        outcome = "crashed";
+                    } else if (d_failed > 0) {
+                        outcome = "failed";
+                    } else if (d_passed > 0) {
+                        outcome = "passed";
+                    }
+                    poll_trace << "poll_trace\tarm=" << pacer.rule().name
+                               << "\twindow_us=" << pacer.rule().quiet_window.count()
+                               << "\tsuite=" << suites[si].name << "\ttest_index=" << ti
+                               << "\texit=" << trace_end.exit_code
+                               << "\ttimed_out=" << (trace_end.timed_out ? 1 : 0)
+                               << "\tstdout_bytes=" << trace_end.stdout_bytes
+                               << "\tstdout_fnv=" << std::hex << trace_end.stdout_fnv << std::dec
+                               << "\tstderr_bytes=" << trace_end.stderr_bytes
+                               << "\tstderr_fnv=" << std::hex << trace_end.stderr_fnv << std::dec
+                               << "\tclass=" << outcome << "\td_passed=" << d_passed
+                               << "\td_failed=" << d_failed << "\td_crashed=" << d_crashed
+                               << "\td_timeout=" << d_timeout
+                               << "\trequeued=" << (pending.size() - trace_end.pending)
+                               << "\tpasses=" << it->trace.visits
+                               << "\tmax_gap_us=" << it->trace.max_gap_us
+                               << "\tmax_read=" << it->trace.max_read
+                               << "\tfinal_stdout_bytes=" << trace_end.final_stdout_bytes
+                               << "\tfinal_stderr_bytes=" << trace_end.final_stderr_bytes
+                               << "\twait_stdout_bytes=" << trace_end.wait_stdout_bytes
+                               << "\tend_handling_us=" << end_handling_us
+                               << "\tmax_pass_us=" << it->trace.max_pass_us
+                               << "\texec_us=" << exec_us << "\n";
+                    poll_trace.flush();
+                }
+
                 it = running.erase(it);
             } else {
+                // Bytes drained inside is_done() stay in the buffers of the
+                // process until the next pass: they count as progress.
+                if (it->proc.pending_output_bytes() > 0) {
+                    progressed = true;
+                }
                 ++it;
             }
         }
 
-        if (!any_done && !running.empty()) {
-            std::this_thread::sleep_for(std::chrono::milliseconds(5));
+        if (tracing) {
+            const int64_t pass_us = now_us() - trace_pass_start_us;
+            for (auto& rp : running) {
+                rp.trace.max_pass_us = std::max(rp.trace.max_pass_us, pass_us);
+            }
         }
+
+        // Pacing between two passes. With the rule in use before council Cycle 5
+        // this is the 5 ms sleep after a pass in which no program ended.
+        const PollPause poll_pause = pacer.decide(progressed, any_done);
+        if (!running.empty()) {
+            pacer.pause(poll_pause);
+        }
+    }
+
+    // EXPERIMENTAL poll trace: one summary line for this call.
+    if (tracing) {
+        poll_trace << "poll_trace_summary\tarm=" << pacer.rule().name
+                   << "\twindow_us=" << pacer.rule().quiet_window.count()
+                   << "\tpasses=" << pacer.passes() << "\tsleeps=" << pacer.sleeps()
+                   << "\tyields=" << pacer.yields()
+                   << "\tloop_us=" << (now_us() - trace_loop_start_us)
+                   << "\tthread_cpu_us=" << (trace_thread_cpu_us() - trace_cpu_start_us)
+                   << "\tthread_cycles=" << (trace_thread_cycles() - trace_cycles_start) << "\n";
+        poll_trace.flush();
     }
 
     // Kill remaining processes on fail-fast
```
