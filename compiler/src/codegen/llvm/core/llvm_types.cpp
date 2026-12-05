TML_MODULE("codegen_x86")

//! # LLVM IR Generator - Types
//!
//! This file implements type conversion and name mangling.
//!
//! ## Type Conversion
//!
//! | TML Type   | LLVM Type     |
//! |------------|---------------|
//! | I8, U8     | i8            |
//! | I16, U16   | i16           |
//! | I32, U32   | i32           |
//! | I64, U64   | i64           |
//! | I128, U128 | i128          |
//! | F32        | float         |
//! | F64        | double        |
//! | Bool       | i1            |
//! | Char       | i32           |
//! | Str        | ptr           |
//! | Unit       | void          |
//! | *T         | ptr           |
//! | ref T      | ptr           |
//! | Struct     | %struct.Name  |
//!
//! ## Name Mangling
//!
//! | Method              | Purpose                        |
//! |---------------------|--------------------------------|
//! | `mangle_type`       | Type name for generics         |
//! | `mangle_struct_name`| Generic struct instantiation   |
//! | `mangle_func_name`  | Generic function instantiation |
//!
//! Example: `List[I32]` becomes `List_I32`

#include "codegen/llvm/llvm_ir_gen.hpp"
#include "lexer/lexer.hpp"
#include "parser/parser.hpp"

#include <cctype>
#include <unordered_set>

namespace tml::codegen {

auto LLVMIRGen::llvm_type_name(const std::string& name) -> std::string {
    // Primitive types
    if (name == "I8")
        return "i8";
    if (name == "I16")
        return "i16";
    if (name == "I32")
        return "i32";
    if (name == "I64")
        return "i64";
    if (name == "I128")
        return "i128";
    if (name == "U8")
        return "i8";
    if (name == "U16")
        return "i16";
    if (name == "U32")
        return "i32";
    if (name == "U64")
        return "i64";
    if (name == "U128")
        return "i128";
    if (name == "F32")
        return "float";
    if (name == "F64")
        return "double";
    if (name == "Bool")
        return "i1";
    if (name == "Char")
        return "i32";
    if (name == "Str" || name == "String")
        return "ptr"; // String is a pointer to struct
    if (name == "Unit")
        return "{}"; // Unit as data type - empty struct (void only for function returns)
    if (name == "Never")
        return "{}"; // Never as data - empty struct (void only for return types)
    // Platform-sized types (64-bit on 64-bit platforms)
    if (name == "Usize")
        return "i64";
    if (name == "Isize")
        return "i64";

    // Tuple types: "(U8, U8, U8)" -> "{ i8, i8, i8 }"
    if (name.size() >= 2 && name.front() == '(' && name.back() == ')') {
        std::string inner = name.substr(1, name.size() - 2);
        if (inner.empty())
            return "{}";
        // Parse comma-separated type names
        std::string result = "{ ";
        size_t start = 0;
        bool first = true;
        while (start < inner.size()) {
            // Skip whitespace
            while (start < inner.size() && inner[start] == ' ')
                start++;
            // Find next comma or end
            size_t end = inner.find(',', start);
            if (end == std::string::npos)
                end = inner.size();
            // Extract and trim type name
            std::string elem = inner.substr(start, end - start);
            // Trim trailing whitespace
            while (!elem.empty() && elem.back() == ' ')
                elem.pop_back();
            if (!elem.empty()) {
                if (!first)
                    result += ", ";
                result += llvm_type_name(elem);
                first = false;
            }
            start = end + 1;
        }
        result += " }";
        return result;
    }

    // Function types: closures/function pointers are fat pointers { fn_ptr, env_ptr }
    if (name == "Fn")
        return "{ ptr, ptr }";

    // Ptr[T] syntax in TML uses NamedType "Ptr" - it should be a pointer type
    if (name == "Ptr")
        return "ptr";

    // Collection types - wrapper structs containing handles to runtime data
    // These are struct { ptr } where the ptr is the runtime handle
    if (name == "List" || name == "Vec" || name == "Array")
        return "%struct.List";
    if (name == "HashMap" || name == "Map" || name == "Dict")
        return "%struct.HashMap";
    // Note: Buffer is now pure TML — goes through normal struct instantiation
    if (name == "Text")
        return "%struct.Text";
    if (name == "Channel")
        return "%struct.Channel";
    if (name == "WaitGroup")
        return "%struct.WaitGroup";
    // Note: Mutex[T] is a generic struct now, not a runtime handle.
    // It will be handled via generic struct instantiation.

    // Check if this is a class type (via type environment or codegen registry)
    auto class_def = env_.lookup_class(name);
    if (class_def.has_value()) {
        // Value class candidates (sealed, no virtual methods) use struct type
        // for stack allocation and value semantics
        if (env_.is_value_class_candidate(name)) {
            return "%class." + name;
        }
        // Regular classes are reference types (heap allocated)
        return "ptr";
    }
    // Also check codegen's own class_types_ registry — classes from imported
    // modules that aren't directly imported by the user (e.g. exception subclasses
    // in the same module file) are registered here during Phase 1 of
    // emit_module_pure_tml_functions but aren't in env_.lookup_class().
    if (class_types_.find(name) != class_types_.end()) {
        if (value_classes_.find(name) != value_classes_.end()) {
            return "%class." + name;
        }
        return "ptr";
    }

    // Check if this is a union type
    if (union_types_.find(name) != union_types_.end()) {
        return "%union." + name;
    }

    // Resolve "This"/"Self" placeholder to the current impl type.
    if ((name == "This" || name == "Self") && !current_impl_type_.empty()) {
        return llvm_type_name(current_impl_type_);
    }

    // User-defined type — ensure struct type is defined before referencing it.
    // When a struct from module A references a struct from module B as a field,
    // module B's struct may not have been emitted yet. Look it up in the module
    // registry and emit it now if needed.
    // Guard against re-entrancy: if we're already resolving this type, skip.
    static thread_local std::unordered_set<std::string> resolving_types;
    if (struct_types_.find(name) == struct_types_.end() && env_.module_registry() &&
        resolving_types.find(name) == resolving_types.end()) {
        resolving_types.insert(name);
        const auto& all_modules = env_.module_registry()->get_all_modules();
        for (const auto& [mod_name, mod] : all_modules) {
            const types::StructDef* sdef_ptr = nullptr;
            auto pub_it = mod.structs.find(name);
            if (pub_it != mod.structs.end()) {
                sdef_ptr = &pub_it->second;
            } else {
                auto priv_it = mod.internal_structs.find(name);
                if (priv_it != mod.internal_structs.end()) {
                    sdef_ptr = &priv_it->second;
                }
            }
            if (sdef_ptr) {
                const auto& sdef = *sdef_ptr;
                if (sdef.type_params.empty()) {
                    // Non-generic: emit now. Register FIRST to prevent infinite
                    // recursion if fields reference each other (A→B→A).
                    std::string tn = "%struct." + name;
                    struct_types_[name] = tn;
                    std::string def = tn + (sdef.is_packed ? " = type <{ " : " = type { ");
                    bool first = true;
                    for (const auto& field : sdef.fields) {
                        if (!first)
                            def += ", ";
                        first = false;
                        std::string ft = llvm_type_from_semantic(field.type, true);
                        if (field.type && field.type->is<types::FuncType>())
                            ft = "{ ptr, ptr }";
                        def += ft;
                    }
                    def += sdef.is_packed ? " }>" : " }";
                    type_defs_buffer_ << def << "\n";
                    // Register fields
                    std::vector<FieldInfo> fields;
                    for (size_t i = 0; i < sdef.fields.size(); ++i) {
                        std::string ft = llvm_type_from_semantic(sdef.fields[i].type, true);
                        if (sdef.fields[i].type && sdef.fields[i].type->is<types::FuncType>())
                            ft = "{ ptr, ptr }";
                        fields.push_back(
                            {sdef.fields[i].name, static_cast<int>(i), ft, sdef.fields[i].type});
                    }
                    struct_fields_[name] = fields;
                }
                break;
            }
        }
        resolving_types.erase(name);
    }
    return "%struct." + name;
}

auto LLVMIRGen::llvm_type(const parser::Type& type) -> std::string {
    if (type.is<parser::NamedType>()) {
        const auto& named = type.as<parser::NamedType>();
        if (!named.path.segments.empty()) {
            std::string base_name = named.path.segments.back();
            // Handle associated types like This::Item or Self::Item
            if (named.path.segments.size() == 2) {
                const std::string& first = named.path.segments[0];
                const std::string& second = named.path.segments[1];
                if (first == "This" || first == "Self") {
                    auto assoc_it = current_associated_types_.find(second);
                    if (assoc_it != current_associated_types_.end()) {
                        return llvm_type_from_semantic(assoc_it->second);
                    }
                }
            }

            // Check if this is a generic type with type arguments
            if (named.generics.has_value() && !named.generics->args.empty()) {
                // Convert parser type args to semantic types first
                std::vector<types::TypePtr> type_args;
                for (const auto& arg : named.generics->args) {
                    if (arg.is_type()) {
                        types::TypePtr semantic_type =
                            resolve_parser_type_with_subs(*arg.as_type(), current_type_subs_);
                        type_args.push_back(semantic_type);
                    } else if (arg.is_const && arg.is_expr()) {
                        // Const generic argument (e.g., 3 in MyStruct[I32, 3])
                        // Extract the integer value and encode as ConstGenericType
                        int64_t const_val = 0;
                        const auto& expr = arg.as_expr();
                        if (expr && expr->is<parser::LiteralExpr>()) {
                            const auto& lit = expr->as<parser::LiteralExpr>();
                            if (lit.token.kind == lexer::TokenKind::IntLiteral) {
                                const_val = lit.token.int_value().value;
                            }
                        }
                        auto const_type = std::make_shared<types::Type>();
                        const_type->kind = types::ConstGenericType{std::to_string(const_val),
                                                                   types::make_i64(), const_val};
                        type_args.push_back(const_type);
                    }
                }

                // Check if this is a known generic struct/enum - locally defined
                auto it = pending_generic_structs_.find(base_name);
                if (it != pending_generic_structs_.end()) {
                    // Get mangled name and ensure instantiation
                    std::string mangled = require_struct_instantiation(base_name, type_args);
                    return "%struct." + mangled;
                }

                // Check enum locally defined
                auto enum_it = pending_generic_enums_.find(base_name);
                if (enum_it != pending_generic_enums_.end()) {
                    std::string mangled = require_enum_instantiation(base_name, type_args);
                    if (nullable_maybe_types_.count(mangled))
                        return "ptr";
                    return "%struct." + mangled;
                }

                // Check imported generic structs from module registry
                if (env_.module_registry()) {
                    const auto& all_modules = env_.module_registry()->get_all_modules();
                    for (const auto& [mod_name, mod] : all_modules) {
                        auto struct_it = mod.structs.find(base_name);
                        if (struct_it != mod.structs.end() &&
                            !struct_it->second.type_params.empty()) {
                            // Found imported generic struct
                            std::string mangled =
                                require_struct_instantiation(base_name, type_args);
                            return "%struct." + mangled;
                        }
                        // Also check enums
                        auto import_enum_it = mod.enums.find(base_name);
                        if (import_enum_it != mod.enums.end() &&
                            !import_enum_it->second.type_params.empty()) {
                            std::string mangled = require_enum_instantiation(base_name, type_args);
                            if (nullable_maybe_types_.count(mangled))
                                return "ptr";
                            return "%struct." + mangled;
                        }
                    }
                }

                // Check if this is a generic type alias (e.g., CryptoResult[X509Certificate])
                // Delegate to llvm_type_from_semantic which has full alias resolution
                auto sem_type =
                    std::make_shared<types::Type>(types::NamedType{base_name, "", type_args});
                return llvm_type_from_semantic(sem_type, true);
            }

            // For non-generic named types, ensure the type is defined
            // This handles structs imported from other modules
            auto sem_type = std::make_shared<types::Type>(types::NamedType{base_name, "", {}});
            return llvm_type_from_semantic(sem_type, true);
        }
    } else if (type.is<parser::RefType>()) {
        // Check if inner type is dyn Behavior (fat pointer, not simple ptr)
        const auto& ref_inner = type.as<parser::RefType>().inner;
        if (ref_inner && ref_inner->is<parser::DynType>()) {
            return llvm_type(*ref_inner);
        }
        return "ptr";
    } else if (type.is<parser::PtrType>()) {
        return "ptr";
    } else if (type.is<parser::ArrayType>()) {
        // Fixed-size array: [T; N] -> [N x llvm_type(T)]
        const auto& arr = type.as<parser::ArrayType>();
        std::string elem_type = llvm_type_ptr(arr.element);

        // Get the size from the expression
        size_t arr_size = 0;
        if (arr.size && arr.size->is<parser::LiteralExpr>()) {
            const auto& lit = arr.size->as<parser::LiteralExpr>();
            if (lit.token.kind == lexer::TokenKind::IntLiteral) {
                const auto& val = lit.token.int_value();
                arr_size = static_cast<size_t>(val.value);
            }
        } else if (arr.size && arr.size->is<parser::IdentExpr>()) {
            // Const generic parameter reference (e.g., N in [T; N])
            const auto& ident = arr.size->as<parser::IdentExpr>();
            auto it = current_const_generic_values_.find(ident.name);
            if (it != current_const_generic_values_.end()) {
                arr_size = static_cast<size_t>(it->second);
            }
        }

        return "[" + std::to_string(arr_size) + " x " + elem_type + "]";
    } else if (type.is<parser::FuncType>()) {
        // Function types are fat pointers in LLVM: { func_ptr, env_ptr }
        // to support both plain function pointers and capturing closures
        return "{ ptr, ptr }";
    } else if (type.is<parser::DynType>()) {
        // Dyn types are fat pointers: { data_ptr, vtable_ptr }
        const auto& dyn = type.as<parser::DynType>();
        std::string behavior_name;
        if (!dyn.behavior.segments.empty()) {
            behavior_name = dyn.behavior.segments.back();
        }
        // Ensure the dyn type is defined before use
        emit_dyn_type(behavior_name);
        return "%dyn." + behavior_name;
    } else if (type.is<parser::TupleType>()) {
        // Tuple types are anonymous structs: { type1, type2, ... }
        const auto& tuple = type.as<parser::TupleType>();
        if (tuple.elements.empty()) {
            return "{}";
        }
        std::string result = "{ ";
        for (size_t i = 0; i < tuple.elements.size(); ++i) {
            if (i > 0)
                result += ", ";
            result += llvm_type_ptr(tuple.elements[i]);
        }
        result += " }";
        return result;
    } else if (type.is<parser::SliceType>()) {
        // Slice types are fat pointers: { ptr, i64 } (data pointer + length)
        return "{ ptr, i64 }";
    } else if (type.is<parser::ImplBehaviorType>()) {
        // impl Behavior return types - look up the concrete type from function analysis
        if (!current_func_.empty()) {
            auto it = impl_behavior_concrete_types_.find(current_func_);
            if (it != impl_behavior_concrete_types_.end()) {
                return it->second;
            }
        }
        // Fallback to pointer type
        return "ptr";
    }
    return "i32"; // Default
}

auto LLVMIRGen::llvm_type_ptr(const parser::TypePtr& type) -> std::string {
    if (!type)
        return "void";
    return llvm_type(*type);
}

auto LLVMIRGen::llvm_type_from_semantic(const types::TypePtr& type, bool for_data) -> std::string {
    if (!type)
        return for_data ? "{}" : "void";

    if (type->is<types::PrimitiveType>()) {
        const auto& prim = type->as<types::PrimitiveType>();
        switch (prim.kind) {
        case types::PrimitiveKind::I8:
            return "i8";
        case types::PrimitiveKind::I16:
            return "i16";
        case types::PrimitiveKind::I32:
            return "i32";
        case types::PrimitiveKind::I64:
            return "i64";
        case types::PrimitiveKind::I128:
            return "i128";
        case types::PrimitiveKind::U8:
            return "i8";
        case types::PrimitiveKind::U16:
            return "i16";
        case types::PrimitiveKind::U32:
            return "i32";
        case types::PrimitiveKind::U64:
            return "i64";
        case types::PrimitiveKind::U128:
            return "i128";
        case types::PrimitiveKind::F32:
            return "float";
        case types::PrimitiveKind::F64:
            return "double";
        case types::PrimitiveKind::Bool:
            return "i1";
        case types::PrimitiveKind::Char:
            return "i32";
        case types::PrimitiveKind::Str:
            return "ptr";
        // Unit: use "{}" (empty struct) when used as data, "void" for return types
        case types::PrimitiveKind::Unit:
            return for_data ? "{}" : "void";
        // Never type (bottom type) - {} as data (struct field), void for return types
        case types::PrimitiveKind::Never:
            return for_data ? "{}" : "void";
        }
    } else if (type->is<types::NamedType>()) {
        const auto& named = type->as<types::NamedType>();

        // Handle primitive type names that may appear as NamedType after generic substitution
        if (named.name == "I8")
            return "i8";
        if (named.name == "I16")
            return "i16";
        if (named.name == "I32")
            return "i32";
        if (named.name == "I64")
            return "i64";
        if (named.name == "I128")
            return "i128";
        if (named.name == "U8")
            return "i8";
        if (named.name == "U16")
            return "i16";
        if (named.name == "U32")
            return "i32";
        if (named.name == "U64")
            return "i64";
        if (named.name == "U128")
            return "i128";
        if (named.name == "F32")
            return "float";
        if (named.name == "F64")
            return "double";
        if (named.name == "Bool")
            return "i1";
        if (named.name == "Char")
            return "i32";
        if (named.name == "Str")
            return "ptr";
        if (named.name == "Unit")
            return for_data ? "{}" : "void";
        // Platform-sized types (64-bit on 64-bit platforms)
        if (named.name == "Usize")
            return "i64";
        if (named.name == "Isize")
            return "i64";

        // Never type (bottom type) - use {} as data (struct field), void for return types
        // LLVM disallows void in struct fields; {} (empty struct) is the correct representation
        if (named.name == "Never") {
            return for_data ? "{}" : "void";
        }

        // Handle unresolved associated types like "T::Owned" that were deferred from type checking
        // These need to be resolved using current type substitutions
        auto colon_pos = named.name.find("::");
        if (colon_pos != std::string::npos && !current_type_subs_.empty()) {
            std::string first_part = named.name.substr(0, colon_pos);
            std::string second_part = named.name.substr(colon_pos + 2);

            // Try to resolve the first part (e.g., "T" -> I32)
            auto it = current_type_subs_.find(first_part);
            if (it != current_type_subs_.end() && it->second) {
                const auto& concrete_type = it->second;
                // For primitives with "Owned" associated type, return the primitive LLVM type
                if (second_part == "Owned" && concrete_type->is<types::PrimitiveType>()) {
                    return llvm_type_from_semantic(concrete_type, for_data);
                }
                // For named types, look up the associated type
                if (concrete_type->is<types::NamedType>()) {
                    const auto& concrete_named = concrete_type->as<types::NamedType>();
                    auto assoc_type = lookup_associated_type(concrete_named.name, second_part);
                    if (assoc_type) {
                        return llvm_type_from_semantic(assoc_type, for_data);
                    }
                }
            }
        }

        // Ptr[T] in TML syntax is represented as NamedType with name "Ptr"
        // It should be lowered to "ptr" in LLVM IR
        if (named.name == "Ptr") {
            return "ptr";
        }

        // Check if this NamedType is actually a class type (can happen when
        // method return types are resolved before the class is fully registered)
        auto class_def = env_.lookup_class(named.name);
        if (class_def.has_value()) {
            // Value class candidates (sealed, no virtual methods) use struct type
            // for stack allocation and value semantics
            if (env_.is_value_class_candidate(named.name)) {
                return "%class." + named.name;
            }
            // Regular classes are reference types - variables store pointers
            return "ptr";
        }
        // Also check codegen's class_types_ registry for non-imported classes
        if (class_types_.find(named.name) != class_types_.end()) {
            if (value_classes_.find(named.name) != value_classes_.end()) {
                return "%class." + named.name;
            }
            return "ptr";
        }

        // Runtime-managed wrapper types - these are small structs containing handles
        // to runtime-allocated data. Return their struct type to match function definitions.
        // This ensures consistency between function definitions (using llvm_type) and
        // call instructions (using llvm_type_from_semantic).
        if (named.name == "Text") {
            return "%struct.Text";
        }
        // Note: Buffer is now pure TML — goes through normal struct instantiation
        // List/HashMap are generic types that get instantiated - skip here
        // Channel/WaitGroup are runtime handle wrappers (struct { ptr })
        // Note: Mutex[T] is now a generic struct, handled via require_struct_instantiation
        if (named.name == "Channel") {
            return "%struct.Channel";
        }
        if (named.name == "WaitGroup") {
            return "%struct.WaitGroup";
        }

        // If it has type arguments, need to use mangled name and ensure instantiation
        if (!named.type_args.empty()) {
            // Check if any type argument contains unresolved generic parameters
            // If so, try to apply current type substitutions first
            std::vector<types::TypePtr> resolved_type_args = named.type_args;
            bool has_unresolved = false;
            for (const auto& arg : named.type_args) {
                if (contains_unresolved_generic(arg)) {
                    has_unresolved = true;
                    break;
                }
            }

            // If there are unresolved generics, try to apply current_type_subs_
            if (has_unresolved && !current_type_subs_.empty()) {
                resolved_type_args.clear();
                for (const auto& arg : named.type_args) {
                    resolved_type_args.push_back(apply_type_substitutions(arg, current_type_subs_));
                }
                // Re-check if still has unresolved generics
                has_unresolved = false;
                for (const auto& arg : resolved_type_args) {
                    if (contains_unresolved_generic(arg)) {
                        has_unresolved = true;
                        break;
                    }
                }
            }

            // If still has unresolved generics after substitution, skip instantiation
            // This prevents creating invalid struct types with incomplete type arguments
            if (has_unresolved) {
                // Return opaque pointer type - the struct will be instantiated later
                // when called with concrete types
                return "ptr";
            }

            // Check if this is a generic type alias (e.g., CryptoResult[SecretKey])
            // If so, resolve the alias body with substituted type args
            auto alias_type = env_.lookup_type_alias(named.name);
            auto alias_generics = env_.lookup_type_alias_generics(named.name);
            // If not found in local env, search all modules in registry
            if ((!alias_type || !alias_generics) && env_.module_registry()) {
                const auto& all_mods = env_.module_registry()->get_all_modules();
                for (const auto& [mod_name, mod] : all_mods) {
                    auto ta_it = mod.type_aliases.find(named.name);
                    auto tg_it = mod.type_alias_generics.find(named.name);
                    if (ta_it != mod.type_aliases.end() && tg_it != mod.type_alias_generics.end()) {
                        alias_type = ta_it->second;
                        alias_generics = tg_it->second;
                        break;
                    }
                }
            }
            if (alias_type && alias_generics && !alias_generics->empty()) {
                // Build substitution map
                std::unordered_map<std::string, types::TypePtr> subs;
                for (size_t i = 0; i < alias_generics->size() && i < resolved_type_args.size();
                     ++i) {
                    subs[(*alias_generics)[i]] = resolved_type_args[i];
                }
                auto resolved = types::substitute_type(*alias_type, subs);
                return llvm_type_from_semantic(resolved, for_data);
            }

            // Check if it's a generic enum (like Maybe, Outcome)
            auto enum_it = pending_generic_enums_.find(named.name);
            if (enum_it != pending_generic_enums_.end()) {
                std::string mangled = require_enum_instantiation(named.name, resolved_type_args);
                if (nullable_maybe_types_.count(mangled))
                    return "ptr";
                return "%struct." + mangled;
            }
            // Otherwise try as struct
            std::string mangled = require_struct_instantiation(named.name, resolved_type_args);
            return "%struct." + mangled;
        }

        // Resolve non-generic type aliases (e.g., `pub type ValueId = I64`).
        // The generic alias path above (line 576) only fires when alias_generics
        // is non-empty. Simple aliases have empty generics and fall through here.
        // Without this, `ValueId` would be emitted as `%struct.ValueId` (undefined).
        {
            auto alias_type = env_.lookup_type_alias(named.name);
            if (alias_type) {
                return llvm_type_from_semantic(*alias_type, for_data);
            }
            // Also search module registry for aliases from imported modules
            if (!alias_type && env_.module_registry()) {
                for (const auto& [mod_name, mod] : env_.module_registry()->get_all_modules()) {
                    auto ta_it = mod.type_aliases.find(named.name);
                    if (ta_it != mod.type_aliases.end()) {
                        return llvm_type_from_semantic(ta_it->second, for_data);
                    }
                }
            }
        }

        // For non-generic structs, ensure the type is defined before use
        // This handles structs from imported modules
        if (struct_types_.find(named.name) == struct_types_.end()) {
            bool found = false;
            // Try to find struct definition from module registry
            if (env_.module_registry()) {
                const auto& all_modules = env_.module_registry()->get_all_modules();
                for (const auto& [mod_name, mod] : all_modules) {
                    auto struct_it = mod.structs.find(named.name);
                    if (struct_it != mod.structs.end()) {
                        const auto& struct_def = struct_it->second;
                        // Recursively ensure field types are defined first
                        // (prevents forward-reference like ReadableStream → EventEmitter)
                        for (const auto& field : struct_def.fields) {
                            if (field.type && field.type->is<types::NamedType>()) {
                                const auto& fld_named = field.type->as<types::NamedType>();
                                if (struct_types_.find(fld_named.name) == struct_types_.end()) {
                                    // Recurse: llvm_type_from_semantic will trigger this same
                                    // block for the field type, defining it before we use it.
                                    llvm_type_from_semantic(field.type, true);
                                }
                            }
                        }
                        // Now emit the struct type definition
                        std::string type_name = "%struct." + named.name;
                        std::string def =
                            type_name + (struct_def.is_packed ? " = type <{ " : " = type { ");
                        bool first = true;
                        for (const auto& field : struct_def.fields) {
                            if (!first)
                                def += ", ";
                            first = false;
                            std::string ft = llvm_type_from_semantic(field.type, true);
                            // Function pointer fields use fat pointer to support closures
                            if (field.type && field.type->is<types::FuncType>()) {
                                ft = "{ ptr, ptr }";
                            }
                            def += ft;
                        }
                        def += struct_def.is_packed ? " }>" : " }";
                        type_defs_buffer_ << def << "\n";
                        struct_types_[named.name] = type_name;

                        // Also register fields
                        std::vector<FieldInfo> fields;
                        for (size_t i = 0; i < struct_def.fields.size(); ++i) {
                            std::string ft =
                                llvm_type_from_semantic(struct_def.fields[i].type, true);
                            // DEBUG: detect fallback to i32 for struct fields
                            if (ft == "i32" && struct_def.fields[i].type) {
                                std::string sem = types::type_to_string(struct_def.fields[i].type);
                                type_defs_buffer_ << "; WARN: field " << struct_def.fields[i].name
                                                  << " of " << named.name
                                                  << " resolved to i32 (semantic: " << sem << ")\n";
                            }
                            // Function pointer fields use fat pointer to support closures
                            if (struct_def.fields[i].type &&
                                struct_def.fields[i].type->is<types::FuncType>()) {
                                ft = "{ ptr, ptr }";
                            }
                            fields.push_back({struct_def.fields[i].name, static_cast<int>(i), ft,
                                              struct_def.fields[i].type});
                        }
                        struct_fields_[named.name] = fields;
                        found = true;
                        break;
                    }
                }

                // If not found in public structs, try internal_structs
                if (!found) {
                    for (const auto& [mod_name, mod] : all_modules) {
                        auto internal_it = mod.internal_structs.find(named.name);
                        if (internal_it != mod.internal_structs.end()) {
                            const auto& struct_def = internal_it->second;
                            // Emit the struct type definition
                            std::string type_name = "%struct." + named.name;
                            std::string def =
                                type_name + (struct_def.is_packed ? " = type <{ " : " = type { ");
                            bool first = true;
                            for (const auto& field : struct_def.fields) {
                                if (!first)
                                    def += ", ";
                                first = false;
                                std::string ft = llvm_type_from_semantic(field.type, true);
                                // Function pointer fields use fat pointer to support closures
                                if (field.type && field.type->is<types::FuncType>()) {
                                    ft = "{ ptr, ptr }";
                                }
                                def += ft;
                            }
                            def += struct_def.is_packed ? " }>" : " }";
                            type_defs_buffer_ << def << "\n";
                            struct_types_[named.name] = type_name;

                            // Also register fields
                            std::vector<FieldInfo> fields;
                            for (size_t i = 0; i < struct_def.fields.size(); ++i) {
                                std::string ft =
                                    llvm_type_from_semantic(struct_def.fields[i].type, true);
                                // Function pointer fields use fat pointer to support closures
                                if (struct_def.fields[i].type &&
                                    struct_def.fields[i].type->is<types::FuncType>()) {
                                    ft = "{ ptr, ptr }";
                                }
                                fields.push_back({struct_def.fields[i].name, static_cast<int>(i),
                                                  ft, struct_def.fields[i].type});
                            }
                            struct_fields_[named.name] = fields;
                            found = true;
                            break;
                        }
                    }
                }

                // If still not found, try re-parsing module source to find
                // private structs (needed for types like RawRwLock used as field types)
                // Skip if we already know this type can't be found (negative cache)
                if (!found && not_found_struct_types_.count(named.name) == 0) {
                    for (const auto& [mod_name, mod] : all_modules) {
                        if (mod.source_code.empty())
                            continue;

                        // Re-parse the module to find the struct
                        auto source = lexer::Source::from_string(mod.source_code, mod.file_path);
                        lexer::Lexer lex(source);
                        auto tokens = lex.tokenize();
                        if (lex.has_errors())
                            continue;

                        parser::Parser mod_parser(std::move(tokens));
                        std::string module_name_stem = mod.name;
                        if (auto pos = module_name_stem.rfind("::"); pos != std::string::npos) {
                            module_name_stem = module_name_stem.substr(pos + 2);
                        }
                        auto parse_result = mod_parser.parse_module(module_name_stem);
                        if (!std::holds_alternative<parser::Module>(parse_result))
                            continue;

                        const auto& parsed_mod = std::get<parser::Module>(parse_result);

                        // Find the struct (including private ones)
                        for (const auto& decl : parsed_mod.decls) {
                            if (!decl->is<parser::StructDecl>())
                                continue;
                            const auto& struct_decl = decl->as<parser::StructDecl>();
                            if (struct_decl.name != named.name)
                                continue;

                            // Found the struct - emit its type definition
                            bool decl_packed = false;
                            for (const auto& deco : struct_decl.decorators) {
                                decl_packed = decl_packed || deco.name == "packed";
                            }
                            std::string type_name = "%struct." + named.name;
                            std::string def =
                                type_name + (decl_packed ? " = type <{ " : " = type { ");
                            bool first = true;
                            std::vector<FieldInfo> fields;
                            int field_idx = 0;
                            for (const auto& field : struct_decl.fields) {
                                if (!first)
                                    def += ", ";
                                first = false;
                                // Resolve field type
                                types::TypePtr field_type =
                                    resolve_parser_type_with_subs(*field.type, {});
                                std::string ft = llvm_type_from_semantic(field_type, true);
                                // Function pointer fields use fat pointer to support closures
                                if (field_type && field_type->is<types::FuncType>()) {
                                    ft = "{ ptr, ptr }";
                                }
                                def += ft;
                                fields.push_back({field.name, field_idx++, ft, field_type});
                            }
                            def += decl_packed ? " }>" : " }";
                            type_defs_buffer_ << def << "\n";
                            struct_types_[named.name] = type_name;
                            struct_fields_[named.name] = fields;
                            found = true;
                            break;
                        }
                        if (found)
                            break;
                    }
                    // If not found as a struct, check if it's an enum (e.g., BorrowState)
                    // Module-internal enums referenced as struct fields need type definitions.
                    if (!found && env_.module_registry()) {
                        for (const auto& [mn, m] : env_.module_registry()->get_all_modules()) {
                            auto try_emit_enum =
                                [&](const std::unordered_map<std::string, types::EnumDef>& emap)
                                -> bool {
                                auto eit = emap.find(named.name);
                                if (eit == emap.end())
                                    return false;
                                const auto& edef = eit->second;
                                if (!edef.type_params.empty())
                                    return false; // Generic enum — handled elsewhere
                                size_t max_payload = 0;
                                for (const auto& [vn, vts] : edef.variants) {
                                    size_t vsz = 0;
                                    for (const auto& vt : vts) {
                                        std::string lft = llvm_type_from_semantic(vt);
                                        // Alignment-aware: align each field to 8 for pointer types
                                        size_t fa = (lft == "i32" || lft == "float") ? 4
                                                    : (lft == "i1")                  ? 1
                                                                                     : 8;
                                        vsz = (vsz + fa - 1) & ~(fa - 1);
                                        vsz += compute_llvm_type_byte_size(lft, named.name);
                                    }
                                    if (vsz > max_payload) {
                                        max_payload = vsz;
                                    }
                                }
                                std::string tn = "%struct." + named.name;
                                // Tag width follows @repr (default i32), as in gen_enum_decl.
                                std::string tag_ty =
                                    edef.is_flags ? std::string("i32")
                                                  : register_enum_repr(named.name, edef.repr_type);
                                std::string ed;
                                if (max_payload == 0) {
                                    ed = tn + " = type { " + tag_ty + " }";
                                } else if (max_payload <= 4) {
                                    ed = tn + " = type { " + tag_ty + ", i32 }";
                                } else if (max_payload <= 8) {
                                    ed = tn + " = type { " + tag_ty + ", i64 }";
                                } else {
                                    size_t num_i64 = (max_payload + 7) / 8;
                                    ed = tn + " = type { " + tag_ty + ", [" +
                                         std::to_string(num_i64) + " x i64] }";
                                }
                                type_defs_buffer_ << ed << "\n";
                                struct_types_[named.name] = tn;
                                // Register the full enum layout in struct_fields_ so that
                                // calc_type_size (in gen_enum_instantiation) can compute the
                                // correct byte size when this enum appears as a payload in
                                // another generic enum (e.g., Maybe[Type]).
                                // The layout mirrors the emitted LLVM type above:
                                //   max_payload==0  → { tag }                  (tag only)
                                //   max_payload<=4  → { tag, i32 }
                                //   max_payload<=8  → { tag, i64 }
                                //   max_payload>8   → { tag, [N x i64] }
                                if (struct_fields_.find(named.name) == struct_fields_.end()) {
                                    std::vector<FieldInfo> layout;
                                    layout.push_back({"tag", 0, tag_ty, nullptr});
                                    if (max_payload > 8) {
                                        size_t num_i64 = (max_payload + 7) / 8;
                                        layout.push_back({"payload", 1,
                                                          "[" + std::to_string(num_i64) + " x i64]",
                                                          nullptr});
                                    } else if (max_payload > 4) {
                                        layout.push_back({"payload", 1, "i64", nullptr});
                                    } else if (max_payload > 0) {
                                        layout.push_back({"payload", 1, "i32", nullptr});
                                    }
                                    struct_fields_[named.name] = layout;
                                }
                                int tag = 0;
                                for (const auto& [vn, vts] : edef.variants)
                                    enum_variants_[named.name + "::" + vn] = tag++;
                                found = true;
                                return true;
                            };
                            if (try_emit_enum(m.enums) || try_emit_enum(m.internal_enums))
                                break;
                        }
                    }
                    // Cache negative result to avoid re-parsing for this type again
                    if (!found) {
                        not_found_struct_types_.insert(named.name);
                    }
                }
            }
        }

        // Check if this is a union type
        if (union_types_.find(named.name) != union_types_.end()) {
            return "%union." + named.name;
        }

        // Check if this NamedType is actually a generic type parameter that should be
        // substituted. TypeEnv sometimes stores generic params as NamedType("T") instead
        // of GenericType("T"). Without this check, unsubstituted params produce
        // "%struct.T" which is invalid in monomorphized code.
        if (!current_type_subs_.empty()) {
            auto sub_it = current_type_subs_.find(named.name);
            if (sub_it != current_type_subs_.end() && sub_it->second) {
                return llvm_type_from_semantic(sub_it->second, for_data);
            }
        }

        // Resolve "This"/"Self" placeholder to the current impl type.
        // The type environment stores method parameters as NamedType("This") which
        // must be resolved to the concrete implementing type during codegen.
        // current_impl_type_ is set by gen_impl_method() and generate_default_method().
        if ((named.name == "This" || named.name == "Self") && !current_impl_type_.empty()) {
            return llvm_type_name(current_impl_type_);
        }

        // Function types mangled as "Fn" end up as NamedType("Fn") after type
        // substitution in generic instantiation. Map back to fat pointer.
        if (named.name == "Fn") {
            return "{ ptr, ptr }";
        }

        // Ensure the struct type is defined before referencing it.
        // This is the central fix for K001 forward-reference bugs where struct A
        // (e.g. ReadableStream) references struct B (e.g. EventEmitter) as a field,
        // but B hasn't been emitted to the IR yet.
        return llvm_type_name(named.name);
    } else if (type->is<types::GenericType>()) {
        // Check if there's a substitution available for this generic type parameter
        const auto& generic = type->as<types::GenericType>();
        auto it = current_type_subs_.find(generic.name);
        if (it != current_type_subs_.end() && it->second) {
            // Substitute the generic with its concrete type
            return llvm_type_from_semantic(it->second, for_data);
        }
        // Fallback: uninstantiated generic type - shouldn't happen in codegen normally
        // Return a placeholder (will cause error if actually used)
        return "i32";
    } else if (type->is<types::RefType>() || type->is<types::PtrType>()) {
        // Check if the inner type is a dyn behavior type (fat pointer)
        // ref dyn Behavior = { data_ptr, vtable_ptr } — NOT a simple ptr
        if (type->is<types::RefType>()) {
            auto inner = type->as<types::RefType>().inner;
            if (inner && inner->is<types::DynBehaviorType>()) {
                const auto& dyn = inner->as<types::DynBehaviorType>();
                emit_dyn_type(dyn.behavior_name);
                return "%dyn." + dyn.behavior_name;
            }
        }
        return "ptr";
    } else if (type->is<types::TupleType>()) {
        // Tuple types are anonymous structs in LLVM: { element1, element2, ... }
        const auto& tuple = type->as<types::TupleType>();
        if (tuple.elements.empty()) {
            return "{}";
        }
        std::string result = "{ ";
        for (size_t i = 0; i < tuple.elements.size(); ++i) {
            if (i > 0)
                result += ", ";
            result += llvm_type_from_semantic(tuple.elements[i], true);
        }
        result += " }";
        return result;
    } else if (type->is<types::FuncType>()) {
        // Function types are fat pointers in LLVM: { func_ptr, env_ptr }
        // to support both plain function pointers and capturing closures
        return "{ ptr, ptr }";
    } else if (type->is<types::DynBehaviorType>()) {
        // Trait objects are fat pointers: { data_ptr, vtable_ptr }
        // We use a struct type: %dyn.BehaviorName
        const auto& dyn = type->as<types::DynBehaviorType>();
        // Ensure the dyn type is defined before use
        emit_dyn_type(dyn.behavior_name);
        return "%dyn." + dyn.behavior_name;
    } else if (type->is<types::ImplBehaviorType>()) {
        // impl Behavior return types - the concrete type should be determined from
        // analyzing the function body. Check if we have a stored concrete type.
        // For now, if we're in a function context, check impl_behavior_concrete_types_.
        if (!current_func_.empty()) {
            auto it = impl_behavior_concrete_types_.find(current_func_);
            if (it != impl_behavior_concrete_types_.end()) {
                return it->second;
            }
        }
        // Fallback: use pointer type (caller should handle casting)
        // This is a placeholder - proper impl Behavior handling requires analyzing
        // the function body to determine the concrete return type.
        return "ptr";
    } else if (type->is<types::ArrayType>()) {
        // Fixed-size arrays: [T; N] -> [N x llvm_type(T)]
        const auto& arr = type->as<types::ArrayType>();
        std::string elem_type = llvm_type_from_semantic(arr.element, true);
        return "[" + std::to_string(arr.size) + " x " + elem_type + "]";
    } else if (type->is<types::SliceType>()) {
        // Slices are fat pointers: { ptr, i64 } - data pointer and length
        return "{ ptr, i64 }";
    } else if (type->is<types::ClassType>()) {
        // Class types are reference types - variables store pointers to heap-allocated instances
        // The class struct is %class.ClassName, but variables are pointers (ptr)
        return "ptr";
    }

    return "i32"; // Default
}

// ============ LLVM Type Byte Size ============
// Computes the byte size of an LLVM type string using struct_fields_ for recursion.
// Used for correct enum payload sizing. Returns 8 for unknown types (conservative).

auto LLVMIRGen::compute_llvm_type_byte_size(const std::string& ty,
                                            const std::string& self_guard) const -> size_t {
    if (ty == "{}" || ty == "void")
        return 0;
    if (ty == "i8")
        return 1;
    if (ty == "i16")
        return 2;
    if (ty == "i1")
        return 1;
    if (ty == "i32" || ty == "float")
        return 4;
    if (ty == "i64" || ty == "double" || ty == "ptr")
        return 8;
    if (ty == "i128")
        return 16;
    // Array: [N x T]
    if (ty.size() > 2 && ty.front() == '[') {
        auto x_pos = ty.find(" x ");
        if (x_pos != std::string::npos) {
            size_t count = std::stoull(ty.substr(1, x_pos - 1));
            std::string elem = ty.substr(x_pos + 3, ty.size() - x_pos - 4);
            return count * compute_llvm_type_byte_size(elem, self_guard);
        }
    }
    // Anonymous struct/tuple: { T1, T2, ... }
    if (ty.size() > 4 && ty[0] == '{' && ty[1] == ' ' && ty.back() == '}') {
        std::string inner = ty.substr(2, ty.size() - 4); // strip "{ " and " }"
        size_t total = 0;
        size_t pos = 0;
        int depth = 0;
        size_t field_start = 0;
        while (pos <= inner.size()) {
            char c = pos < inner.size() ? inner[pos] : '\0';
            if (c == '{' || c == '<' || c == '[')
                ++depth;
            else if (c == '}' || c == '>' || c == ']')
                --depth;
            bool at_sep = (depth == 0) && (pos + 1 < inner.size()) && (inner[pos] == ',') &&
                          (inner[pos + 1] == ' ');
            bool at_end = (pos == inner.size());
            if (at_sep || at_end) {
                std::string elem = inner.substr(field_start, pos - field_start);
                total += compute_llvm_type_byte_size(elem, self_guard);
                field_start = pos + 2; // skip ", "
                pos += 2;
                continue;
            }
            ++pos;
        }
        return total > 0 ? total : 8;
    }
    // Named struct: %struct.Name
    if (ty.starts_with("%struct.")) {
        std::string sname = ty.substr(8);
        if (!self_guard.empty() && sname == self_guard)
            return 8;
        auto it = struct_fields_.find(sname);
        if (it != struct_fields_.end()) {
            size_t total = 0;
            size_t max_align = 1;
            for (const auto& f : it->second) {
                size_t fsz = compute_llvm_type_byte_size(f.llvm_type, self_guard);
                size_t fa = (f.llvm_type == "i1")                              ? 1
                            : (f.llvm_type == "i32" || f.llvm_type == "float") ? 4
                                                                               : 8;
                total = (total + fa - 1) & ~(fa - 1);
                total += fsz;
                max_align = std::max(max_align, fa);
            }
            total = (total + max_align - 1) & ~(max_align - 1);
            return total > 0 ? total : 8;
        }
        // Check enum payload type for enum instantiations not in struct_fields_
        auto ept = enum_payload_type_.find(ty);
        if (ept != enum_payload_type_.end()) {
            if (ept->second == "i32") {
                return 8; // { i32, i32 }
            }
            if (ept->second == "i64") {
                return 16; // { i32, pad, i64 }
            }
            if (ept->second.empty()) {
                // Tag-only: just { i32 } = 4 bytes
                return 4;
            }
        }
        // Check registered type definitions for [N x i64] pattern
        auto td = struct_types_.find(sname);
        if (td != struct_types_.end()) {
            // Parse the type def to extract size (e.g., "{ i32, [19 x i64] }")
            // For now, return the tag + data size from the type name
            // This handles the case where the enum type def is already emitted
        }
    }
    // Dyn fat pointer: { data_ptr, vtable_ptr }
    if (ty.starts_with("%dyn."))
        return 16;
    return 8; // Default: ptr-sized
}

// ============ Type Definition Ensuring ============
// Ensures that a type is defined in the LLVM IR output before it's used

void LLVMIRGen::ensure_type_defined(const parser::TypePtr& type) {
    if (!type)
        return;

    if (type->is<parser::NamedType>()) {
        const auto& named = type->as<parser::NamedType>();
        std::string base_name;
        if (!named.path.segments.empty()) {
            base_name = named.path.segments.back();
        } else {
            return;
        }

        // Skip primitive types
        if (base_name == "I8" || base_name == "I16" || base_name == "I32" || base_name == "I64" ||
            base_name == "I128" || base_name == "U8" || base_name == "U16" || base_name == "U32" ||
            base_name == "U64" || base_name == "U128" || base_name == "F32" || base_name == "F64" ||
            base_name == "Bool" || base_name == "Char" || base_name == "Str" ||
            base_name == "Unit" || base_name == "Never" || base_name == "Ptr" ||
            base_name == "Usize" || base_name == "Isize") {
            return;
        }

        // Skip if already defined
        if (struct_types_.find(base_name) != struct_types_.end()) {
            return;
        }

        // Try to find and emit the type from the module registry
        if (env_.module_registry()) {
            const auto& all_modules = env_.module_registry()->get_all_modules();
            for (const auto& [mod_name, mod] : all_modules) {
                // Check for struct
                auto struct_it = mod.structs.find(base_name);
                if (struct_it != mod.structs.end()) {
                    // For structs with type params (generic), skip - will be instantiated later
                    if (!struct_it->second.type_params.empty()) {
                        return;
                    }
                    // Recursively ensure all field types are defined BEFORE
                    // emitting this struct (prevents forward references like
                    // ReadableStream referencing undefined EventEmitter).
                    for (const auto& fld : struct_it->second.fields) {
                        if (fld.type && fld.type->is<types::NamedType>()) {
                            const auto& fld_named = fld.type->as<types::NamedType>();
                            if (struct_types_.find(fld_named.name) == struct_types_.end()) {
                                // Forward-declare to break cycles, then recurse
                                // (cycle: A has field B, B has field A — both use ptr)
                                // For non-cyclic cases, the recursive call emits the full def.
                                // We check again after because recursion may have defined it.
                                // Use a temporary parser NamedType to call ensure_type_defined
                                auto fld_parser_type = std::make_unique<parser::Type>(
                                    parser::NamedType{.path = {.segments = {fld_named.name}}});
                                ensure_type_defined(fld_parser_type);
                            }
                        }
                    }

                    // Emit non-generic struct type
                    bool struct_packed = struct_it->second.is_packed;
                    std::string type_name = "%struct." + base_name;
                    std::string def =
                        type_name + (struct_packed ? " = type <{ " : " = type { ");
                    bool first = true;
                    for (const auto& fld : struct_it->second.fields) {
                        if (!first)
                            def += ", ";
                        first = false;
                        std::string ft = llvm_type_from_semantic(fld.type, true);
                        // Function pointer fields use fat pointer to support closures
                        if (fld.type && fld.type->is<types::FuncType>()) {
                            ft = "{ ptr, ptr }";
                        }
                        def += ft;
                    }
                    def += struct_packed ? " }>" : " }";
                    type_defs_buffer_ << def << "\n";
                    struct_types_[base_name] = type_name;

                    // Register fields
                    std::vector<FieldInfo> fields;
                    for (size_t i = 0; i < struct_it->second.fields.size(); ++i) {
                        std::string ft =
                            llvm_type_from_semantic(struct_it->second.fields[i].type, true);
                        // Function pointer fields use fat pointer to support closures
                        if (struct_it->second.fields[i].type &&
                            struct_it->second.fields[i].type->is<types::FuncType>()) {
                            ft = "{ ptr, ptr }";
                        }
                        fields.push_back({struct_it->second.fields[i].name, static_cast<int>(i), ft,
                                          struct_it->second.fields[i].type});
                    }
                    struct_fields_[base_name] = fields;
                    return;
                }

                // Check for enum
                auto enum_it = mod.enums.find(base_name);
                if (enum_it != mod.enums.end()) {
                    // For enums with type params (generic), skip - will be instantiated later
                    if (!enum_it->second.type_params.empty()) {
                        return;
                    }
                    // Emit non-generic enum type (simple enum = struct { tag }); the tag
                    // width follows @repr (default i32), as in gen_enum_decl.
                    std::string type_name = "%struct." + base_name;
                    std::string tag_ty =
                        enum_it->second.is_flags
                            ? std::string("i32")
                            : register_enum_repr(base_name, enum_it->second.repr_type);
                    type_defs_buffer_ << type_name << " = type { " << tag_ty << " }\n";
                    struct_types_[base_name] = type_name;
                    // As in gen_enum_decl: a @repr enum registers its tag field so
                    // `enum as Int` / `Int as enum` use the declared width.
                    if (tag_ty != "i32" && struct_fields_.find(base_name) == struct_fields_.end()) {
                        struct_fields_[base_name] = {{"tag", 0, tag_ty, nullptr}};
                    }

                    // Register variant values
                    int tag = 0;
                    for (const auto& [variant_name, _payload] : enum_it->second.variants) {
                        std::string key = base_name + "::" + variant_name;
                        enum_variants_[key] = tag++;
                    }
                    return;
                }
            }
        }
    }
}

// ============ Generic Type Mangling ============
// Converts type to mangled string for LLVM IR names
// e.g., I32 -> "I32", List[I32] -> "List__I32", HashMap[Str, Bool] -> "HashMap__Str__Bool"

auto LLVMIRGen::mangle_type(const types::TypePtr& type) -> std::string {
    if (!type)
        return "void";

    if (type->is<types::PrimitiveType>()) {
        auto kind = type->as<types::PrimitiveType>().kind;
        // Special handling for Unit and Never - symbols invalid in LLVM identifiers
        if (kind == types::PrimitiveKind::Unit)
            return "Unit";
        if (kind == types::PrimitiveKind::Never)
            return "Never";
        return types::primitive_kind_to_string(kind);
    } else if (type->is<types::NamedType>()) {
        const auto& named = type->as<types::NamedType>();

        // Handle unresolved associated types like "T::Owned" that were deferred from type checking
        // These need to be resolved using current type substitutions
        auto colon_pos = named.name.find("::");
        if (colon_pos != std::string::npos && !current_type_subs_.empty()) {
            std::string first_part = named.name.substr(0, colon_pos);
            std::string second_part = named.name.substr(colon_pos + 2);

            // Try to resolve the first part (e.g., "T" -> I32)
            auto it = current_type_subs_.find(first_part);
            if (it != current_type_subs_.end() && it->second) {
                const auto& concrete_type = it->second;
                // For primitives with "Owned" associated type, return the primitive itself
                if (second_part == "Owned" && concrete_type->is<types::PrimitiveType>()) {
                    return mangle_type(concrete_type);
                }
                // For named types, look up the associated type
                if (concrete_type->is<types::NamedType>()) {
                    const auto& concrete_named = concrete_type->as<types::NamedType>();
                    auto assoc_type = lookup_associated_type(concrete_named.name, second_part);
                    if (assoc_type) {
                        return mangle_type(assoc_type);
                    }
                }
            }
        }

        // Handle Ptr[T] stored as NamedType - convert to ptr_ prefix for consistency
        // This ensures consistent mangling whether Ptr comes as NamedType or PtrType
        if (named.name == "Ptr" && !named.type_args.empty()) {
            return "ptr_" + mangle_type_args(named.type_args);
        }

        if (named.type_args.empty()) {
            return named.name;
        }
        // Mangle with type arguments: List[I32] -> List__I32
        return named.name + "__" + mangle_type_args(named.type_args);
    } else if (type->is<types::RefType>()) {
        const auto& ref = type->as<types::RefType>();
        return (ref.is_mut ? "mutref_" : "ref_") + mangle_type(ref.inner);
    } else if (type->is<types::PtrType>()) {
        const auto& ptr = type->as<types::PtrType>();
        return (ptr.is_mut ? "mutptr_" : "ptr_") + mangle_type(ptr.inner);
    } else if (type->is<types::DynBehaviorType>()) {
        const auto& dyn = type->as<types::DynBehaviorType>();
        if (dyn.type_args.empty()) {
            return "dyn_" + dyn.behavior_name;
        }
        return "dyn_" + dyn.behavior_name + "__" + mangle_type_args(dyn.type_args);
    } else if (type->is<types::ArrayType>()) {
        const auto& arr = type->as<types::ArrayType>();
        return "arr_" + mangle_type(arr.element) + "_" + std::to_string(arr.size);
    } else if (type->is<types::TupleType>()) {
        // Tuple type: (A, B, C) -> "tuple_A_B_C"
        const auto& tuple = type->as<types::TupleType>();
        if (tuple.elements.empty()) {
            return "Unit"; // () is semantically identical to Unit
        }
        std::string result = "tuple";
        for (const auto& elem : tuple.elements) {
            result += "_" + mangle_type(elem);
        }
        return result;
    } else if (type->is<types::GenericType>()) {
        // Check if there's a substitution available for this generic type parameter
        const auto& generic = type->as<types::GenericType>();
        auto it = current_type_subs_.find(generic.name);
        if (it != current_type_subs_.end() && it->second) {
            // Substitute the generic with its concrete type and mangle that
            return mangle_type(it->second);
        }
        // Fallback: uninstantiated generic - shouldn't reach codegen normally
        return generic.name;
    } else if (type->is<types::ConstGenericType>()) {
        const auto& cgt = type->as<types::ConstGenericType>();
        if (cgt.resolved_value.has_value()) {
            return std::to_string(*cgt.resolved_value);
        }
        return cgt.name;
    } else if (type->is<types::FuncType>()) {
        // Function types are opaque pointers in LLVM, mangle as "Fn"
        return "Fn";
    }

    return "unknown";
}

auto LLVMIRGen::mangle_type_args(const std::vector<types::TypePtr>& args) -> std::string {
    std::string result;
    for (size_t i = 0; i < args.size(); ++i) {
        if (i > 0)
            result += "__";
        result += mangle_type(args[i]);
    }
    return result;
}

auto LLVMIRGen::mangle_struct_name(const std::string& base_name,
                                   const std::vector<types::TypePtr>& type_args) -> std::string {
    if (type_args.empty()) {
        return base_name;
    }
    return base_name + "__" + mangle_type_args(type_args);
}

auto LLVMIRGen::mangle_func_name(const std::string& base_name,
                                 const std::vector<types::TypePtr>& type_args) -> std::string {
    if (type_args.empty()) {
        return base_name;
    }

    // Strip arity disambiguation suffix (___a<N>) if present.
    // This suffix is used internally to distinguish same-named generic functions
    // with different param counts (e.g., mem::take[T](1 param) vs iter::take[I](2 params)).
    // The mangled symbol should use the real function name, not the arity key.
    std::string real_name = base_name;
    auto arity_pos = base_name.find("___a");
    if (arity_pos != std::string::npos) {
        // Verify the suffix is ___a followed by digits only
        bool valid_suffix = true;
        for (size_t i = arity_pos + 4; i < base_name.size(); ++i) {
            if (!std::isdigit(base_name[i])) {
                valid_suffix = false;
                break;
            }
        }
        if (valid_suffix && arity_pos + 4 < base_name.size()) {
            real_name = base_name.substr(0, arity_pos);
        }
    }

    std::string type_suffix = "__" + mangle_type_args(type_args);

    // Phase 4: Add hierarchical path encoding + hash for library generic functions.
    // Look up the module that owns this generic function.
    // Try both the original base_name (arity key) and the real name for lookup.
    auto mod_it = generic_func_modules_.find(base_name);
    if (mod_it == generic_func_modules_.end() && real_name != base_name) {
        mod_it = generic_func_modules_.find(real_name);
    }
    if (mod_it != generic_func_modules_.end() && !mod_it->second.empty()) {
        // Use hierarchical mangling: N<path><name>E__<TypeArgs>_h<hash>
        // e.g., core::iter::take[I32] → N4core4iter4takeE__I32_h7f8a9b1c
        std::string hash = fnv1a_hash_hex(type_suffix);
        return mangle_tml_symbol(mod_it->second, real_name) + type_suffix + "_h" + hash;
    }

    // Local (non-library) generic functions use bare name
    return real_name + type_suffix;
}

} // namespace tml::codegen
