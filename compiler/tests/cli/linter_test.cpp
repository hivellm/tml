// Tests for CLI linter infrastructure
// Covers: linter/config.cpp, linter/linter_discovery.cpp,
//         linter/linter_helpers.cpp, linter/linter_run.cpp,
//         linter/semantic.cpp, linter/style.cpp

#include "cli/linter/linter_internal.hpp"
#include "lexer/lexer.hpp"
#include "lexer/source.hpp"
#include "parser/parser.hpp"
#include "types/checker.hpp"

#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <memory>

namespace fs = std::filesystem;

// ============================================================================
// Linter Discovery Tests
// ============================================================================

TEST(LinterDiscoveryTest, FindsTmlFiles) {
    // Create a temp directory with .tml files
    auto temp = fs::temp_directory_path() / "tml_linter_test";
    fs::create_directories(temp);

    // Write test files
    {
        std::ofstream f(temp / "test1.tml");
        f << "func main() { }";
    }
    {
        std::ofstream f(temp / "test2.tml");
        f << "func foo() -> I32 { return 42 }";
    }
    {
        std::ofstream f(temp / "ignore.txt");
        f << "not a tml file";
    }

    // Count .tml files
    int tml_count = 0;
    for (const auto& entry : fs::directory_iterator(temp)) {
        if (entry.path().extension() == ".tml") {
            tml_count++;
        }
    }

    EXPECT_EQ(tml_count, 2) << "Should find 2 .tml files";

    // Cleanup
    fs::remove_all(temp);
}

// ============================================================================
// Style Lint Rule Tests
// ============================================================================

TEST(LinterStyleTest, TokenizesValidCode) {
    auto source = tml::lexer::Source::from_string("func main() { let x: I32 = 42 }");
    tml::lexer::Lexer lexer(source);
    auto tokens = lexer.tokenize();
    EXPECT_GT(tokens.size(), 0u) << "Valid code should tokenize successfully";
}

TEST(LinterStyleTest, ParsesValidFunction) {
    auto source = tml::lexer::Source::from_string("func main() -> I32 { return 42 }");
    tml::lexer::Lexer lexer(source);
    auto tokens = lexer.tokenize();
    tml::parser::Parser parser(std::move(tokens));
    auto result = parser.parse_module("test");
    EXPECT_TRUE(tml::is_ok(result)) << "Valid function should parse successfully";
}

// ============================================================================
// Semantic Lint Rule Tests
// ============================================================================

TEST(LinterSemanticTest, TypeChecksValidCode) {
    auto source = tml::lexer::Source::from_string(R"(
        func add(a: I32, b: I32) -> I32 {
            return a + b
        }
    )");
    tml::lexer::Lexer lexer(source);
    auto tokens = lexer.tokenize();
    tml::parser::Parser parser(std::move(tokens));
    auto module_result = parser.parse_module("test");
    EXPECT_TRUE(tml::is_ok(module_result));

    auto& module = std::get<tml::parser::Module>(module_result);
    tml::types::TypeChecker checker;
    auto env_result = checker.check_module(module);
    EXPECT_TRUE(tml::is_ok(env_result)) << "Valid code should pass type checking";
}

// ============================================================================
// M001 — Allocation-size lint (phase44c)
// ============================================================================

namespace {

/// Parses `src`, runs the semantic linter, and counts issues with `code`.
/// Returns -1 if the source fails to parse.
int count_lint_issues(const std::string& src, const char* code) {
    auto source = tml::lexer::Source::from_string(src);
    tml::lexer::Lexer lexer(source);
    auto tokens = lexer.tokenize();
    tml::parser::Parser parser(std::move(tokens));
    auto module_result = parser.parse_module("m001_test");
    if (!tml::is_ok(module_result)) {
        return -1;
    }
    auto& module = std::get<tml::parser::Module>(module_result);

    tml::cli::linter::LintResult result;
    tml::cli::linter::LintConfig config;
    // filepath_ is stored by reference — keep this alive for the lint() call.
    const std::filesystem::path filepath("m001_test.tml");
    tml::cli::linter::SemanticLinter linter(filepath, result, config);
    linter.lint(module);

    int count = 0;
    for (const auto& issue : result.issues) {
        if (issue.code == code) {
            count++;
        }
    }
    return count;
}

} // namespace

TEST(LinterAllocSizeTest, DirectShapeFires) {
    // `let p: *FakeInner = mem_alloc(<literal>)`.
    const char* src = R"(
        type FakeInner { a: I32, b: I32, c: I32 }
        func make() -> *FakeInner {
            let p: *FakeInner = mem_alloc(8)
            return p
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 1);
}

TEST(LinterAllocSizeTest, IntermediateShapeFires) {
    // The real specimen: allocate as *Unit with a literal size, then cast.
    const char* src = R"(
        type FakeInner { a: I32, b: I32, c: I32 }
        func make() -> *FakeInner {
            let p: *Unit = mem_alloc(8)
            let typed_ptr: *FakeInner = p as *FakeInner
            return typed_ptr
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 1);
}

TEST(LinterAllocSizeTest, CastInitializerShapeFires) {
    // `let p = mem_alloc(<literal>) as *FakeInner`.
    const char* src = R"(
        type FakeInner { a: I32, b: I32, c: I32 }
        func make() -> *FakeInner {
            let p = mem_alloc(12) as *FakeInner
            return p
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 1);
}

TEST(LinterAllocSizeTest, SizeOfFormStaysClean) {
    // Size derived from size_of[T]() — the correct pattern must not fire.
    const char* src = R"(
        type SafeInner { x: I32, y: I32 }
        func make() -> *SafeInner {
            let size: I64 = size_of[SafeInner]()
            let p: *Unit = mem_alloc(size)
            let typed: *SafeInner = p as *SafeInner
            return typed
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 0);
}

TEST(LinterAllocSizeTest, RawHeaderWithNoStructCastStaysClean) {
    // Literal size, but never cast to a named struct.
    const char* src = R"(
        func make() -> *Unit {
            let h: *Unit = mem_alloc(32)
            return h
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 0);
}

TEST(LinterAllocSizeTest, PrimitivePointerStaysClean) {
    // Literal size cast to a primitive pointer, not a struct.
    const char* src = R"(
        func make() -> *U8 {
            let b: *U8 = mem_alloc(16) as *U8
            return b
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 0);
}

TEST(LinterAllocSizeTest, NonLiteralSizeStaysClean) {
    // Arithmetic over size_of[T]() — size argument is not a bare literal.
    const char* src = R"(
        type SafeInner { x: I32, y: I32 }
        func make(n: I64) -> *SafeInner {
            let size: I64 = n * size_of[SafeInner]()
            let p: *SafeInner = mem_alloc(size)
            return p
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 0);
}

TEST(LinterAllocSizeTest, UnknownStructTypeStaysClean) {
    // Pointee type is not declared in this module — conservative skip.
    const char* src = R"(
        func make() -> *ImportedInner {
            let p: *ImportedInner = mem_alloc(8)
            return p
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 0);
}

TEST(LinterAllocSizeTest, FiresInsideImplMethod) {
    // The real specimens live in impl methods, not free functions.
    const char* src = R"(
        type FakeInner { a: I32, b: I32, c: I32 }
        type Wrapper { ptr: *FakeInner }
        impl Wrapper {
            func new() -> Wrapper {
                let p: *Unit = mem_alloc(8)
                let typed: *FakeInner = p as *FakeInner
                return Wrapper { ptr: typed }
            }
        }
    )";
    EXPECT_EQ(count_lint_issues(src, "M001"), 1);
}

TEST(LinterSemanticTest, DetectsTypeMismatch) {
    auto source = tml::lexer::Source::from_string(R"(
        func main() -> I32 {
            return true
        }
    )");
    tml::lexer::Lexer lexer(source);
    auto tokens = lexer.tokenize();
    tml::parser::Parser parser(std::move(tokens));
    auto module_result = parser.parse_module("test");
    EXPECT_TRUE(tml::is_ok(module_result));

    auto& module = std::get<tml::parser::Module>(module_result);
    tml::types::TypeChecker checker;
    auto env_result = checker.check_module(module);
    EXPECT_TRUE(tml::is_err(env_result)) << "Type mismatch should be detected";
}
