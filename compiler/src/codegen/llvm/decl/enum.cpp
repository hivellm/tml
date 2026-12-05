TML_MODULE("codegen_x86")

//! # LLVM IR Generator - Enum Declarations
//!
//! This file implements enum declaration and instantiation code generation.

#include "codegen/llvm/llvm_ir_gen.hpp"

#include <functional>

namespace tml::codegen {

void LLVMIRGen::gen_enum_decl(const parser::EnumDecl& e) {
    // If enum has generic parameters, defer generation until instantiated
    if (!e.generics.empty()) {
        pending_generic_enums_[e.name] = &e;
        return;
    }

    // Skip builtin enums that are already declared in the runtime
    if (e.name == "Ordering") {
        // Register variant values for builtin enums but don't emit type definition
        int tag = 0;
        for (const auto& variant : e.variants) {
            std::string key = e.name + "::" + variant.name;
            enum_variants_[key] = tag++;
        }
        struct_types_[e.name] = "%struct." + e.name;
        return;
    }

    // Check if already emitted (can happen with re-exports across modules, or when a
    // field/annotation reference emitted the type first)
    if (struct_types_.find(e.name) != struct_types_.end()) {
        // Every emission site honors @repr, so the existing definition has this
        // tag width: record it in case the earlier site was a path that does not
        // register enum_tag_type_ itself. (@flags enums use flags_enums_ instead.)
        bool is_flags_decl = false;
        for (const auto& deco : e.decorators) {
            is_flags_decl = is_flags_decl || deco.name == "flags";
        }
        if (!is_flags_decl) {
            register_enum_repr(e.name, repr_from_decorators(e.decorators));
        }
        // Type already emitted, but still need to register variants if not done
        // This handles re-exports across modules
        std::string first_variant_key = e.name + "::" + e.variants[0].name;
        if (enum_variants_.find(first_variant_key) == enum_variants_.end()) {
            int tag = 0;
            for (const auto& variant : e.variants) {
                std::string key = e.name + "::" + variant.name;
                enum_variants_[key] = tag++;
            }
        }
        return;
    }

    // Check if this is a @flags enum
    bool is_flags = false;
    std::string flags_underlying_llvm = "i32";
    for (const auto& deco : e.decorators) {
        if (deco.name == "flags") {
            is_flags = true;
            if (!deco.args.empty() && deco.args[0]->is<parser::IdentExpr>()) {
                const auto& type_arg = deco.args[0]->as<parser::IdentExpr>().name;
                if (type_arg == "U8")
                    flags_underlying_llvm = "i8";
                else if (type_arg == "U16")
                    flags_underlying_llvm = "i16";
                else if (type_arg == "U64")
                    flags_underlying_llvm = "i64";
            }
            break;
        }
    }

    if (is_flags) {
        // @flags enums are raw unsigned integers, NOT struct { i32 }
        std::string type_name = "%struct." + e.name;
        type_defs_buffer_ << "; @flags enum " << e.name << "\n";
        type_defs_buffer_ << type_name << " = type { " << flags_underlying_llvm << " }\n";
        struct_types_[e.name] = type_name;

        // Register variant values with power-of-2 assignment
        FlagsEnumInfo info;
        info.underlying_llvm_type = flags_underlying_llvm;
        info.all_bits_mask = 0;
        uint64_t next_power = 1;

        for (const auto& variant : e.variants) {
            uint64_t value;
            if (variant.discriminant) {
                // Evaluate integer literal discriminant
                if ((*variant.discriminant)->is<parser::LiteralExpr>()) {
                    const auto& lit = (*variant.discriminant)->as<parser::LiteralExpr>();
                    value = std::stoull(std::string(lit.token.lexeme));
                } else {
                    value = next_power;
                    next_power <<= 1;
                }
            } else {
                value = next_power;
                next_power <<= 1;
            }

            std::string key = e.name + "::" + variant.name;
            enum_variants_[key] = static_cast<int>(value);
            info.variant_values.emplace_back(variant.name, value);
            info.all_bits_mask |= value;
        }

        flags_enums_[e.name] = info;

        // Generate built-in methods for @flags
        gen_flags_enum_methods(e, info);

        // Generate @derive support (Debug, Display, PartialEq are auto-derived)
        gen_derive_debug_enum(e);
        gen_derive_display_enum(e);
        return;
    }

    // Honor @repr(U8/U16/I32/I64) on the discriminant tag width. Without @repr the
    // tag stays i32 (the historical default). The checker validates the argument
    // (decl_struct.cpp), so here we only map it to an LLVM integer type. The tag
    // width is recorded in enum_tag_type_ so every read/write site (construction,
    // when-matching, @derive tag readers) can agree on the physical layout.
    std::string tag_llvm = register_enum_repr(e.name, repr_from_decorators(e.decorators));

    // TML enums are represented as tagged unions
    // For now, simple enums are just integers (tag only)
    // Complex enums with data would need { i32, union_data }

    bool has_data = false;
    for (const auto& variant : e.variants) {
        if (variant.tuple_fields.has_value() || variant.struct_fields.has_value()) {
            has_data = true;
            break;
        }
    }

    if (!has_data) {
        // Simple enum - represented as struct with single tag field (@repr width)
        // Emit to type_defs_buffer_ (ensures types before functions)
        std::string type_name = "%struct." + e.name;
        type_defs_buffer_ << type_name << " = type { " << tag_llvm << " }\n";
        struct_types_[e.name] = type_name;

        // For @repr enums, register the single tag field so downstream layout/cast
        // logic (e.g. `enum as Int`, `Int as enum`) reads the narrowed discriminant
        // width instead of assuming i32. Non-@repr enums keep their historical
        // behavior (absent from struct_fields_; cast strategy 3 defaults to i32).
        if (tag_llvm != "i32" && struct_fields_.find(e.name) == struct_fields_.end()) {
            struct_fields_[e.name] = {{"tag", 0, tag_llvm, nullptr}};
        }

        // Register variant values
        int tag = 0;
        for (const auto& variant : e.variants) {
            std::string key = e.name + "::" + variant.name;
            enum_variants_[key] = tag++;
        }
    } else {
        // Complex enum with data - create tagged union
        // Find the largest variant

        // Helper lambda to calculate size of an LLVM type (same as gen_enum_instantiation)
        std::function<size_t(const std::string&)> calc_type_size;
        calc_type_size = [this, &calc_type_size, &e](const std::string& ty) -> size_t {
            if (ty == "{}" || ty == "void")
                return 0; // Unit type has zero size
            if (ty == "i8")
                return 1;
            if (ty == "i16")
                return 2;
            if (ty == "i32" || ty == "float" || ty == "i1")
                return 4;
            if (ty == "i64" || ty == "double" || ty == "ptr")
                return 8;
            if (ty == "i128")
                return 16;
            // Check if it's an array type like "[16 x %struct.Ipv4Addr]" or "[4 x i32]"
            if (ty.size() > 2 && ty.front() == '[') {
                // Parse "[N x ElementType]"
                auto x_pos = ty.find(" x ");
                if (x_pos != std::string::npos) {
                    size_t count = std::stoull(ty.substr(1, x_pos - 1));
                    std::string elem_type = ty.substr(x_pos + 3, ty.size() - x_pos - 4);
                    return count * calc_type_size(elem_type);
                }
            }
            // Check if it's an anonymous struct/tuple type like "{ %struct.Layout, i64 }"
            if (ty.starts_with("{ ") && ty.ends_with(" }")) {
                std::string inner = ty.substr(2, ty.size() - 4); // Remove "{ " and " }"
                size_t tuple_size = 0;
                size_t pos = 0;
                while (pos < inner.size()) {
                    // Find the next element (separated by ", ")
                    size_t next_comma = inner.find(", ", pos);
                    std::string elem = (next_comma == std::string::npos)
                                           ? inner.substr(pos)
                                           : inner.substr(pos, next_comma - pos);
                    tuple_size += calc_type_size(elem);
                    if (next_comma == std::string::npos)
                        break;
                    pos = next_comma + 2;
                }
                return tuple_size > 0 ? tuple_size : 8;
            }
            // Check if it's a struct type
            if (ty.starts_with("%struct.")) {
                std::string struct_name = ty.substr(8); // Remove "%struct."
                // Guard: if this is the enum being defined, avoid infinite recursion.
                // This can happen with recursive enums (e.g., enum Expr with Heap[Expr]).
                if (struct_name == e.name) {
                    return 8; // Self-reference — should be behind Heap (ptr = 8 bytes)
                }
                auto it = struct_fields_.find(struct_name);
                if (it != struct_fields_.end()) {
                    size_t struct_size = 0;
                    size_t max_align = 1;
                    for (const auto& field : it->second) {
                        size_t fsz = calc_type_size(field.llvm_type);
                        size_t fa = (field.llvm_type == "i1")    ? 1
                                    : (field.llvm_type == "i32") ? 4
                                                                 : 8;
                        struct_size = (struct_size + fa - 1) & ~(fa - 1);
                        struct_size += fsz;
                        max_align = std::max(max_align, fa);
                    }
                    struct_size = (struct_size + max_align - 1) & ~(max_align - 1);
                    return struct_size > 0 ? struct_size : 8;
                }

                // For enum types (not in struct_fields_), check enum_instantiations_
                auto enum_it = enum_instantiations_.find(struct_name);
                if (enum_it != enum_instantiations_.end()) {
                    // Use enum_payload_type_ to determine actual layout size
                    std::string enum_type = "%struct." + struct_name;
                    auto ept_it = enum_payload_type_.find(enum_type);
                    if (ept_it != enum_payload_type_.end()) {
                        if (ept_it->second == "i32") {
                            return 8; // { i32, i32 }
                        } else if (ept_it->second == "i64") {
                            return 16; // { i32, i64 } with padding
                        }
                        // Empty means tag-only or large [N x i64]; fall through to default
                    }
                }
            }
            return 8; // Default size
        };

        size_t max_size = 0;
        for (const auto& variant : e.variants) {
            size_t size = 0;
            if (variant.tuple_fields.has_value()) {
                for (const auto& field_type : *variant.tuple_fields) {
                    std::string ty = llvm_type_ptr(field_type);
                    size_t fsz = calc_type_size(ty);
                    size += fsz;
                }
            }
            if (variant.struct_fields.has_value()) {
                for (const auto& field : *variant.struct_fields) {
                    std::string ty = llvm_type_ptr(field.type);
                    size += calc_type_size(ty);
                }
            }
            max_size = std::max(max_size, size);
        }

        // Emit the enum type to type_defs_buffer_ (ensures types before functions)
        std::string type_name = "%struct." + e.name;

        // Compact layout optimization: use smallest payload type that fits.
        // The tag uses the @repr width (tag_llvm); LLVM re-aligns the payload after
        // a narrow tag, so field indices (GEP i32 0, i32 1) stay valid.
        if (max_size == 0) {
            // No payload variants — tag only (e.g. Ordering)
            type_defs_buffer_ << type_name << " = type { " << tag_llvm << " }\n";
            enum_payload_type_[type_name] = "";
        } else if (max_size <= 4) {
            // Fits in i32 (e.g., Maybe[I32], Maybe[Bool])
            type_defs_buffer_ << type_name << " = type { " << tag_llvm << ", i32 }\n";
            enum_payload_type_[type_name] = "i32";
        } else if (max_size <= 8) {
            // Fits in i64 (e.g., Maybe[I64], Maybe[F64], enums with ptr payload)
            type_defs_buffer_ << type_name << " = type { " << tag_llvm << ", i64 }\n";
            enum_payload_type_[type_name] = "i64";
        } else {
            // Large payloads — use [N x i64] for 8-byte-aligned data storage.
            size_t num_i64 = (max_size + 7) / 8;
            type_defs_buffer_ << type_name << " = type { " << tag_llvm << ", ["
                              << std::to_string(num_i64) << " x i64] }\n";
            enum_payload_type_[type_name] = "";
        }
        struct_types_[e.name] = type_name;

        // Register the full enum layout in struct_fields_ so that calc_type_size
        // (in both gen_enum_decl and gen_enum_instantiation) correctly computes the
        // byte size of this enum when it appears as a payload in another generic enum
        // (e.g., Maybe[Type]).  Only the discriminant was previously registered here,
        // causing calc_type_size to return 4 (i32 tag only) instead of the real size.
        // The layout must match the emitted LLVM type above (tag = tag_llvm,
        // i32 unless @repr says otherwise):
        //   max_size==0  → { tag }            (tag only)
        //   max_size<=4  → { tag, i32 }       (8 bytes for i8/i16/i32 tags)
        //   max_size<=8  → { tag, i64 }       (16 bytes)
        //   max_size>8   → { tag, [N x i64] } (8 + N*8 bytes)
        if (struct_fields_.find(e.name) == struct_fields_.end()) {
            std::vector<FieldInfo> fields;
            fields.push_back({"tag", 0, tag_llvm, nullptr});
            if (max_size > 8) {
                size_t num_i64 = (max_size + 7) / 8;
                fields.push_back(
                    {"payload", 1, "[" + std::to_string(num_i64) + " x i64]", nullptr});
            } else if (max_size > 4) {
                fields.push_back({"payload", 1, "i64", nullptr});
            } else if (max_size > 0) {
                fields.push_back({"payload", 1, "i32", nullptr});
            }
            struct_fields_[e.name] = std::move(fields);
        }

        // Register variant values
        int tag = 0;
        for (const auto& variant : e.variants) {
            std::string key = e.name + "::" + variant.name;
            enum_variants_[key] = tag++;
        }
    }

    // Generate @derive support if decorated
    gen_derive_reflect_enum(e);
    gen_derive_partial_eq_enum(e);
    gen_derive_duplicate_enum(e);
    gen_derive_hash_enum(e);
    gen_derive_default_enum(e);
    gen_derive_partial_ord_enum(e);
    gen_derive_ord_enum(e);
    gen_derive_debug_enum(e);
    gen_derive_display_enum(e);
    gen_derive_serialize_enum(e);
    gen_derive_deserialize_enum(e);
    gen_derive_fromstr_enum(e);
}

// Generate a specialized version of a generic enum
void LLVMIRGen::gen_enum_instantiation(const parser::EnumDecl& decl,
                                       const std::vector<types::TypePtr>& type_args) {
    // 1. Create substitution map: T -> I32, K -> Str, etc.
    std::unordered_map<std::string, types::TypePtr> subs;
    for (size_t i = 0; i < decl.generics.size() && i < type_args.size(); ++i) {
        subs[decl.generics[i].name] = type_args[i];
    }

    // 2. Generate mangled name: Maybe[I32] -> Maybe__I32
    std::string mangled = mangle_struct_name(decl.name, type_args);
    std::string type_name = "%struct." + mangled;

    // Check if this type has already been emitted
    if (struct_types_.find(mangled) != struct_types_.end()) {
        // Type already emitted, skip
        return;
    }

    // Honor @repr(U8/U16/I32/I64) on the discriminant tag width for this
    // instantiation (mirrors gen_enum_decl). Recorded under the mangled name so
    // the tag helper resolves it for construction/matching on this concrete type.
    std::string tag_llvm = register_enum_repr(mangled, repr_from_decorators(decl.decorators));

    // Check if any variant has data
    bool has_data = false;
    for (const auto& variant : decl.variants) {
        if (variant.tuple_fields.has_value() || variant.struct_fields.has_value()) {
            has_data = true;
            break;
        }
    }

    if (!has_data) {
        // Simple enum - just a tag
        // Emit to type_defs_buffer_ instead of output_ to ensure type is defined before use
        type_defs_buffer_ << type_name << " = type { " << tag_llvm << " }\n";
        struct_types_[mangled] = type_name;

        int tag = 0;
        for (const auto& variant : decl.variants) {
            std::string key = mangled + "::" + variant.name;
            enum_variants_[key] = tag++;
        }
    } else {
        // Nullable pointer optimization: Maybe[ptr-type] → bare ptr (null = Nothing)
        // When Maybe has exactly 2 variants (one with ptr payload, one empty),
        // represent as just "ptr" where null = Nothing. Matches Rust's Option<&T>.
        // Excludes function types (closures are { ptr, ptr }, not ptr) and dyn types.
        if (decl.name == "Maybe" && decl.variants.size() == 2) {
            bool has_payload = false;
            bool has_empty = false;
            bool is_func_type = false;
            std::string payload_llvm_type;
            for (const auto& variant : decl.variants) {
                if (variant.tuple_fields.has_value() && !variant.tuple_fields->empty()) {
                    types::TypePtr resolved =
                        resolve_parser_type_with_subs(*variant.tuple_fields->at(0), subs);
                    payload_llvm_type = llvm_type_from_semantic(resolved, true);
                    // Check if resolved type is a function/closure (stored as { ptr, ptr })
                    if (resolved) {
                        // Unwrap ref types to get the inner type
                        auto inner = resolved;
                        while (inner->is<types::RefType>()) {
                            inner = inner->as<types::RefType>().inner;
                        }
                        if (inner->is<types::FuncType>()) {
                            is_func_type = true;
                        }
                    }
                    has_payload = true;
                } else {
                    has_empty = true;
                }
            }
            if (has_payload && has_empty && payload_llvm_type == "ptr" && !is_func_type) {
                // Use bare ptr representation — no struct type emitted
                nullable_maybe_types_.insert(mangled);
                struct_types_[mangled] = "ptr";
                int tag = 0;
                for (const auto& variant : decl.variants) {
                    std::string key = mangled + "::" + variant.name;
                    enum_variants_[key] = tag++;
                }
                return;
            }
        }

        // Complex enum with data
        // Calculate max size with substituted types
        // Use for_data=true since these are data fields (Unit -> "{}" not "void")

        // Helper lambda to calculate size of an LLVM type
        std::function<size_t(const std::string&)> calc_type_size;
        calc_type_size = [this, &calc_type_size, &decl, &mangled](const std::string& ty) -> size_t {
            if (ty == "{}" || ty == "void")
                return 0; // Unit type has zero size
            if (ty == "i8")
                return 1;
            if (ty == "i16")
                return 2;
            if (ty == "i32" || ty == "float" || ty == "i1")
                return 4;
            if (ty == "i64" || ty == "double" || ty == "ptr")
                return 8;
            if (ty == "i128")
                return 16;
            // Check if it's an array type like "[16 x %struct.Ipv4Addr]" or "[4 x i32]"
            if (ty.size() > 2 && ty.front() == '[') {
                // Parse "[N x ElementType]"
                auto x_pos = ty.find(" x ");
                if (x_pos != std::string::npos) {
                    size_t count = std::stoull(ty.substr(1, x_pos - 1));
                    std::string elem_type = ty.substr(x_pos + 3, ty.size() - x_pos - 4);
                    return count * calc_type_size(elem_type);
                }
            }
            // Check if it's an anonymous struct/tuple type like "{ %struct.Layout, i64 }"
            if (ty.starts_with("{ ") && ty.ends_with(" }")) {
                std::string inner = ty.substr(2, ty.size() - 4); // Remove "{ " and " }"
                size_t tuple_size = 0;
                size_t pos = 0;
                while (pos < inner.size()) {
                    // Find the next element (separated by ", ")
                    size_t next_comma = inner.find(", ", pos);
                    std::string elem = (next_comma == std::string::npos)
                                           ? inner.substr(pos)
                                           : inner.substr(pos, next_comma - pos);
                    tuple_size += calc_type_size(elem);
                    if (next_comma == std::string::npos)
                        break;
                    pos = next_comma + 2;
                }
                return tuple_size > 0 ? tuple_size : 8;
            }
            // Check if it's a dyn type (fat pointer: { data_ptr, vtable_ptr })
            if (ty.starts_with("%dyn.")) {
                return 16; // { ptr, ptr } = 2 * 8 bytes
            }
            // Check if it's a struct type
            if (ty.starts_with("%struct.")) {
                std::string struct_name = ty.substr(8); // Remove "%struct."
                // Guard: if this is the enum being instantiated, avoid infinite recursion.
                // This can happen with recursive enums (e.g., Tree[T] with Heap[Tree[T]]).
                if (struct_name == mangled || struct_name == decl.name) {
                    return 8; // Self-reference — should be behind Heap (ptr = 8 bytes)
                }
                auto it = struct_fields_.find(struct_name);
                if (it != struct_fields_.end()) {
                    // Compute alignment-aware struct size. Each field is aligned
                    // to its natural alignment before accumulating.
                    size_t struct_size = 0;
                    size_t max_align = 1;
                    for (const auto& field : it->second) {
                        size_t fsz = calc_type_size(field.llvm_type);
                        size_t fa = (field.llvm_type == "i1")    ? 1
                                    : (field.llvm_type == "i32") ? 4
                                                                 : 8;
                        struct_size = (struct_size + fa - 1) & ~(fa - 1);
                        struct_size += fsz;
                        max_align = std::max(max_align, fa);
                    }
                    struct_size = (struct_size + max_align - 1) & ~(max_align - 1);
                    return struct_size > 0 ? struct_size : 8;
                }

                // For enum types (not in struct_fields_), check if it's a known enum instantiation
                // Enums have layout { i32, [N x i64] } = 4 + padding + N*8 bytes
                auto enum_it = enum_instantiations_.find(struct_name);
                if (enum_it != enum_instantiations_.end()) {
                    const auto& inst = enum_it->second;
                    auto decl_it = pending_generic_enums_.find(inst.base_name);
                    if (decl_it != pending_generic_enums_.end()) {
                        // Recursively calculate the inner enum's payload size
                        const parser::EnumDecl* inner_decl = decl_it->second;
                        std::unordered_map<std::string, types::TypePtr> inner_subs;
                        for (size_t i = 0;
                             i < inner_decl->generics.size() && i < inst.type_args.size(); ++i) {
                            inner_subs[inner_decl->generics[i].name] = inst.type_args[i];
                        }

                        size_t inner_max_size = 0;
                        for (const auto& variant : inner_decl->variants) {
                            size_t vsize = 0;
                            if (variant.tuple_fields.has_value()) {
                                for (const auto& field_type : *variant.tuple_fields) {
                                    types::TypePtr resolved =
                                        resolve_parser_type_with_subs(*field_type, inner_subs);
                                    std::string vty = llvm_type_from_semantic(resolved, true);
                                    vsize += calc_type_size(vty);
                                }
                            }
                            inner_max_size = std::max(inner_max_size, vsize);
                        }
                        // Use compact layout sizes matching the actual type emission
                        // (lines 480-498 below). This must stay in sync.
                        if (inner_max_size == 0) {
                            return 4; // { i32 } — tag only
                        } else if (inner_max_size <= 4) {
                            return 8; // { i32, i32 } — compact
                        } else if (inner_max_size <= 8) {
                            return 16; // { i32, i64 } — 4 + 4 padding + 8
                        } else {
                            size_t inner_num_i64 = (inner_max_size + 7) / 8;
                            return 8 + inner_num_i64 * 8; // { i32, [N x i64] }
                        }
                    }
                }
            }
            return 8; // Default size
        };

        size_t max_size = 0;
        for (const auto& variant : decl.variants) {
            size_t size = 0;
            if (variant.tuple_fields.has_value()) {
                for (const auto& field_type : *variant.tuple_fields) {
                    types::TypePtr resolved = resolve_parser_type_with_subs(*field_type, subs);
                    std::string ty = llvm_type_from_semantic(resolved, true);
                    size += calc_type_size(ty);
                }
            }
            if (variant.struct_fields.has_value()) {
                for (const auto& field : *variant.struct_fields) {
                    types::TypePtr resolved = resolve_parser_type_with_subs(*field.type, subs);
                    std::string ty = llvm_type_from_semantic(resolved, true);
                    size += calc_type_size(ty);
                }
            }
            max_size = std::max(max_size, size);
        }

        // Compact layout optimization: use smallest payload type that fits
        // For small payloads (≤8 bytes), use i32 or i64 directly instead of [N x i64].
        // This halves the size of Maybe[I32] from 16 to 8 bytes, matching Rust's layout.
        if (max_size == 0) {
            // No payload variants — tag only
            type_defs_buffer_ << type_name << " = type { " << tag_llvm << " }\n";
            enum_payload_type_[type_name] = "";
        } else if (max_size <= 4) {
            // Fits in i32 (e.g., Maybe[I32], Maybe[Bool], Maybe[U8])
            type_defs_buffer_ << type_name << " = type { " << tag_llvm << ", i32 }\n";
            enum_payload_type_[type_name] = "i32";
        } else if (max_size <= 8) {
            // Fits in i64 (e.g., Maybe[I64], Maybe[F64], Maybe[Str/ptr])
            type_defs_buffer_ << type_name << " = type { " << tag_llvm << ", i64 }\n";
            enum_payload_type_[type_name] = "i64";
        } else {
            size_t num_i64 = (max_size + 7) / 8;
            type_defs_buffer_ << type_name << " = type { " << tag_llvm << ", ["
                              << std::to_string(num_i64) << " x i64] }\n";
            enum_payload_type_[type_name] = "";
        }
        struct_types_[mangled] = type_name;

        // Register fields for generic enums (K001 fix): tag + payload based on max_size.
        // This mirrors the llvm_types.cpp registration so calc_type_size() returns
        // correct sizes for nested generic enums (e.g. Maybe[Maybe[I32]]).
        if (struct_fields_.find(mangled) == struct_fields_.end()) {
            std::vector<FieldInfo> fields;
            fields.push_back({"tag", 0, tag_llvm, nullptr});
            if (max_size > 8) {
                size_t num_i64 = (max_size + 7) / 8;
                fields.push_back({"payload", 1, "[" + std::to_string(num_i64) + " x i64]", nullptr});
            } else if (max_size > 4) {
                fields.push_back({"payload", 1, "i64", nullptr});
            } else if (max_size > 0) {
                fields.push_back({"payload", 1, "i32", nullptr});
            }
            struct_fields_[mangled] = std::move(fields);
        }

        int tag = 0;
        for (const auto& variant : decl.variants) {
            std::string key = mangled + "::" + variant.name;
            enum_variants_[key] = tag++;
        }
    }
}

void LLVMIRGen::gen_flags_enum_methods(const parser::EnumDecl& e, const FlagsEnumInfo& info) {
    std::string type_name = e.name;
    std::string struct_type = "%struct." + type_name;
    const std::string& iN = info.underlying_llvm_type;

    // Suite prefix for test-local types
    std::string suite_prefix;
    if (options_.suite_test_index >= 0 && options_.force_internal_linkage &&
        current_module_prefix_.empty()) {
        suite_prefix = "s" + std::to_string(options_.suite_test_index) + "_";
    }

    std::string prefix = "tml_" + suite_prefix + type_name + "_";

    // Helper to emit only if not already generated
    auto should_emit = [this](const std::string& name) -> bool {
        if (generated_functions_.count(name) > 0)
            return false;
        generated_functions_.insert(name);
        return true;
    };

    int tc = 0;
    auto t = [&tc]() { return "%t" + std::to_string(tc++); };

    // ── has(self, flag) -> Bool ──
    // Returns (self & flag) != 0
    {
        std::string fn = "@" + prefix + "has";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "; @flags method " << type_name << "::has\n";
            type_defs_buffer_ << "define internal i1 " << fn << "(ptr %self, ptr %flag) {\n";
            type_defs_buffer_ << "entry:\n";
            auto sp = t(), sv = t(), fp = t(), fv = t(), a = t(), r = t();
            type_defs_buffer_ << "  " << sp << " = getelementptr inbounds " << struct_type
                              << ", ptr %self, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << sv << " = load " << iN << ", ptr " << sp << "\n";
            type_defs_buffer_ << "  " << fp << " = getelementptr inbounds " << struct_type
                              << ", ptr %flag, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << fv << " = load " << iN << ", ptr " << fp << "\n";
            type_defs_buffer_ << "  " << a << " = and " << iN << " " << sv << ", " << fv << "\n";
            type_defs_buffer_ << "  " << r << " = icmp eq " << iN << " " << a << ", " << fv << "\n";
            type_defs_buffer_ << "  ret i1 " << r << "\n";
            type_defs_buffer_ << "}\n\n";
            // Register in functions_ for call resolution
            // Method call dispatch happens in method.cpp, no need to register in functions_
        }
    }

    // ── is_empty(self) -> Bool ──
    {
        std::string fn = "@" + prefix + "is_empty";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "define internal i1 " << fn << "(ptr %self) {\n";
            type_defs_buffer_ << "entry:\n";
            auto sp = t(), sv = t(), r = t();
            type_defs_buffer_ << "  " << sp << " = getelementptr inbounds " << struct_type
                              << ", ptr %self, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << sv << " = load " << iN << ", ptr " << sp << "\n";
            type_defs_buffer_ << "  " << r << " = icmp eq " << iN << " " << sv << ", 0\n";
            type_defs_buffer_ << "  ret i1 " << r << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── bits(self) -> underlying integer type ──
    {
        std::string fn = "@" + prefix + "bits";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "define internal " << iN << " " << fn << "(ptr %self) {\n";
            type_defs_buffer_ << "entry:\n";
            auto sp = t(), sv = t();
            type_defs_buffer_ << "  " << sp << " = getelementptr inbounds " << struct_type
                              << ", ptr %self, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << sv << " = load " << iN << ", ptr " << sp << "\n";
            type_defs_buffer_ << "  ret " << iN << " " << sv << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── add(self, flag) -> Self ──
    // Returns self | flag
    {
        std::string fn = "@" + prefix + "add";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "define internal " << struct_type << " " << fn
                              << "(ptr %self, ptr %flag) {\n";
            type_defs_buffer_ << "entry:\n";
            auto sp = t(), sv = t(), fp = t(), fv = t(), r = t(), a = t(), sv2 = t();
            type_defs_buffer_ << "  " << sp << " = getelementptr inbounds " << struct_type
                              << ", ptr %self, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << sv << " = load " << iN << ", ptr " << sp << "\n";
            type_defs_buffer_ << "  " << fp << " = getelementptr inbounds " << struct_type
                              << ", ptr %flag, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << fv << " = load " << iN << ", ptr " << fp << "\n";
            type_defs_buffer_ << "  " << r << " = or " << iN << " " << sv << ", " << fv << "\n";
            // Build result struct
            type_defs_buffer_ << "  " << a << " = alloca " << struct_type << "\n";
            type_defs_buffer_ << "  " << sv2 << " = getelementptr inbounds " << struct_type
                              << ", ptr " << a << ", i32 0, i32 0\n";
            type_defs_buffer_ << "  store " << iN << " " << r << ", ptr " << sv2 << "\n";
            auto res = t();
            type_defs_buffer_ << "  " << res << " = load " << struct_type << ", ptr " << a << "\n";
            type_defs_buffer_ << "  ret " << struct_type << " " << res << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── remove(self, flag) -> Self ──
    // Returns self & ~flag
    {
        std::string fn = "@" + prefix + "remove";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "define internal " << struct_type << " " << fn
                              << "(ptr %self, ptr %flag) {\n";
            type_defs_buffer_ << "entry:\n";
            auto sp = t(), sv = t(), fp = t(), fv = t(), nf = t(), r = t(), a = t(), p = t();
            type_defs_buffer_ << "  " << sp << " = getelementptr inbounds " << struct_type
                              << ", ptr %self, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << sv << " = load " << iN << ", ptr " << sp << "\n";
            type_defs_buffer_ << "  " << fp << " = getelementptr inbounds " << struct_type
                              << ", ptr %flag, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << fv << " = load " << iN << ", ptr " << fp << "\n";
            type_defs_buffer_ << "  " << nf << " = xor " << iN << " " << fv << ", -1\n";
            type_defs_buffer_ << "  " << r << " = and " << iN << " " << sv << ", " << nf << "\n";
            type_defs_buffer_ << "  " << a << " = alloca " << struct_type << "\n";
            type_defs_buffer_ << "  " << p << " = getelementptr inbounds " << struct_type
                              << ", ptr " << a << ", i32 0, i32 0\n";
            type_defs_buffer_ << "  store " << iN << " " << r << ", ptr " << p << "\n";
            auto res = t();
            type_defs_buffer_ << "  " << res << " = load " << struct_type << ", ptr " << a << "\n";
            type_defs_buffer_ << "  ret " << struct_type << " " << res << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── toggle(self, flag) -> Self ──
    // Returns self ^ flag
    {
        std::string fn = "@" + prefix + "toggle";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "define internal " << struct_type << " " << fn
                              << "(ptr %self, ptr %flag) {\n";
            type_defs_buffer_ << "entry:\n";
            auto sp = t(), sv = t(), fp = t(), fv = t(), r = t(), a = t(), p = t();
            type_defs_buffer_ << "  " << sp << " = getelementptr inbounds " << struct_type
                              << ", ptr %self, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << sv << " = load " << iN << ", ptr " << sp << "\n";
            type_defs_buffer_ << "  " << fp << " = getelementptr inbounds " << struct_type
                              << ", ptr %flag, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << fv << " = load " << iN << ", ptr " << fp << "\n";
            type_defs_buffer_ << "  " << r << " = xor " << iN << " " << sv << ", " << fv << "\n";
            type_defs_buffer_ << "  " << a << " = alloca " << struct_type << "\n";
            type_defs_buffer_ << "  " << p << " = getelementptr inbounds " << struct_type
                              << ", ptr " << a << ", i32 0, i32 0\n";
            type_defs_buffer_ << "  store " << iN << " " << r << ", ptr " << p << "\n";
            auto res = t();
            type_defs_buffer_ << "  " << res << " = load " << struct_type << ", ptr " << a << "\n";
            type_defs_buffer_ << "  ret " << struct_type << " " << res << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── eq(self, other) -> Bool ──
    // Tag comparison (both are just { iN })
    {
        std::string fn = "@" + prefix + "eq";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "; @flags PartialEq for " << type_name << "\n";
            type_defs_buffer_ << "define internal i1 " << fn << "(ptr %this, ptr %other) {\n";
            type_defs_buffer_ << "entry:\n";
            auto tp = t(), tv = t(), op = t(), ov = t(), r = t();
            type_defs_buffer_ << "  " << tp << " = getelementptr inbounds " << struct_type
                              << ", ptr %this, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << tv << " = load " << iN << ", ptr " << tp << "\n";
            type_defs_buffer_ << "  " << op << " = getelementptr inbounds " << struct_type
                              << ", ptr %other, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << ov << " = load " << iN << ", ptr " << op << "\n";
            type_defs_buffer_ << "  " << r << " = icmp eq " << iN << " " << tv << ", " << ov
                              << "\n";
            type_defs_buffer_ << "  ret i1 " << r << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── Static methods ──

    // ── none() -> Self ──
    // Returns 0 (empty set)
    {
        std::string fn = "@" + prefix + "none";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "define internal " << struct_type << " " << fn << "() {\n";
            type_defs_buffer_ << "entry:\n";
            auto a = t(), p = t(), res = t();
            type_defs_buffer_ << "  " << a << " = alloca " << struct_type << "\n";
            type_defs_buffer_ << "  " << p << " = getelementptr inbounds " << struct_type
                              << ", ptr " << a << ", i32 0, i32 0\n";
            type_defs_buffer_ << "  store " << iN << " 0, ptr " << p << "\n";
            type_defs_buffer_ << "  " << res << " = load " << struct_type << ", ptr " << a << "\n";
            type_defs_buffer_ << "  ret " << struct_type << " " << res << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── all() -> Self ──
    // Returns all_bits_mask
    {
        std::string fn = "@" + prefix + "all";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "define internal " << struct_type << " " << fn << "() {\n";
            type_defs_buffer_ << "entry:\n";
            auto a = t(), p = t(), res = t();
            type_defs_buffer_ << "  " << a << " = alloca " << struct_type << "\n";
            type_defs_buffer_ << "  " << p << " = getelementptr inbounds " << struct_type
                              << ", ptr " << a << ", i32 0, i32 0\n";
            type_defs_buffer_ << "  store " << iN << " " << std::to_string(info.all_bits_mask)
                              << ", ptr " << p << "\n";
            type_defs_buffer_ << "  " << res << " = load " << struct_type << ", ptr " << a << "\n";
            type_defs_buffer_ << "  ret " << struct_type << " " << res << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── from_bits(value: underlying) -> Self ──
    {
        std::string fn = "@" + prefix + "from_bits";
        if (should_emit(fn)) {
            tc = 0;
            type_defs_buffer_ << "define internal " << struct_type << " " << fn << "(" << iN
                              << " %val) {\n";
            type_defs_buffer_ << "entry:\n";
            auto a = t(), p = t(), res = t();
            type_defs_buffer_ << "  " << a << " = alloca " << struct_type << "\n";
            type_defs_buffer_ << "  " << p << " = getelementptr inbounds " << struct_type
                              << ", ptr " << a << ", i32 0, i32 0\n";
            type_defs_buffer_ << "  store " << iN << " %val, ptr " << p << "\n";
            type_defs_buffer_ << "  " << res << " = load " << struct_type << ", ptr " << a << "\n";
            type_defs_buffer_ << "  ret " << struct_type << " " << res << "\n";
            type_defs_buffer_ << "}\n\n";
        }
    }

    // ── to_string(self) -> Str  (Display) ──
    // Returns pipe-separated variant names, e.g. "Read | Write"
    // Returns "(empty)" if no bits are set
    // Uses alloca to avoid complex phi nodes
    {
        std::string fn = "@" + prefix + "to_string";
        if (should_emit(fn)) {
            // Emit string constants for variant names and separators
            std::string const_prefix = "@.flags_" + suite_prefix + type_name;
            type_defs_buffer_ << "; @flags Display string constants for " << type_name << "\n";
            for (const auto& [vname, vval] : info.variant_values) {
                type_defs_buffer_ << const_prefix << "_v_" << vname << " = private constant ["
                                  << (vname.size() + 1) << " x i8] c\"" << vname << "\\00\"\n";
            }
            type_defs_buffer_ << const_prefix << "_sep = private constant [4 x i8] c\" | \\00\"\n";
            type_defs_buffer_ << const_prefix
                              << "_empty = private constant [8 x i8] c\"(empty)\\00\"\n";
            type_defs_buffer_ << "\n";

            tc = 0;
            type_defs_buffer_ << "; @flags Display for " << type_name << "\n";
            type_defs_buffer_ << "define internal ptr " << fn << "(ptr %self) {\n";
            type_defs_buffer_ << "entry:\n";

            // Load the raw value
            auto sp = t(), sv = t();
            type_defs_buffer_ << "  " << sp << " = getelementptr inbounds " << struct_type
                              << ", ptr %self, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << sv << " = load " << iN << ", ptr " << sp << "\n";

            // Check if empty
            auto is_empty_r = t();
            type_defs_buffer_ << "  " << is_empty_r << " = icmp eq " << iN << " " << sv << ", 0\n";
            type_defs_buffer_ << "  br i1 " << is_empty_r << ", label %empty, label %build\n\n";

            // Empty case
            type_defs_buffer_ << "empty:\n";
            type_defs_buffer_ << "  ret ptr " << const_prefix << "_empty\n\n";

            // Build string using alloca to accumulate result
            type_defs_buffer_ << "build:\n";
            auto acc = t();
            type_defs_buffer_ << "  " << acc << " = alloca ptr\n";
            type_defs_buffer_ << "  store ptr null, ptr " << acc << "\n";

            // For each variant, check if its bit is set and concat
            for (size_t i = 0; i < info.variant_values.size(); ++i) {
                const auto& [vname, vval] = info.variant_values[i];
                std::string check_label = "check_v" + std::to_string(i);
                std::string set_label = "set_v" + std::to_string(i);
                std::string next_label = (i + 1 < info.variant_values.size())
                                             ? "check_v" + std::to_string(i + 1)
                                             : "done";

                type_defs_buffer_ << "  br label %" << check_label << "\n\n";
                type_defs_buffer_ << check_label << ":\n";

                // Check if this variant's bit is set
                auto masked = t(), has_bit = t();
                type_defs_buffer_ << "  " << masked << " = and " << iN << " " << sv << ", " << vval
                                  << "\n";
                type_defs_buffer_ << "  " << has_bit << " = icmp ne " << iN << " " << masked
                                  << ", 0\n";
                type_defs_buffer_ << "  br i1 " << has_bit << ", label %" << set_label
                                  << ", label %" << next_label << "\n\n";

                type_defs_buffer_ << set_label << ":\n";
                // Load current accumulated string
                auto cur = t();
                type_defs_buffer_ << "  " << cur << " = load ptr, ptr " << acc << "\n";
                // If current string is null, just use variant name; otherwise concat " | " + name
                auto is_first = t();
                type_defs_buffer_ << "  " << is_first << " = icmp eq ptr " << cur << ", null\n";
                auto with_sep = t();
                type_defs_buffer_ << "  " << with_sep << " = call ptr @str_concat_opt(ptr " << cur
                                  << ", ptr " << const_prefix << "_sep)\n";
                // Free old accumulator (consumed by concat); safe if null
                type_defs_buffer_ << "  call void @tml_str_free(ptr " << cur << ")\n";
                auto base = t();
                type_defs_buffer_ << "  " << base << " = select i1 " << is_first
                                  << ", ptr null, ptr " << with_sep << "\n";
                // Free unused with_sep when is_first (select chose null, with_sep leaks)
                auto unused_sep = t();
                type_defs_buffer_ << "  " << unused_sep << " = select i1 " << is_first << ", ptr "
                                  << with_sep << ", ptr null\n";
                type_defs_buffer_ << "  call void @tml_str_free(ptr " << unused_sep << ")\n";
                auto result = t();
                type_defs_buffer_ << "  " << result << " = call ptr @str_concat_opt(ptr " << base
                                  << ", ptr " << const_prefix << "_v_" << vname << ")\n";
                // Store updated string
                type_defs_buffer_ << "  store ptr " << result << ", ptr " << acc << "\n";
                type_defs_buffer_ << "  br label %" << next_label << "\n\n";
            }

            // Done - return accumulated string
            type_defs_buffer_ << "done:\n";
            auto final_val = t();
            type_defs_buffer_ << "  " << final_val << " = load ptr, ptr " << acc << "\n";
            type_defs_buffer_ << "  ret ptr " << final_val << "\n";
            type_defs_buffer_ << "}\n\n";

            allocating_functions_.insert("to_string");
        }
    }

    // ── debug_string(self) -> Str  (Debug) ──
    // Returns "TypeName(Read | Write)" format
    {
        std::string fn = "@" + prefix + "debug_string";
        if (should_emit(fn)) {
            // Emit type name constant
            std::string const_prefix = "@.flags_" + suite_prefix + type_name;
            std::string debug_prefix_str = type_name + "(";
            std::string debug_suffix_str = ")";
            type_defs_buffer_ << const_prefix << "_dbg_prefix = private constant ["
                              << (debug_prefix_str.size() + 1) << " x i8] c\"" << debug_prefix_str
                              << "\\00\"\n";
            type_defs_buffer_ << const_prefix << "_dbg_suffix = private constant ["
                              << (debug_suffix_str.size() + 1) << " x i8] c\"" << debug_suffix_str
                              << "\\00\"\n\n";

            tc = 0;
            type_defs_buffer_ << "; @flags Debug for " << type_name << "\n";
            type_defs_buffer_ << "define internal ptr " << fn << "(ptr %self) {\n";
            type_defs_buffer_ << "entry:\n";

            // Call to_string first to get the display representation
            auto display = t();
            type_defs_buffer_ << "  " << display << " = call ptr @" << prefix
                              << "to_string(ptr %self)\n";

            // Wrap with "TypeName(" ... ")", freeing intermediates
            auto with_prefix = t();
            type_defs_buffer_ << "  " << with_prefix << " = call ptr @str_concat_opt(ptr "
                              << const_prefix << "_dbg_prefix, ptr " << display << ")\n";
            type_defs_buffer_ << "  call void @tml_str_free(ptr " << display << ")\n";
            auto result = t();
            type_defs_buffer_ << "  " << result << " = call ptr @str_concat_opt(ptr " << with_prefix
                              << ", ptr " << const_prefix << "_dbg_suffix)\n";
            type_defs_buffer_ << "  call void @tml_str_free(ptr " << with_prefix << ")\n";
            type_defs_buffer_ << "  ret ptr " << result << "\n";
            type_defs_buffer_ << "}\n\n";

            allocating_functions_.insert("debug_string");
        }
    }

    // ── to_json(self) -> Str  (Serialize) ──
    // Returns JSON array of set flag names: ["Read", "Write"]
    // Returns "[]" if no bits are set
    {
        std::string fn = "@" + prefix + "to_json";
        if (should_emit(fn)) {
            std::string const_prefix = "@.flags_" + suite_prefix + type_name;

            // Emit JSON string constants for variant names (quoted)
            type_defs_buffer_ << "; @flags Serialize string constants for " << type_name << "\n";
            for (const auto& [vname, vval] : info.variant_values) {
                // \"Name\" format (with escaped quotes for JSON)
                std::string quoted = "\\22" + vname + "\\22";
                size_t len = vname.size() + 2 + 1; // 2 quotes + null
                type_defs_buffer_ << const_prefix << "_jv_" << vname << " = private constant ["
                                  << len << " x i8] c\"" << quoted << "\\00\"\n";
            }
            type_defs_buffer_ << const_prefix
                              << "_json_open = private constant [2 x i8] c\"[\\00\"\n";
            type_defs_buffer_ << const_prefix
                              << "_json_close = private constant [2 x i8] c\"]\\00\"\n";
            type_defs_buffer_ << const_prefix
                              << "_json_comma = private constant [3 x i8] c\", \\00\"\n";
            type_defs_buffer_ << "\n";

            tc = 0;
            type_defs_buffer_ << "; @flags Serialize for " << type_name << "\n";
            type_defs_buffer_ << "define internal ptr " << fn << "(ptr %self) {\n";
            type_defs_buffer_ << "entry:\n";

            // Load the raw value
            auto sp = t(), sv = t();
            type_defs_buffer_ << "  " << sp << " = getelementptr inbounds " << struct_type
                              << ", ptr %self, i32 0, i32 0\n";
            type_defs_buffer_ << "  " << sv << " = load " << iN << ", ptr " << sp << "\n";

            // Start with "["
            auto acc = t();
            type_defs_buffer_ << "  " << acc << " = alloca ptr\n";
            auto open = t();
            type_defs_buffer_ << "  " << open << " = call ptr @str_concat_opt(ptr null, ptr "
                              << const_prefix << "_json_open)\n";
            type_defs_buffer_ << "  store ptr " << open << ", ptr " << acc << "\n";

            // Track if we need comma
            auto need_comma = t();
            type_defs_buffer_ << "  " << need_comma << " = alloca i1\n";
            type_defs_buffer_ << "  store i1 0, ptr " << need_comma << "\n";

            // For each variant, check if its bit is set
            for (size_t i = 0; i < info.variant_values.size(); ++i) {
                const auto& [vname, vval] = info.variant_values[i];
                std::string check_label = "jcheck_v" + std::to_string(i);
                std::string set_label = "jset_v" + std::to_string(i);
                std::string next_label = (i + 1 < info.variant_values.size())
                                             ? "jcheck_v" + std::to_string(i + 1)
                                             : "jdone";

                type_defs_buffer_ << "  br label %" << check_label << "\n\n";
                type_defs_buffer_ << check_label << ":\n";

                auto masked = t(), has_bit = t();
                type_defs_buffer_ << "  " << masked << " = and " << iN << " " << sv << ", " << vval
                                  << "\n";
                type_defs_buffer_ << "  " << has_bit << " = icmp ne " << iN << " " << masked
                                  << ", 0\n";
                type_defs_buffer_ << "  br i1 " << has_bit << ", label %" << set_label
                                  << ", label %" << next_label << "\n\n";

                type_defs_buffer_ << set_label << ":\n";
                // Load current string and comma flag
                auto cur = t();
                type_defs_buffer_ << "  " << cur << " = load ptr, ptr " << acc << "\n";
                auto nc = t();
                type_defs_buffer_ << "  " << nc << " = load i1, ptr " << need_comma << "\n";
                // Add comma if needed
                auto with_comma = t();
                type_defs_buffer_ << "  " << with_comma << " = call ptr @str_concat_opt(ptr " << cur
                                  << ", ptr " << const_prefix << "_json_comma)\n";
                auto base = t();
                type_defs_buffer_ << "  " << base << " = select i1 " << nc << ", ptr " << with_comma
                                  << ", ptr " << cur << "\n";
                // Free old accumulator when comma was added (cur consumed into with_comma)
                // Free unused with_comma when no comma needed
                auto to_free = t();
                type_defs_buffer_ << "  " << to_free << " = select i1 " << nc << ", ptr " << cur
                                  << ", ptr " << with_comma << "\n";
                type_defs_buffer_ << "  call void @tml_str_free(ptr " << to_free << ")\n";
                // Add quoted variant name
                auto result = t();
                type_defs_buffer_ << "  " << result << " = call ptr @str_concat_opt(ptr " << base
                                  << ", ptr " << const_prefix << "_jv_" << vname << ")\n";
                // Free intermediate (base was consumed into result)
                type_defs_buffer_ << "  call void @tml_str_free(ptr " << base << ")\n";
                type_defs_buffer_ << "  store ptr " << result << ", ptr " << acc << "\n";
                type_defs_buffer_ << "  store i1 1, ptr " << need_comma << "\n";
                type_defs_buffer_ << "  br label %" << next_label << "\n\n";
            }

            // Close with "]", freeing the accumulated intermediate
            type_defs_buffer_ << "jdone:\n";
            auto final_val = t();
            type_defs_buffer_ << "  " << final_val << " = load ptr, ptr " << acc << "\n";
            auto closed = t();
            type_defs_buffer_ << "  " << closed << " = call ptr @str_concat_opt(ptr " << final_val
                              << ", ptr " << const_prefix << "_json_close)\n";
            type_defs_buffer_ << "  call void @tml_str_free(ptr " << final_val << ")\n";
            type_defs_buffer_ << "  ret ptr " << closed << "\n";
            type_defs_buffer_ << "}\n\n";

            allocating_functions_.insert("to_json");
        }
    }
}

} // namespace tml::codegen
