// IR assertions for the codegen decorators @inline, @repr and @packed.
//
// Each source is compiled by the generators that honour the decorator:
//   - the AST generator (LLVMIRGen), used for files with imports or generics;
//   - the MIR generator (HIR -> THIR -> MIR -> MirCodegen), used for other files,
//     built the same way as the query pipeline's CodegenUnit provider.
// The MIR generator honours @inline but not @repr or @packed, so those two are
// asserted on the AST generator only.

#include "codegen/llvm/llvm_ir_gen.hpp"
#include "codegen/mir_codegen.hpp"
#include "hir/hir_builder.hpp"
#include "lexer/lexer.hpp"
#include "lexer/source.hpp"
#include "mir/mir_pass.hpp"
#include "mir/thir_mir_builder.hpp"
#include "parser/parser.hpp"
#include "thir/thir_lower.hpp"
#include "traits/solver.hpp"
#include "types/checker.hpp"

#include <gtest/gtest.h>
#include <memory>
#include <string>

using namespace tml;

namespace {

class DecoratorIrTest : public ::testing::Test {
protected:
    std::unique_ptr<lexer::Source> source_;
    std::unique_ptr<parser::Module> module_;
    std::unique_ptr<types::TypeEnv> env_;

    // Parses and type-checks `code`; returns false (with a test failure) on error.
    auto check(const std::string& code) -> bool {
        source_ = std::make_unique<lexer::Source>(lexer::Source::from_string(code));
        lexer::Lexer lex(*source_);
        auto tokens = lex.tokenize();
        parser::Parser parser(std::move(tokens));
        auto module_result = parser.parse_module("decorator_ir");
        if (!is_ok(module_result)) {
            ADD_FAILURE() << "parse failed";
            return false;
        }
        module_ = std::make_unique<parser::Module>(
            std::move(std::get<parser::Module>(module_result)));
        types::TypeChecker checker;
        auto env_result = checker.check_module(*module_);
        if (!is_ok(env_result)) {
            ADD_FAILURE() << "type check failed";
            return false;
        }
        env_ = std::make_unique<types::TypeEnv>(std::move(std::get<types::TypeEnv>(env_result)));
        return true;
    }

    auto ast_ir(const std::string& code) -> std::string {
        if (!check(code)) {
            return "";
        }
        codegen::LLVMIRGen gen(*env_);
        auto ir_result = gen.generate(*module_);
        if (is_err(ir_result)) {
            for (const auto& err : std::get<std::vector<codegen::LLVMGenError>>(ir_result)) {
                ADD_FAILURE() << "AST codegen error: " << err.message;
            }
            return "";
        }
        return std::get<std::string>(ir_result);
    }

    auto mir_ir(const std::string& code) -> std::string {
        if (!check(code)) {
            return "";
        }
        auto env_copy = *env_;
        hir::HirBuilder hir_builder(env_copy);
        auto hir_module = hir_builder.lower_module(*module_);
        if (hir_builder.has_errors()) {
            ADD_FAILURE() << "HIR lowering failed";
            return "";
        }
        traits::TraitSolver solver(*env_);
        thir::ThirLower thir_lower(*env_, solver);
        auto thir_module = thir_lower.lower_module(hir_module);
        mir::ThirMirBuilder mir_builder(*env_);
        auto mir_module = mir_builder.build(thir_module);
        mir::PassManager pm(mir::OptLevel::O0);
        pm.configure_standard_pipeline(env_copy);
        pm.run(mir_module);
        codegen::MirCodegen mir_codegen;
        return mir_codegen.generate(mir_module);
    }

    // The `define` line of the first function whose name contains `needle`.
    static auto define_line(const std::string& ir, const std::string& needle) -> std::string {
        size_t pos = 0;
        while ((pos = ir.find("define ", pos)) != std::string::npos) {
            size_t eol = ir.find('\n', pos);
            std::string line = ir.substr(pos, eol == std::string::npos ? std::string::npos
                                                                         : eol - pos);
            size_t paren = line.find('(');
            if (line.substr(0, paren).find(needle) != std::string::npos) {
                return line;
            }
            pos = eol == std::string::npos ? ir.size() : eol;
        }
        return "";
    }

    // The body of the first function whose name contains `needle`.
    static auto function_body(const std::string& ir, const std::string& needle) -> std::string {
        std::string line = define_line(ir, needle);
        if (line.empty()) {
            return "";
        }
        size_t start = ir.find(line);
        size_t end = ir.find("\n}\n", start);
        return ir.substr(start, end == std::string::npos ? std::string::npos : end - start);
    }

    static void expect_noinline(const std::string& ir, const std::string& needle) {
        std::string line = define_line(ir, needle);
        ASSERT_FALSE(line.empty()) << "no definition for " << needle;
        EXPECT_NE(line.find(" noinline"), std::string::npos) << line;
        EXPECT_EQ(line.find("alwaysinline"), std::string::npos) << line;
    }

    static void expect_alwaysinline(const std::string& ir, const std::string& needle) {
        std::string line = define_line(ir, needle);
        ASSERT_FALSE(line.empty()) << "no definition for " << needle;
        EXPECT_NE(line.find(" alwaysinline"), std::string::npos) << line;
        EXPECT_EQ(line.find(" noinline"), std::string::npos) << line;
    }
};

const char* const kInlineSource = R"(
type Counter {
    value: I64,
}

impl Counter {
    @inline(never)
    func bump_never(this) -> I64 {
        return this.value + 1
    }

    @inline
    func bump_hint(this) -> I64 {
        return this.value + 2
    }

    @inline(always)
    func bump_always(this) -> I64 {
        return this.value + 3
    }
}

@inline(never)
func add_never(a: I64, b: I64) -> I64 {
    return a + b
}

@inline
func add_hint(a: I64, b: I64) -> I64 {
    return a * b
}

@inline(always)
func add_always(a: I64, b: I64) -> I64 {
    return a - b
}

func main() -> I32 {
    let c = Counter { value: 5 }
    let total = add_never(1, 2) + add_hint(3, 4) + add_always(9, 1) + c.bump_never() + c.bump_hint() + c.bump_always()
    if total == 44 {
        return 0
    }
    return 1
}
)";

const char* const kReprSource = R"(
@repr(U8)
type Mode {
    Off,
    Low,
    High,
}

@repr(I64)
type Wide {
    First,
    Second,
}

func pick(n: I64) -> Mode {
    if n == 0 {
        return Mode::Off
    }
    if n == 1 {
        return Mode::Low
    }
    return Mode::High
}

func level(m: Mode) -> I64 {
    when m {
        Off => 0,
        Low => 1,
        High => 2,
    }
}

func wide_index(w: Wide) -> I64 {
    when w {
        First => 10,
        Second => 20,
    }
}

func main() -> I32 {
    let total = level(pick(0)) + level(pick(1)) + level(pick(2)) + wide_index(Wide::Second)
    if total == 23 {
        return 0
    }
    return 1
}
)";

const char* const kPackedSource = R"(
@packed
type Header {
    tag: U8,
    size: I32,
}

@packed
type Pair[A, B] {
    first: A,
    second: B,
}

func main() -> I32 {
    let h = Header { tag: 1, size: 2 }
    let p = Pair[U8, I32] { first: 3, second: 4 }
    if h.size + p.second == 6 {
        return 0
    }
    return 1
}
)";

} // namespace

// ============================================================================
// @inline — both generators
// ============================================================================

TEST_F(DecoratorIrTest, InlineFormsAstGenerator) {
    auto ir = ast_ir(kInlineSource);
    ASSERT_FALSE(ir.empty());
    expect_noinline(ir, "add_never");
    expect_alwaysinline(ir, "add_hint");
    expect_alwaysinline(ir, "add_always");
    expect_noinline(ir, "bump_never");
    expect_alwaysinline(ir, "bump_hint");
    expect_alwaysinline(ir, "bump_always");
}

TEST_F(DecoratorIrTest, InlineFormsMirGenerator) {
    auto ir = mir_ir(kInlineSource);
    ASSERT_FALSE(ir.empty());
    expect_noinline(ir, "add_never");
    expect_alwaysinline(ir, "add_hint");
    expect_alwaysinline(ir, "add_always");
    expect_noinline(ir, "bump_never");
    expect_alwaysinline(ir, "bump_hint");
    expect_alwaysinline(ir, "bump_always");
}

// ============================================================================
// @repr — AST generator
// ============================================================================

TEST_F(DecoratorIrTest, ReprU8TagAstGenerator) {
    auto ir = ast_ir(kReprSource);
    ASSERT_FALSE(ir.empty());
    EXPECT_NE(ir.find("%struct.Mode = type { i8 }"), std::string::npos);
    EXPECT_EQ(ir.find("%struct.Mode = type { i32 }"), std::string::npos);

    std::string pick = function_body(ir, "pick");
    ASSERT_FALSE(pick.empty());
    EXPECT_NE(pick.find("store i8 "), std::string::npos) << pick;
    EXPECT_EQ(pick.find("store i32 "), std::string::npos) << pick;

    std::string level = function_body(ir, "level");
    ASSERT_FALSE(level.empty());
    EXPECT_NE(level.find("load i8, ptr"), std::string::npos) << level;
    EXPECT_EQ(level.find("load i32, ptr"), std::string::npos) << level;
}

TEST_F(DecoratorIrTest, ReprI64TagAstGenerator) {
    auto ir = ast_ir(kReprSource);
    ASSERT_FALSE(ir.empty());
    EXPECT_NE(ir.find("%struct.Wide = type { i64 }"), std::string::npos);

    std::string wide = function_body(ir, "wide_index");
    ASSERT_FALSE(wide.empty());
    EXPECT_NE(wide.find("load i64, ptr"), std::string::npos) << wide;
}

// ============================================================================
// @packed — AST generator
// ============================================================================

TEST_F(DecoratorIrTest, PackedStructAstGenerator) {
    auto ir = ast_ir(kPackedSource);
    ASSERT_FALSE(ir.empty());
    EXPECT_NE(ir.find("%struct.Header = type <{ i8, i32 }>"), std::string::npos);
}

TEST_F(DecoratorIrTest, PackedGenericStructAstGenerator) {
    auto ir = ast_ir(kPackedSource);
    ASSERT_FALSE(ir.empty());
    EXPECT_NE(ir.find("%struct.Pair__U8__I32 = type <{ i8, i32 }>"), std::string::npos);
}
