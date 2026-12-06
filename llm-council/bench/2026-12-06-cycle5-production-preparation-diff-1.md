# Cycle 5, request 053: the exact diff, part 1 of 2 (2026-12-06)

Belongs to `llm-council/bench/2026-12-06-cycle5-production-preparation.md`. Taken at 04:09 from the
working tree with `git diff` (tracked files) and as the full text (the new header). The enum repair
is not part of it and is unchanged. Part 2 holds the coordinator.

## `compiler/include/testing/testing_process.hpp` and `compiler/src/testing/testing_process.cpp`

```diff
diff --git a/compiler/include/testing/testing_process.hpp b/compiler/include/testing/testing_process.hpp
index 6fbdfc28..85f1956c 100644
--- a/compiler/include/testing/testing_process.hpp
+++ b/compiler/include/testing/testing_process.hpp
@@ -26,6 +26,7 @@
 #pragma once
 
 #include <chrono>
+#include <cstddef>
 #include <cstdint>
 #include <map>
 #include <memory>
@@ -91,6 +92,12 @@ public:
     /// Read available stderr data (non-blocking).
     std::string read_stderr();
 
+    /// Number of bytes already drained from the pipes into the internal buffers
+    /// and not yet returned by read_stdout() or read_stderr(). Reads no pipe and
+    /// changes nothing. Lets a polling loop count the bytes drained inside
+    /// is_done() as progress.
+    [[nodiscard]] size_t pending_output_bytes() const;
+
     /// Force-terminate the process and all descendants.
     void kill();
 
diff --git a/compiler/src/testing/testing_process.cpp b/compiler/src/testing/testing_process.cpp
index 6a41248d..06b1eba1 100644
--- a/compiler/src/testing/testing_process.cpp
+++ b/compiler/src/testing/testing_process.cpp
@@ -124,6 +124,12 @@ std::chrono::microseconds Process::elapsed() const {
                                                                  impl_->start_time);
 }
 
+size_t Process::pending_output_bytes() const {
+    if (!impl_)
+        return 0;
+    return impl_->stdout_buf.size() + impl_->stderr_buf.size();
+}
+
 ProcessResult Process::wait() {
     return wait(impl_ ? impl_->timeout : std::chrono::milliseconds(300'000));
 }
```

## `compiler/CMakeLists.txt`

```diff
diff --git a/compiler/CMakeLists.txt b/compiler/CMakeLists.txt
index 760dc541..7be98ca9 100644
--- a/compiler/CMakeLists.txt
+++ b/compiler/CMakeLists.txt
@@ -2178,6 +2178,24 @@ if(TML_BUILD_TESTS)
         RUNTIME_OUTPUT_DIRECTORY "${TML_OUTPUT_DIR}/tests"
     )
     gtest_discover_tests(tml_test_args_tests)
+
+    # `Process` (the subprocess abstraction of the test runner) and the shared
+    # poll pacing rule, as a small standalone GoogleTest binary on the same
+    # pattern. The drain test file has its own main, because the binary starts
+    # itself in child modes; so this target links gtest, not gtest_main. No
+    # gtest_discover_tests: discovery would run the binary at build time.
+    add_executable(tml_process_tests
+        tests/testing/testing_process_test.cpp
+        tests/testing/testing_process_drain_test.cpp
+    )
+    target_link_libraries(tml_process_tests PRIVATE
+        tml_cli
+        GTest::gtest
+        $<$<BOOL:${TML_USE_ZIG_CC}>:oldnames>
+    )
+    set_target_properties(tml_process_tests PROPERTIES
+        RUNTIME_OUTPUT_DIRECTORY "${TML_OUTPUT_DIR}/tests"
+    )
 endif()
 
 # =============================================================================
```

## `compiler/include/testing/testing_poll_pacer.hpp` (new file, full text)

```cpp
//! # Poll Pacing for the Test Coordinator
//!
//! Decides what a polling loop does between two passes over its running test
//! programs: pass again at once, yield the processor, or take the idle sleep.
//! The execution loop of the coordinator and the `Process` drain fixtures use
//! this one piece, so the fixtures exercise the rule the coordinator runs.
//!
//! ## Rules
//!
//! - **old**: the rule in use before council Cycle 5. Sleep 5 ms after every
//!   pass in which no program ended.
//! - **progress-aware**: a pass that made progress (a chunk was returned,
//!   drained bytes are waiting, or a program ended) is followed by the next
//!   pass at once. An idle pass yields while the last progress is younger than
//!   the quiet window, and takes the 5 ms sleep otherwise.
//!
//! ## EXPERIMENTAL
//!
//! The selection of a rule from the environment (`TML_EXPERIMENT_POLL_ARM`)
//! and the counters exist only for the comparison of pacing rules in council
//! Cycle 5. They are not a permanent public interface and are to be removed
//! when one rule is retained.

#pragma once

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <thread>

namespace tml::testing {

/// What a polling loop does after one pass over its running programs.
enum class PollPause {
    /// Pass again at once.
    None,
    /// Give up the rest of the time slice, then pass again.
    Yield,
    /// Take the idle sleep, then pass again.
    Sleep,
};

/// A pacing rule for a polling loop.
struct PollPacingRule {
    /// `false` selects the rule in use before council Cycle 5: sleep unless a
    /// program ended in the pass.
    bool progress_aware = false;
    /// Time after the last progress during which an idle pass yields instead of
    /// sleeping. Used by the progress-aware rule only.
    std::chrono::microseconds quiet_window{0};
    /// Name written to traces.
    const char* name = "old";
};

/// Applies a `PollPacingRule` to a polling loop: one decision per pass.
class PollPacer {
public:
    /// Length of the idle sleep.
    static constexpr std::chrono::milliseconds IDLE_SLEEP{5};

    explicit PollPacer(PollPacingRule rule)
        : rule_(rule), last_activity_(std::chrono::steady_clock::now()) {}

    /// EXPERIMENTAL: the rule named by `TML_EXPERIMENT_POLL_ARM` (`old`, `w0`
    /// or `w2`). Unset or unknown selects `old`. To be removed when one rule is
    /// retained.
    static PollPacingRule rule_from_environment() {
        const char* arm = std::getenv("TML_EXPERIMENT_POLL_ARM");
        if (arm != nullptr && std::strcmp(arm, "w0") == 0) {
            return {true, std::chrono::microseconds(0), "w0"};
        }
        if (arm != nullptr && std::strcmp(arm, "w2") == 0) {
            return {true, std::chrono::microseconds(2000), "w2"};
        }
        return {false, std::chrono::microseconds(0), "old"};
    }

    /// Records that a program was started.
    void note_launch() {
        if (rule_.progress_aware) {
            last_activity_ = std::chrono::steady_clock::now();
        }
    }

    /// Decides the pause after one pass, and counts the pass.
    ///
    /// `progressed`: a chunk was returned, drained bytes are waiting, or a
    /// program ended in the pass. `any_ended`: a program ended in the pass.
    PollPause decide(bool progressed, bool any_ended) {
        ++passes_;
        if (!rule_.progress_aware) {
            return any_ended ? PollPause::None : PollPause::Sleep;
        }
        const auto now = std::chrono::steady_clock::now();
        if (progressed || any_ended) {
            last_activity_ = now;
            return PollPause::None;
        }
        if (now - last_activity_ < rule_.quiet_window) {
            return PollPause::Yield;
        }
        return PollPause::Sleep;
    }

    /// Carries out a pause decided by `decide()`.
    void pause(PollPause p) {
        if (p == PollPause::Yield) {
            ++yields_;
            std::this_thread::yield();
        } else if (p == PollPause::Sleep) {
            ++sleeps_;
            std::this_thread::sleep_for(IDLE_SLEEP);
        }
    }

    /// The rule in effect.
    const PollPacingRule& rule() const {
        return rule_;
    }

    /// EXPERIMENTAL counter: passes decided so far.
    uint64_t passes() const {
        return passes_;
    }

    /// EXPERIMENTAL counter: idle sleeps taken so far.
    uint64_t sleeps() const {
        return sleeps_;
    }

    /// EXPERIMENTAL counter: yields taken so far.
    uint64_t yields() const {
        return yields_;
    }

private:
    PollPacingRule rule_;
    std::chrono::steady_clock::time_point last_activity_;
    uint64_t passes_ = 0;
    uint64_t sleeps_ = 0;
    uint64_t yields_ = 0;
};

} // namespace tml::testing
```
