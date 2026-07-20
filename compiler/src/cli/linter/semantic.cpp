TML_MODULE("tools")

//! # Semantic Linting
//!
//! This file implements AST-based semantic linting for TML source files.
//! Semantic analysis requires parsing and understanding the code structure.
//!
//! ## Semantic Rules
//!
//! | Category         | Checks                                |
//! |------------------|---------------------------------------|
//! | Naming           | snake_case funcs, PascalCase types    |
//! | Unused           | Variables, functions, imports         |
//! | Complexity       | Function length, nesting depth        |
//! | Shadowing        | Variable shadowing warnings           |
//!
//! ## Analysis Passes
//!
//! 1. **Collection**: Gather all declarations and usages
//! 2. **Naming**: Check identifier naming conventions
//! 3. **Unused**: Find items that are declared but never used
//! 4. **Complexity**: Analyze code complexity metrics

#include "linter_internal.hpp"

namespace tml::cli::linter {

// ============================================================================
// Semantic Linter
// ============================================================================

/// Constructs a SemanticLinter for a given file.
SemanticLinter::SemanticLinter(const fs::path& filepath, LintResult& result,
                               const LintConfig& config)
    : filepath_(filepath), result_(result), config_(config) {}

void SemanticLinter::lint(const parser::Module& module) {
    // First pass: collect all declarations and usages
    collect_declarations(module);

    // Check naming conventions
    if (config_.check_naming) {
        check_naming_conventions(module);
    }

    // Check for unused items
    if (config_.check_unused) {
        check_unused_items();
    }

    // Check complexity
    if (config_.check_complexity) {
        check_complexity(module);
    }

    // Check hand-rolled allocation sizes (M001)
    if (config_.check_alloc_size && config_.is_rule_enabled(RULE_ALLOC_SIZE)) {
        check_alloc_sizes(module);
    }
}

void SemanticLinter::collect_declarations(const parser::Module& module) {
    // First, collect imports (module-level)
    for (const auto& decl : module.decls) {
        if (decl->is<parser::UseDecl>()) {
            collect_import_info(decl->as<parser::UseDecl>());
        }
    }

    // Then process each function separately for variable tracking
    for (const auto& decl : module.decls) {
        if (decl->is<parser::FuncDecl>()) {
            analyze_function(decl->as<parser::FuncDecl>());
        }
    }
}

void SemanticLinter::collect_import_info(const parser::UseDecl& use_decl) {
    // Get the last segment of the path as the imported name
    if (!use_decl.path.segments.empty()) {
        std::string import_name = use_decl.path.segments.back();
        std::string full_path;
        for (size_t i = 0; i < use_decl.path.segments.size(); ++i) {
            if (i > 0)
                full_path += "::";
            full_path += use_decl.path.segments[i];
        }

        // Handle alias
        if (use_decl.alias) {
            import_name = use_decl.alias.value();
        }

        // Handle grouped imports: use std::math::{abs, sqrt}
        if (use_decl.symbols) {
            for (const auto& sym : use_decl.symbols.value()) {
                imports_[sym] = {use_decl.span, full_path + "::" + sym, false};
            }
        } else if (!use_decl.is_glob) {
            imports_[import_name] = {use_decl.span, full_path, false};
        }
    }
}

void SemanticLinter::analyze_function(const parser::FuncDecl& func) {
    // Clear function-local state
    variables_.clear();
    used_identifiers_.clear();

    // Collect parameters
    for (const auto& param : func.params) {
        std::string param_name = get_pattern_name(*param.pattern);
        if (!param_name.empty() && param_name[0] != '_') {
            variables_[param_name] = {param.span, false, true};
        }
    }

    // Collect variables and usages from body
    if (func.body) {
        collect_block_vars(func.body.value());
    }

    // Check for unused variables/params in this function
    check_unused_in_function();
}

void SemanticLinter::check_unused_in_function() {
    // Check unused variables
    if (config_.is_rule_enabled(RULE_UNUSED_VAR)) {
        for (const auto& [name, info] : variables_) {
            if (!info.is_used && !info.is_param) {
                add_issue(info.span, RULE_UNUSED_VAR, "unused variable '" + name + "'",
                          Severity::Warning, "prefix with underscore to silence: _" + name);
            }
        }
    }

    // Check unused parameters
    if (config_.is_rule_enabled(RULE_UNUSED_PARAM)) {
        for (const auto& [name, info] : variables_) {
            if (!info.is_used && info.is_param) {
                add_issue(info.span, RULE_UNUSED_PARAM, "unused parameter '" + name + "'",
                          Severity::Warning, "prefix with underscore to silence: _" + name);
            }
        }
    }
}

void SemanticLinter::collect_block_vars(const parser::BlockExpr& block) {
    for (const auto& stmt : block.stmts) {
        collect_stmt_vars(*stmt);
    }
    if (block.expr) {
        collect_expr_usages(*block.expr.value());
    }
}

void SemanticLinter::collect_stmt_vars(const parser::Stmt& stmt) {
    if (stmt.is<parser::LetStmt>()) {
        const auto& let_stmt = stmt.as<parser::LetStmt>();
        std::string var_name = get_pattern_name(*let_stmt.pattern);
        if (!var_name.empty() && var_name[0] != '_') {
            variables_[var_name] = {let_stmt.span, false, false};
        }
        if (let_stmt.init) {
            collect_expr_usages(*let_stmt.init.value());
        }
    } else if (stmt.is<parser::VarStmt>()) {
        const auto& var_stmt = stmt.as<parser::VarStmt>();
        if (!var_stmt.name.empty() && var_stmt.name[0] != '_') {
            variables_[var_stmt.name] = {var_stmt.span, false, false};
        }
        collect_expr_usages(*var_stmt.init);
    } else if (stmt.is<parser::ExprStmt>()) {
        const auto& expr_stmt = stmt.as<parser::ExprStmt>();
        collect_expr_usages(*expr_stmt.expr);
    }
}

void SemanticLinter::collect_expr_usages(const parser::Expr& expr) {
    if (expr.is<parser::IdentExpr>()) {
        const auto& ident = expr.as<parser::IdentExpr>();
        used_identifiers_.insert(ident.name);
        // Mark variable as used
        auto it = variables_.find(ident.name);
        if (it != variables_.end()) {
            it->second.is_used = true;
        }
        // Mark import as used
        auto import_it = imports_.find(ident.name);
        if (import_it != imports_.end()) {
            import_it->second.is_used = true;
        }
    } else if (expr.is<parser::PathExpr>()) {
        const auto& path = expr.as<parser::PathExpr>();
        if (!path.path.segments.empty()) {
            // First segment might be an import
            auto import_it = imports_.find(path.path.segments[0]);
            if (import_it != imports_.end()) {
                import_it->second.is_used = true;
            }
        }
    } else if (expr.is<parser::BinaryExpr>()) {
        const auto& bin = expr.as<parser::BinaryExpr>();
        collect_expr_usages(*bin.left);
        collect_expr_usages(*bin.right);
    } else if (expr.is<parser::UnaryExpr>()) {
        const auto& un = expr.as<parser::UnaryExpr>();
        collect_expr_usages(*un.operand);
    } else if (expr.is<parser::CallExpr>()) {
        const auto& call = expr.as<parser::CallExpr>();
        collect_expr_usages(*call.callee);
        for (const auto& arg : call.args) {
            collect_expr_usages(*arg);
        }
    } else if (expr.is<parser::MethodCallExpr>()) {
        const auto& method = expr.as<parser::MethodCallExpr>();
        collect_expr_usages(*method.receiver);
        for (const auto& arg : method.args) {
            collect_expr_usages(*arg);
        }
    } else if (expr.is<parser::FieldExpr>()) {
        const auto& field = expr.as<parser::FieldExpr>();
        collect_expr_usages(*field.object);
    } else if (expr.is<parser::IndexExpr>()) {
        const auto& idx = expr.as<parser::IndexExpr>();
        collect_expr_usages(*idx.object);
        collect_expr_usages(*idx.index);
    } else if (expr.is<parser::IfExpr>()) {
        const auto& if_expr = expr.as<parser::IfExpr>();
        collect_expr_usages(*if_expr.condition);
        collect_expr_usages(*if_expr.then_branch);
        if (if_expr.else_branch) {
            collect_expr_usages(*if_expr.else_branch.value());
        }
    } else if (expr.is<parser::BlockExpr>()) {
        collect_block_vars(expr.as<parser::BlockExpr>());
    } else if (expr.is<parser::LoopExpr>()) {
        const auto& loop = expr.as<parser::LoopExpr>();
        collect_expr_usages(*loop.body);
    } else if (expr.is<parser::WhileExpr>()) {
        const auto& while_expr = expr.as<parser::WhileExpr>();
        collect_expr_usages(*while_expr.condition);
        collect_expr_usages(*while_expr.body);
    } else if (expr.is<parser::ForExpr>()) {
        const auto& for_expr = expr.as<parser::ForExpr>();
        collect_expr_usages(*for_expr.iter);
        collect_expr_usages(*for_expr.body);
    } else if (expr.is<parser::ReturnExpr>()) {
        const auto& ret = expr.as<parser::ReturnExpr>();
        if (ret.value) {
            collect_expr_usages(*ret.value.value());
        }
    } else if (expr.is<parser::ArrayExpr>()) {
        const auto& arr = expr.as<parser::ArrayExpr>();
        if (std::holds_alternative<std::vector<parser::ExprPtr>>(arr.kind)) {
            const auto& elems = std::get<std::vector<parser::ExprPtr>>(arr.kind);
            for (const auto& elem : elems) {
                collect_expr_usages(*elem);
            }
        } else {
            const auto& repeat_pair =
                std::get<std::pair<parser::ExprPtr, parser::ExprPtr>>(arr.kind);
            collect_expr_usages(*repeat_pair.first);
            collect_expr_usages(*repeat_pair.second);
        }
    } else if (expr.is<parser::TupleExpr>()) {
        const auto& tup = expr.as<parser::TupleExpr>();
        for (const auto& elem : tup.elements) {
            collect_expr_usages(*elem);
        }
    } else if (expr.is<parser::StructExpr>()) {
        const auto& s = expr.as<parser::StructExpr>();
        // Check if struct name is an import
        if (!s.path.segments.empty()) {
            auto import_it = imports_.find(s.path.segments[0]);
            if (import_it != imports_.end()) {
                import_it->second.is_used = true;
            }
        }
        for (const auto& field : s.fields) {
            collect_expr_usages(*field.second);
        }
        if (s.base) {
            collect_expr_usages(*s.base.value());
        }
    } else if (expr.is<parser::WhenExpr>()) {
        const auto& when = expr.as<parser::WhenExpr>();
        collect_expr_usages(*when.scrutinee);
        for (const auto& arm : when.arms) {
            collect_expr_usages(*arm.body);
            if (arm.guard) {
                collect_expr_usages(*arm.guard.value());
            }
        }
    } else if (expr.is<parser::ClosureExpr>()) {
        const auto& closure = expr.as<parser::ClosureExpr>();
        collect_expr_usages(*closure.body);
    } else if (expr.is<parser::CastExpr>()) {
        const auto& cast = expr.as<parser::CastExpr>();
        collect_expr_usages(*cast.expr);
    } else if (expr.is<parser::TryExpr>()) {
        const auto& try_expr = expr.as<parser::TryExpr>();
        collect_expr_usages(*try_expr.expr);
    }
}

void SemanticLinter::check_unused_items() {
    // Check unused imports (module-level)
    if (config_.is_rule_enabled(RULE_UNUSED_IMPORT)) {
        for (const auto& [name, info] : imports_) {
            if (!info.is_used) {
                add_issue(info.span, RULE_UNUSED_IMPORT, "unused import '" + name + "'",
                          Severity::Warning, "remove the unused import");
            }
        }
    }
}

void SemanticLinter::check_naming_conventions(const parser::Module& module) {
    for (const auto& decl : module.decls) {
        if (decl->is<parser::FuncDecl>()) {
            const auto& func = decl->as<parser::FuncDecl>();
            // Skip test functions (may have different naming)
            bool is_test = false;
            for (const auto& decorator : func.decorators) {
                if (decorator.name == "test" || decorator.name == "bench") {
                    is_test = true;
                    break;
                }
            }

            if (!is_test && config_.is_rule_enabled(RULE_NAMING_FUNC) &&
                !is_snake_case(func.name)) {
                add_issue(func.span, RULE_NAMING_FUNC,
                          "function '" + func.name + "' should use snake_case", Severity::Warning);
            }

            // Check parameter naming
            if (config_.is_rule_enabled(RULE_NAMING_VAR)) {
                for (const auto& param : func.params) {
                    std::string param_name = get_pattern_name(*param.pattern);
                    if (!param_name.empty() && !is_snake_case(param_name)) {
                        add_issue(param.span, RULE_NAMING_VAR,
                                  "parameter '" + param_name + "' should use snake_case",
                                  Severity::Warning);
                    }
                }
            }
        } else if (decl->is<parser::StructDecl>()) {
            const auto& s = decl->as<parser::StructDecl>();
            if (config_.is_rule_enabled(RULE_NAMING_TYPE) && !is_pascal_case(s.name)) {
                add_issue(s.span, RULE_NAMING_TYPE, "struct '" + s.name + "' should use PascalCase",
                          Severity::Warning);
            }
            // Check field naming
            if (config_.is_rule_enabled(RULE_NAMING_VAR)) {
                for (const auto& field : s.fields) {
                    if (!is_snake_case(field.name)) {
                        add_issue(field.span, RULE_NAMING_VAR,
                                  "field '" + field.name + "' should use snake_case",
                                  Severity::Warning);
                    }
                }
            }
        } else if (decl->is<parser::EnumDecl>()) {
            const auto& e = decl->as<parser::EnumDecl>();
            if (config_.is_rule_enabled(RULE_NAMING_TYPE) && !is_pascal_case(e.name)) {
                add_issue(e.span, RULE_NAMING_TYPE, "enum '" + e.name + "' should use PascalCase",
                          Severity::Warning);
            }
            // Variants should be PascalCase
            if (config_.is_rule_enabled(RULE_NAMING_TYPE)) {
                for (const auto& variant : e.variants) {
                    if (!is_pascal_case(variant.name)) {
                        add_issue(variant.span, RULE_NAMING_TYPE,
                                  "variant '" + variant.name + "' should use PascalCase",
                                  Severity::Warning);
                    }
                }
            }
        } else if (decl->is<parser::ConstDecl>()) {
            const auto& c = decl->as<parser::ConstDecl>();
            if (config_.is_rule_enabled(RULE_NAMING_CONST) && !is_upper_snake_case(c.name)) {
                add_issue(c.span, RULE_NAMING_CONST,
                          "constant '" + c.name + "' should use UPPER_SNAKE_CASE",
                          Severity::Warning);
            }
        } else if (decl->is<parser::TraitDecl>()) {
            const auto& t = decl->as<parser::TraitDecl>();
            if (config_.is_rule_enabled(RULE_NAMING_TYPE) && !is_pascal_case(t.name)) {
                add_issue(t.span, RULE_NAMING_TYPE,
                          "behavior '" + t.name + "' should use PascalCase", Severity::Warning);
            }
        }
    }
}

void SemanticLinter::check_complexity(const parser::Module& module) {
    for (const auto& decl : module.decls) {
        if (decl->is<parser::FuncDecl>()) {
            const auto& func = decl->as<parser::FuncDecl>();
            check_function_complexity(func);
        }
    }
}

void SemanticLinter::check_function_complexity(const parser::FuncDecl& func) {
    if (!func.body)
        return;

    // Count statements (simple line count approximation)
    if (config_.is_rule_enabled(RULE_FUNC_LENGTH)) {
        int stmt_count = count_statements(func.body.value());
        if (stmt_count > config_.max_function_lines) {
            add_issue(func.span, RULE_FUNC_LENGTH,
                      "function '" + func.name + "' has " + std::to_string(stmt_count) +
                          " statements (max " + std::to_string(config_.max_function_lines) + ")",
                      Severity::Warning);
        }
    }

    // Calculate cyclomatic complexity
    if (config_.is_rule_enabled(RULE_CYCLOMATIC)) {
        int complexity = calculate_cyclomatic_complexity(func.body.value());
        if (complexity > config_.max_cyclomatic_complexity) {
            add_issue(func.span, RULE_CYCLOMATIC,
                      "function '" + func.name + "' has cyclomatic complexity " +
                          std::to_string(complexity) + " (max " +
                          std::to_string(config_.max_cyclomatic_complexity) + ")",
                      Severity::Warning);
        }
    }

    // Check nesting depth
    if (config_.is_rule_enabled(RULE_NESTING)) {
        int max_depth = calculate_max_nesting(func.body.value());
        if (max_depth > config_.max_nesting_depth) {
            add_issue(func.span, RULE_NESTING,
                      "function '" + func.name + "' has nesting depth " +
                          std::to_string(max_depth) + " (max " +
                          std::to_string(config_.max_nesting_depth) + ")",
                      Severity::Warning);
        }
    }
}

int SemanticLinter::count_statements(const parser::BlockExpr& block) {
    int count = 0;
    for (const auto& stmt : block.stmts) {
        count++;
        // Recursively count nested blocks
        if (stmt->is<parser::ExprStmt>()) {
            const auto& expr_stmt = stmt->as<parser::ExprStmt>();
            count += count_expr_statements(*expr_stmt.expr);
        }
    }
    return count;
}

int SemanticLinter::count_expr_statements(const parser::Expr& expr) {
    int count = 0;
    if (expr.is<parser::IfExpr>()) {
        const auto& if_expr = expr.as<parser::IfExpr>();
        if (if_expr.then_branch->is<parser::BlockExpr>()) {
            count += count_statements(if_expr.then_branch->as<parser::BlockExpr>());
        }
        if (if_expr.else_branch && if_expr.else_branch.value()->is<parser::BlockExpr>()) {
            count += count_statements(if_expr.else_branch.value()->as<parser::BlockExpr>());
        }
    } else if (expr.is<parser::LoopExpr>()) {
        const auto& loop = expr.as<parser::LoopExpr>();
        if (loop.body->is<parser::BlockExpr>()) {
            count += count_statements(loop.body->as<parser::BlockExpr>());
        }
    } else if (expr.is<parser::WhileExpr>()) {
        const auto& while_expr = expr.as<parser::WhileExpr>();
        if (while_expr.body->is<parser::BlockExpr>()) {
            count += count_statements(while_expr.body->as<parser::BlockExpr>());
        }
    } else if (expr.is<parser::ForExpr>()) {
        const auto& for_expr = expr.as<parser::ForExpr>();
        if (for_expr.body->is<parser::BlockExpr>()) {
            count += count_statements(for_expr.body->as<parser::BlockExpr>());
        }
    } else if (expr.is<parser::BlockExpr>()) {
        count += count_statements(expr.as<parser::BlockExpr>());
    }
    return count;
}

int SemanticLinter::calculate_cyclomatic_complexity(const parser::BlockExpr& block) {
    // Cyclomatic complexity = 1 + number of decision points
    int complexity = 1;

    for (const auto& stmt : block.stmts) {
        complexity += count_decision_points(*stmt);
    }

    return complexity;
}

int SemanticLinter::count_decision_points(const parser::Stmt& stmt) {
    int count = 0;

    if (stmt.is<parser::ExprStmt>()) {
        const auto& expr_stmt = stmt.as<parser::ExprStmt>();
        count += count_expr_decision_points(*expr_stmt.expr);
    }

    return count;
}

int SemanticLinter::count_expr_decision_points(const parser::Expr& expr) {
    int count = 0;

    if (expr.is<parser::IfExpr>()) {
        count++; // if itself is a decision point
        const auto& if_expr = expr.as<parser::IfExpr>();
        if (if_expr.then_branch->is<parser::BlockExpr>()) {
            for (const auto& stmt : if_expr.then_branch->as<parser::BlockExpr>().stmts) {
                count += count_decision_points(*stmt);
            }
        }
        if (if_expr.else_branch && if_expr.else_branch.value()->is<parser::BlockExpr>()) {
            for (const auto& stmt : if_expr.else_branch.value()->as<parser::BlockExpr>().stmts) {
                count += count_decision_points(*stmt);
            }
        }
    } else if (expr.is<parser::LoopExpr>()) {
        count++; // loop is a decision point
        const auto& loop = expr.as<parser::LoopExpr>();
        if (loop.body->is<parser::BlockExpr>()) {
            for (const auto& stmt : loop.body->as<parser::BlockExpr>().stmts) {
                count += count_decision_points(*stmt);
            }
        }
    } else if (expr.is<parser::WhileExpr>()) {
        count++; // while is a decision point
        const auto& while_expr = expr.as<parser::WhileExpr>();
        if (while_expr.body->is<parser::BlockExpr>()) {
            for (const auto& stmt : while_expr.body->as<parser::BlockExpr>().stmts) {
                count += count_decision_points(*stmt);
            }
        }
    } else if (expr.is<parser::ForExpr>()) {
        count++; // for is a decision point
        const auto& for_expr = expr.as<parser::ForExpr>();
        if (for_expr.body->is<parser::BlockExpr>()) {
            for (const auto& stmt : for_expr.body->as<parser::BlockExpr>().stmts) {
                count += count_decision_points(*stmt);
            }
        }
    } else if (expr.is<parser::WhenExpr>()) {
        const auto& when_expr = expr.as<parser::WhenExpr>();
        count += static_cast<int>(when_expr.arms.size()); // Each arm is a decision point
    } else if (expr.is<parser::BinaryExpr>()) {
        const auto& bin = expr.as<parser::BinaryExpr>();
        if (bin.op == parser::BinaryOp::And || bin.op == parser::BinaryOp::Or) {
            count++; // Short-circuit operators are decision points
        }
        count += count_expr_decision_points(*bin.left);
        count += count_expr_decision_points(*bin.right);
    }

    return count;
}

int SemanticLinter::calculate_max_nesting(const parser::BlockExpr& block, int current_depth) {
    int max_depth = current_depth;

    for (const auto& stmt : block.stmts) {
        if (stmt->is<parser::ExprStmt>()) {
            const auto& expr_stmt = stmt->as<parser::ExprStmt>();
            int depth = calculate_expr_nesting(*expr_stmt.expr, current_depth);
            max_depth = std::max(max_depth, depth);
        }
    }

    return max_depth;
}

int SemanticLinter::calculate_expr_nesting(const parser::Expr& expr, int current_depth) {
    int max_depth = current_depth;

    if (expr.is<parser::IfExpr>()) {
        const auto& if_expr = expr.as<parser::IfExpr>();
        if (if_expr.then_branch->is<parser::BlockExpr>()) {
            int then_depth = calculate_max_nesting(if_expr.then_branch->as<parser::BlockExpr>(),
                                                   current_depth + 1);
            max_depth = std::max(max_depth, then_depth);
        }
        if (if_expr.else_branch && if_expr.else_branch.value()->is<parser::BlockExpr>()) {
            int else_depth = calculate_max_nesting(
                if_expr.else_branch.value()->as<parser::BlockExpr>(), current_depth + 1);
            max_depth = std::max(max_depth, else_depth);
        }
    } else if (expr.is<parser::LoopExpr>()) {
        const auto& loop = expr.as<parser::LoopExpr>();
        if (loop.body->is<parser::BlockExpr>()) {
            int loop_depth =
                calculate_max_nesting(loop.body->as<parser::BlockExpr>(), current_depth + 1);
            max_depth = std::max(max_depth, loop_depth);
        }
    } else if (expr.is<parser::WhileExpr>()) {
        const auto& while_expr = expr.as<parser::WhileExpr>();
        if (while_expr.body->is<parser::BlockExpr>()) {
            int while_depth =
                calculate_max_nesting(while_expr.body->as<parser::BlockExpr>(), current_depth + 1);
            max_depth = std::max(max_depth, while_depth);
        }
    } else if (expr.is<parser::ForExpr>()) {
        const auto& for_expr = expr.as<parser::ForExpr>();
        if (for_expr.body->is<parser::BlockExpr>()) {
            int for_depth =
                calculate_max_nesting(for_expr.body->as<parser::BlockExpr>(), current_depth + 1);
            max_depth = std::max(max_depth, for_depth);
        }
    } else if (expr.is<parser::BlockExpr>()) {
        int block_depth = calculate_max_nesting(expr.as<parser::BlockExpr>(), current_depth + 1);
        max_depth = std::max(max_depth, block_depth);
    }

    return max_depth;
}

// ============================================================================
// M001 — Hand-rolled allocation sizes that drift from the real struct type
// ============================================================================

namespace {

/// The primitive / non-struct type allowlist. A `*T` pointing at one of these
/// is never flagged by M001 (they have no fields that can silently drift).
bool is_primitive_alloc_type(const std::string& name) {
    static const std::set<std::string> primitives = {
        "U8",  "U16", "U32",   "U64",  "I8",   "I16",  "I32", "I64",
        "ISize", "USize", "F32", "F64", "Bool", "Char", "Str", "Byte", "Unit"};
    return primitives.find(name) != primitives.end();
}

/// Extracts the simple callee name from a call target: `mem_alloc` from an
/// `IdentExpr`, or the last path segment from a qualified `PathExpr`.
std::string alloc_callee_name(const parser::Expr& callee) {
    if (callee.is<parser::IdentExpr>()) {
        return callee.as<parser::IdentExpr>().name;
    }
    if (callee.is<parser::PathExpr>()) {
        const auto& path = callee.as<parser::PathExpr>();
        if (!path.path.segments.empty()) {
            return path.path.segments.back();
        }
    }
    return "";
}

} // namespace

bool SemanticLinter::alloc_literal_size(const parser::Expr& expr, SourceSpan& call_span,
                                        uint64_t& value) const {
    if (!expr.is<parser::CallExpr>()) {
        return false;
    }
    const auto& call = expr.as<parser::CallExpr>();
    std::string name = alloc_callee_name(*call.callee);

    // Which argument carries the byte count.
    int size_idx = -1;
    if (name == "mem_alloc" || name == "buf_mem_alloc") {
        size_idx = 0;
    } else if (name == "mem_realloc") {
        // mem_realloc(ptr, size) — size is the second argument.
        size_idx = (call.args.size() >= 2) ? 1 : 0;
    } else {
        return false;
    }

    if (size_idx < 0 || static_cast<size_t>(size_idx) >= call.args.size()) {
        return false;
    }
    const auto& arg = *call.args[static_cast<size_t>(size_idx)];
    if (!arg.is<parser::LiteralExpr>()) {
        return false;
    }
    const auto& lit = arg.as<parser::LiteralExpr>();
    if (lit.token.kind != lexer::TokenKind::IntLiteral) {
        return false;
    }
    value = lit.token.int_value().value;
    call_span = call.span;
    return true;
}

std::string SemanticLinter::pointer_struct_target(const parser::Type& type) const {
    if (!type.is<parser::PtrType>()) {
        return "";
    }
    const auto& ptr = type.as<parser::PtrType>();
    if (!ptr.inner || !ptr.inner->is<parser::NamedType>()) {
        return "";
    }
    const auto& named = ptr.inner->as<parser::NamedType>();
    if (named.path.segments.empty()) {
        return "";
    }
    // Base name of the pointee (handles generics: `SharedInner[T]` -> `SharedInner`).
    std::string base = named.path.segments.back();
    if (is_primitive_alloc_type(base)) {
        return "";
    }
    // Conservative: only fire when the type is a struct/union declared in this
    // module (so we know its size is knowable). Unknown/imported types are skipped.
    if (struct_types_.find(base) == struct_types_.end()) {
        return "";
    }
    return base;
}

void SemanticLinter::emit_alloc_size_issue(const SourceSpan& call_span, uint64_t size,
                                           const std::string& struct_name) {
    add_issue(call_span, RULE_ALLOC_SIZE,
              "allocation size is a literal (" + std::to_string(size) +
                  ") but the result is used as a pointer to struct '" + struct_name + "'",
              Severity::Warning, "use size_of[" + struct_name + "]() instead of the literal " +
                                      std::to_string(size));
}

void SemanticLinter::collect_struct_types(const parser::Module& module) {
    struct_types_.clear();
    for (const auto& decl : module.decls) {
        if (decl->is<parser::StructDecl>()) {
            struct_types_.insert(decl->as<parser::StructDecl>().name);
        } else if (decl->is<parser::UnionDecl>()) {
            struct_types_.insert(decl->as<parser::UnionDecl>().name);
        } else if (decl->is<parser::ModDecl>()) {
            const auto& mod = decl->as<parser::ModDecl>();
            if (mod.items) {
                for (const auto& item : mod.items.value()) {
                    if (item->is<parser::StructDecl>()) {
                        struct_types_.insert(item->as<parser::StructDecl>().name);
                    } else if (item->is<parser::UnionDecl>()) {
                        struct_types_.insert(item->as<parser::UnionDecl>().name);
                    }
                }
            }
        }
    }
}

void SemanticLinter::check_alloc_sizes(const parser::Module& module) {
    collect_struct_types(module);

    for (const auto& decl : module.decls) {
        if (decl->is<parser::FuncDecl>()) {
            check_func_alloc_sizes(decl->as<parser::FuncDecl>());
        } else if (decl->is<parser::ImplDecl>()) {
            for (const auto& method : decl->as<parser::ImplDecl>().methods) {
                check_func_alloc_sizes(method);
            }
        } else if (decl->is<parser::TraitDecl>()) {
            for (const auto& method : decl->as<parser::TraitDecl>().methods) {
                check_func_alloc_sizes(method);
            }
        } else if (decl->is<parser::ModDecl>()) {
            const auto& mod = decl->as<parser::ModDecl>();
            if (mod.items) {
                for (const auto& item : mod.items.value()) {
                    if (item->is<parser::FuncDecl>()) {
                        check_func_alloc_sizes(item->as<parser::FuncDecl>());
                    } else if (item->is<parser::ImplDecl>()) {
                        for (const auto& method : item->as<parser::ImplDecl>().methods) {
                            check_func_alloc_sizes(method);
                        }
                    }
                }
            }
        }
    }
}

void SemanticLinter::check_func_alloc_sizes(const parser::FuncDecl& func) {
    if (!func.body) {
        return;
    }
    alloc_bindings_.clear();
    // Pass 1: collect alloc bindings and flag the direct shape.
    walk_alloc_block(func.body.value(), AllocPhase::Collect);
    // Pass 2: flag the intermediate shape (`binding as *NamedStruct`).
    walk_alloc_block(func.body.value(), AllocPhase::FindCasts);
}

void SemanticLinter::walk_alloc_block(const parser::BlockExpr& block, AllocPhase phase) {
    for (const auto& stmt : block.stmts) {
        walk_alloc_stmt(*stmt, phase);
    }
    if (block.expr) {
        walk_alloc_expr(*block.expr.value(), phase);
    }
}

void SemanticLinter::walk_alloc_stmt(const parser::Stmt& stmt, AllocPhase phase) {
    if (stmt.is<parser::LetStmt>()) {
        const auto& let_stmt = stmt.as<parser::LetStmt>();
        if (let_stmt.init) {
            const parser::Expr& init = *let_stmt.init.value();
            std::string bname = get_pattern_name(*let_stmt.pattern);

            if (phase == AllocPhase::Collect) {
                SourceSpan cspan;
                uint64_t val = 0;
                // Case A: init is directly an alloc(<literal>) call.
                if (alloc_literal_size(init, cspan, val)) {
                    if (!bname.empty()) {
                        alloc_bindings_[bname] = {cspan, val, false};
                    }
                    // Direct shape: `let p: *Struct = mem_alloc(N)`.
                    if (let_stmt.type_annotation) {
                        std::string st = pointer_struct_target(*let_stmt.type_annotation.value());
                        if (!st.empty()) {
                            emit_alloc_size_issue(cspan, val, st);
                            if (!bname.empty()) {
                                alloc_bindings_[bname].reported = true;
                            }
                        }
                    }
                }
                // Case B: init is `mem_alloc(N) as *Struct`.
                else if (init.is<parser::CastExpr>()) {
                    const auto& cast = init.as<parser::CastExpr>();
                    if (cast.expr && alloc_literal_size(*cast.expr, cspan, val) && cast.target) {
                        std::string st = pointer_struct_target(*cast.target);
                        if (!st.empty()) {
                            emit_alloc_size_issue(cspan, val, st);
                        }
                    }
                }
            } else { // FindCasts
                // Case C: `let q: *Struct = p` where p is a raw alloc binding.
                if (init.is<parser::IdentExpr>() && let_stmt.type_annotation) {
                    const std::string& src = init.as<parser::IdentExpr>().name;
                    auto it = alloc_bindings_.find(src);
                    if (it != alloc_bindings_.end() && !it->second.reported) {
                        std::string st = pointer_struct_target(*let_stmt.type_annotation.value());
                        if (!st.empty()) {
                            emit_alloc_size_issue(it->second.call_span, it->second.size, st);
                            it->second.reported = true;
                        }
                    }
                }
            }
            walk_alloc_expr(init, phase);
        }
    } else if (stmt.is<parser::VarStmt>()) {
        const auto& var_stmt = stmt.as<parser::VarStmt>();
        if (phase == AllocPhase::Collect) {
            SourceSpan cspan;
            uint64_t val = 0;
            if (alloc_literal_size(*var_stmt.init, cspan, val)) {
                if (!var_stmt.name.empty()) {
                    alloc_bindings_[var_stmt.name] = {cspan, val, false};
                }
                if (var_stmt.type_annotation) {
                    std::string st = pointer_struct_target(*var_stmt.type_annotation.value());
                    if (!st.empty()) {
                        emit_alloc_size_issue(cspan, val, st);
                        if (!var_stmt.name.empty()) {
                            alloc_bindings_[var_stmt.name].reported = true;
                        }
                    }
                }
            }
        }
        walk_alloc_expr(*var_stmt.init, phase);
    } else if (stmt.is<parser::LetElseStmt>()) {
        const auto& le = stmt.as<parser::LetElseStmt>();
        walk_alloc_expr(*le.init, phase);
        walk_alloc_expr(*le.else_block, phase);
    } else if (stmt.is<parser::ExprStmt>()) {
        walk_alloc_expr(*stmt.as<parser::ExprStmt>().expr, phase);
    }
}

void SemanticLinter::walk_alloc_expr(const parser::Expr& expr, AllocPhase phase) {
    if (phase == AllocPhase::FindCasts && expr.is<parser::CastExpr>()) {
        // Intermediate shape: `<alloc binding> as *NamedStruct`.
        const auto& cast = expr.as<parser::CastExpr>();
        if (cast.expr && cast.expr->is<parser::IdentExpr>() && cast.target) {
            const std::string& src = cast.expr->as<parser::IdentExpr>().name;
            auto it = alloc_bindings_.find(src);
            if (it != alloc_bindings_.end() && !it->second.reported) {
                std::string st = pointer_struct_target(*cast.target);
                if (!st.empty()) {
                    emit_alloc_size_issue(it->second.call_span, it->second.size, st);
                    it->second.reported = true;
                }
            }
        }
    }

    if (expr.is<parser::UnaryExpr>()) {
        walk_alloc_expr(*expr.as<parser::UnaryExpr>().operand, phase);
    } else if (expr.is<parser::BinaryExpr>()) {
        const auto& bin = expr.as<parser::BinaryExpr>();
        walk_alloc_expr(*bin.left, phase);
        walk_alloc_expr(*bin.right, phase);
    } else if (expr.is<parser::CallExpr>()) {
        const auto& call = expr.as<parser::CallExpr>();
        walk_alloc_expr(*call.callee, phase);
        for (const auto& arg : call.args) {
            walk_alloc_expr(*arg, phase);
        }
    } else if (expr.is<parser::MethodCallExpr>()) {
        const auto& method = expr.as<parser::MethodCallExpr>();
        walk_alloc_expr(*method.receiver, phase);
        for (const auto& arg : method.args) {
            walk_alloc_expr(*arg, phase);
        }
    } else if (expr.is<parser::FieldExpr>()) {
        walk_alloc_expr(*expr.as<parser::FieldExpr>().object, phase);
    } else if (expr.is<parser::IndexExpr>()) {
        const auto& idx = expr.as<parser::IndexExpr>();
        walk_alloc_expr(*idx.object, phase);
        walk_alloc_expr(*idx.index, phase);
    } else if (expr.is<parser::CastExpr>()) {
        walk_alloc_expr(*expr.as<parser::CastExpr>().expr, phase);
    } else if (expr.is<parser::IsExpr>()) {
        walk_alloc_expr(*expr.as<parser::IsExpr>().expr, phase);
    } else if (expr.is<parser::TryExpr>()) {
        walk_alloc_expr(*expr.as<parser::TryExpr>().expr, phase);
    } else if (expr.is<parser::AwaitExpr>()) {
        walk_alloc_expr(*expr.as<parser::AwaitExpr>().expr, phase);
    } else if (expr.is<parser::ThrowExpr>()) {
        walk_alloc_expr(*expr.as<parser::ThrowExpr>().expr, phase);
    } else if (expr.is<parser::IfExpr>()) {
        const auto& if_expr = expr.as<parser::IfExpr>();
        walk_alloc_expr(*if_expr.condition, phase);
        walk_alloc_expr(*if_expr.then_branch, phase);
        if (if_expr.else_branch) {
            walk_alloc_expr(*if_expr.else_branch.value(), phase);
        }
    } else if (expr.is<parser::TernaryExpr>()) {
        const auto& t = expr.as<parser::TernaryExpr>();
        walk_alloc_expr(*t.condition, phase);
        walk_alloc_expr(*t.true_value, phase);
        walk_alloc_expr(*t.false_value, phase);
    } else if (expr.is<parser::IfLetExpr>()) {
        const auto& il = expr.as<parser::IfLetExpr>();
        walk_alloc_expr(*il.scrutinee, phase);
        walk_alloc_expr(*il.then_branch, phase);
        if (il.else_branch) {
            walk_alloc_expr(*il.else_branch.value(), phase);
        }
    } else if (expr.is<parser::WhenExpr>()) {
        const auto& when = expr.as<parser::WhenExpr>();
        walk_alloc_expr(*when.scrutinee, phase);
        for (const auto& arm : when.arms) {
            if (arm.guard) {
                walk_alloc_expr(*arm.guard.value(), phase);
            }
            walk_alloc_expr(*arm.body, phase);
        }
    } else if (expr.is<parser::LoopExpr>()) {
        const auto& loop = expr.as<parser::LoopExpr>();
        walk_alloc_expr(*loop.condition, phase);
        walk_alloc_expr(*loop.body, phase);
    } else if (expr.is<parser::WhileExpr>()) {
        const auto& w = expr.as<parser::WhileExpr>();
        walk_alloc_expr(*w.condition, phase);
        walk_alloc_expr(*w.body, phase);
    } else if (expr.is<parser::ForExpr>()) {
        const auto& f = expr.as<parser::ForExpr>();
        walk_alloc_expr(*f.iter, phase);
        walk_alloc_expr(*f.body, phase);
    } else if (expr.is<parser::ReturnExpr>()) {
        const auto& ret = expr.as<parser::ReturnExpr>();
        if (ret.value) {
            walk_alloc_expr(*ret.value.value(), phase);
        }
    } else if (expr.is<parser::BreakExpr>()) {
        const auto& br = expr.as<parser::BreakExpr>();
        if (br.value) {
            walk_alloc_expr(*br.value.value(), phase);
        }
    } else if (expr.is<parser::ArrayExpr>()) {
        const auto& arr = expr.as<parser::ArrayExpr>();
        if (std::holds_alternative<std::vector<parser::ExprPtr>>(arr.kind)) {
            for (const auto& elem : std::get<std::vector<parser::ExprPtr>>(arr.kind)) {
                walk_alloc_expr(*elem, phase);
            }
        } else {
            const auto& rp = std::get<std::pair<parser::ExprPtr, parser::ExprPtr>>(arr.kind);
            walk_alloc_expr(*rp.first, phase);
            walk_alloc_expr(*rp.second, phase);
        }
    } else if (expr.is<parser::TupleExpr>()) {
        for (const auto& elem : expr.as<parser::TupleExpr>().elements) {
            walk_alloc_expr(*elem, phase);
        }
    } else if (expr.is<parser::StructExpr>()) {
        const auto& s = expr.as<parser::StructExpr>();
        for (const auto& field : s.fields) {
            walk_alloc_expr(*field.second, phase);
        }
        if (s.base) {
            walk_alloc_expr(*s.base.value(), phase);
        }
    } else if (expr.is<parser::ClosureExpr>()) {
        walk_alloc_expr(*expr.as<parser::ClosureExpr>().body, phase);
    } else if (expr.is<parser::NewExpr>()) {
        for (const auto& arg : expr.as<parser::NewExpr>().args) {
            walk_alloc_expr(*arg, phase);
        }
    } else if (expr.is<parser::BlockExpr>()) {
        walk_alloc_block(expr.as<parser::BlockExpr>(), phase);
    } else if (expr.is<parser::LowlevelExpr>()) {
        const auto& ll = expr.as<parser::LowlevelExpr>();
        for (const auto& stmt : ll.stmts) {
            walk_alloc_stmt(*stmt, phase);
        }
        if (ll.expr) {
            walk_alloc_expr(*ll.expr.value(), phase);
        }
    }
}

void SemanticLinter::add_issue(const SourceSpan& span, const char* code, const std::string& message,
                               Severity severity, const std::string& hint) {
    result_.issues.push_back({filepath_.string(), static_cast<int>(span.start.line),
                              static_cast<int>(span.start.column), code, message, severity, hint});

    switch (severity) {
    case Severity::Error:
        result_.errors++;
        break;
    case Severity::Warning:
        result_.warnings++;
        break;
    case Severity::Info:
        result_.infos++;
        break;
    }
}

} // namespace tml::cli::linter
