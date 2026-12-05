# TML v1.0 — Decorators

> **Status: partially implemented.** The built-in `@` decorators that the compiler acts on are `@derive` / `@auto`, `@packed`, `@repr`, `@flags`, `@inline` (with the aliases `@noinline`, `@never_inline`, `@always_inline`), `@test`, `@slow_test`, `@bench`, `@fuzz`, `@should_panic`, `@extern`, `@link`, `@no_mangle`, `@allocates`, and `@simd` / `@interior_mutable` on types. On classes the compiler also reads `@value`, `@pool` and `@pool_tls`, and `@hot` / `@cold` on class methods (vtable hot/cold split only). The MIR path reads the route decorators `@Get`, `@Post`, `@Put`, `@Delete`, `@Patch`, `@Head` and `@Options`. **User-defined `decorator` declarations (section 2 and everything that depends on them: 3, 4, 5, 7, 9.3, 10, 12, 13, 14) and `quote`/splice (section 6) are planned, not implemented.** `decorator` and `quote` are reserved words only: the lexer produces their tokens, and the parser has no rule for them (a declaration starting with `decorator` fails with `P001 Expected declaration`). Code written as the examples in those sections show does not compile. No code was found that acts on `@stable`, `@unstable`, `@deprecated`, `@must_use`, `@when`, `@allow`, `@deny`, `@doc`, `@pre`, `@post`, `@invariant` or `@timeout`; function-level `@simd` has no consumer. Contracts use the syntax `pre:` / `post(result):`, see 15-ERROR-HANDLING.md section 8.

TML provides native support for user-defined decorators as first-class language constructs (planned; see the status block above).

## 1. Overview

Decorators are compile-time or runtime transformations applied to code elements. They enable:

- **Metaprogramming** - Code generation and transformation
- **Cross-cutting concerns** - Logging, caching, validation
- **Domain-specific abstractions** - Custom attributes and behaviors
- **Framework integration** - Testing, serialization, dependency injection

## 2. Decorator Definition (planned, not implemented)

### 2.1 Basic Syntax

```tml
decorator <name> {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        // Transform or inspect target
    }
}
```

### 2.2 Parameterized Decorators

```tml
decorator <name>(<params>) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        // Use params in transformation
    }
}
```

### 2.3 Complete Example

```tml
decorator log_calls(level: LogLevel = LogLevel.Debug) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> {
                let name: String = f.name
                let original: Expr = f.body
                f.body = quote {
                    log(${level}, "Entering: " + ${name})
                    let __result: T = ${original}
                    log(${level}, "Exiting: " + ${name})
                    __result
                }
                DecoratorResult.Modified(f)
            },
            _ -> DecoratorResult.Error("@log_calls only applies to functions"),
        }
    }
}

// Usage
@log_calls(level = LogLevel.Info)
func process_data(data: Data) -> Outcome[Result, Error] {
    // Function body
}
```

## 3. Decorator Target Types

```tml
type DecoratorTarget =
    | Func(FuncDef)           // Functions and methods
    | Type(TypeDef)           // Struct, enum, type alias
    | Field(FieldDef)         // Struct fields
    | Variant(VariantDef)     // Enum variants
    | Param(ParamDef)         // Function parameters
    | Impl(ImplBlock)         // Implementation blocks
    | Mod(ModDef)             // Modules
```

### 3.1 Target-Specific Decorators

```tml
// Only applies to functions
decorator timing {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> transform_func(f),
            _ -> DecoratorResult.Error("@timing only applies to functions"),
        }
    }
}

// Only applies to struct fields
decorator validate(pattern: String) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Field(f) -> add_validation(f, pattern),
            _ -> DecoratorResult.Error("@validate only applies to fields"),
        }
    }
}

// Applies to multiple targets
decorator deprecated(message: String = "Deprecated") {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        compiler.warn(target.span, message)
        DecoratorResult.Unchanged
    }
}
```

## 4. Decorator Results

```tml
type DecoratorResult =
    | Unchanged                      // No modification
    | Modified(DecoratorTarget)      // Replace target
    | AddItem(Item)                  // Add new item (impl, func, etc.)
    | AddItems(List[Item])           // Add multiple items
    | Remove                         // Remove target (use carefully)
    | Error(String)                  // Decorator error
```

### 4.1 Examples

```tml
// Modify function body
DecoratorResult.Modified(f)

// Add generated impl block
DecoratorResult.AddItem(generated_impl)

// Emit warning but don't change
DecoratorResult.Unchanged

// Error for invalid usage
DecoratorResult.Error("Invalid decorator application")
```

## 5. Execution Time

### 5.1 Compile-Time Decorators (Default)

Execute during compilation, transform AST:

```tml
@compile_time  // Default, can be omitted
decorator inline_strings {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        // Runs at compile time
        // Has access to AST
        // Can generate code
    }
}
```

### 5.2 Runtime Decorators

Execute at program startup or first use:

```tml
@runtime
decorator memoize {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> {
                f.body = quote {
                    static cache: Map[Args, Return] = Map.new()
                    let key: Tuple = (${f.params.as_tuple()})
                    if let Just(v) = cache.get(ref key) then {
                        return v.duplicate()
                    }
                    let result: T = ${f.original_body}
                    cache.insert(key, result.duplicate())
                    result
                }
                DecoratorResult.Modified(f)
            },
            _ -> DecoratorResult.Error("@memoize only applies to functions"),
        }
    }
}
```

## 6. Quote and Splice (planned, not implemented)

### 6.1 Quote Syntax

`quote { ... }` creates a code template:

```tml
let code: Code = quote {
    let x: I32 = 1 + 2
    println(x.to_string())
}
```

### 6.2 Splice Syntax

`${expr}` inserts expressions into quotes:

```tml
let value: I32 = 42
let code: Code = quote {
    let x: I32 = ${value}  // Becomes: let x: I32 = 42
}
```

### 6.3 Identifier Splice

`$name` splices identifiers:

```tml
let func_name: String = "my_func"
let code: Code = quote {
    func $func_name() { }  // Becomes: func my_func() { }
}
```

### 6.4 Complete Example

```tml
decorator trace {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> {
                let name: String = f.name
                let params_str: String = f.params.map(do(p) p.name).join(", ")

                f.body = quote {
                    println("[TRACE] ${name}(" + ${params_str} + ")")
                    let __start: Instant = Instant.now()
                    let __result: T = ${f.original_body}
                    let __elapsed: Duration = __start.elapsed()
                    println("[TRACE] ${name} returned in " + __elapsed.as_micros().to_string() + "µs")
                    __result
                }

                DecoratorResult.Modified(f)
            },
            _ -> DecoratorResult.Error("@trace requires a function"),
        }
    }
}
```

## 7. Decorator Composition

### 7.1 Order of Application

Decorators apply top-to-bottom, wrap inside-out:

```tml
@outer       // Applied last, wraps everything
@middle      // Applied second
@inner       // Applied first, closest to original
func example() { }

// Execution: outer(middle(inner(original)))
```

### 7.2 Example

```tml
@log_calls    // Outermost: logs entry/exit
@retry(3)     // Middle: retries on failure
@timing       // Innermost: measures time
func fetch(url: String) -> Outcome[Data, Error] {
    http.get(url)
}

// When called:
// 1. log_calls logs "Entering fetch"
// 2. retry attempts up to 3 times
// 3. timing measures each attempt
// 4. Original function executes
// 5. timing records duration
// 6. retry handles failure
// 7. log_calls logs "Exiting fetch"
```

## 8. Built-in Decorators

Rows marked **not implemented** name decorators that the parser accepts (any
`@name(...)` parses) but that no part of the compiler acts on: writing them has
no effect.

| Decorator | Target | Description |
|-----------|--------|-------------|
| `@test` | Func | Mark as test function |
| `@test(name)` | Func | **Not implemented**: the argument is ignored; the test is named after the function |
| `@bench` | Func | Mark as benchmark |
| `@bench(iterations)` | Func | Benchmark with iteration count (an integer literal) |
| `@inline` | Func, method | Request inlining (emits LLVM `alwaysinline`) |
| `@inline(always)` | Func, method | Force inline (emits LLVM `alwaysinline`) |
| `@inline(never)` | Func, method | Never inline (emits LLVM `noinline`) |
| `@repr(U8\|U16\|I32\|I64)` | Enum | Set the discriminant tag type (default `I32`); see 8.2 |
| `@packed` | Type | Remove inter-field padding (LLVM `<{ ... }>` layout); see 8.2 |
| `@cold` | Class method | Places the method in the cold part of the class vtable; no effect on free functions |
| `@hot` | Class method | Places the method in the hot part of the class vtable; no effect on free functions |
| `@stable` | Any | **Not implemented** |
| `@stable(since)` | Any | **Not implemented** |
| `@unstable` | Any | **Not implemented** |
| `@deprecated` | Any | **Not implemented**: no warning is emitted |
| `@deprecated(msg)` | Any | **Not implemented** |
| `@deprecated(since, removal)` | Any | **Not implemented** |
| `@must_use` | Func/Type | **Not implemented**: no warning is emitted |
| `@must_use(msg)` | Func/Type | **Not implemented** |
| `@derive(...)` | Type | Auto-implement behaviors (see Section 9) |
| `@flags` | Enum | Transform enum into bitflag set (see 04-TYPES.md 3.2.1 and 8.2) |
| `@flags(U8\|U16\|U32\|U64)` | Enum | Bitflag set with explicit underlying type |
| `@simd` | Type | SIMD vector layout for a struct of same-typed lanes; on functions it is **not implemented** |
| `@should_panic` | Func | Expect test to panic |
| `@should_panic(message)` | Func | Expect panic with specific message (`"msg"` or `expected = "msg"`) |
| `@extern("c")` | Func | FFI: bind to C function |
| `@no_mangle` | Func | Emit with bare symbol name (no mangling, external linkage) |
| `@link("lib")` | Module | FFI: link to native library |
| `@when(...)` | Any | **Not implemented** |
| `@doc(...)` | Any | **Not implemented** (documentation comes from `///` comments) |
| `@allow(...)` | Any | **Not implemented** |
| `@deny(...)` | Any | **Not implemented** |
| `@pre(...)` | Func | **Not implemented**; use `pre:` (15-ERROR-HANDLING.md section 8) |
| `@post(...)` | Func | **Not implemented**; use `post(result):` (15-ERROR-HANDLING.md section 8) |
| `@invariant(...)` | Type | **Not implemented** |

### 8.1 Stability System (planned, not implemented)

No part of the compiler acts on `@stable`, `@unstable` or `@deprecated`, and the
flags below do not exist. This section describes the intended design.

TML is meant to provide a stability system inspired by Rust's API stability guarantees:

**Stability Levels:**
- **`@stable`** - API is guaranteed stable (breaking changes require major version bump)
- **`@unstable`** - API may change without warning (experimental features)
- **`@deprecated`** - API will be removed in future version (use alternative)

**Usage Example:**

```tml
// Mark functions with stability annotations
@stable(since = "v1.0")
func print(msg: Str) -> () {
    // Stable API - guaranteed backwards compatible
}

@deprecated(since = "v1.2", use = "Instant::now()")
func time_ms() -> I32 {
    // Deprecated - compiler emits warning
}

@unstable
func experimental_feature() -> () {
    // Unstable - may change in any release
}
```

**Compiler Flags:**
- `--forbid-deprecated` - Treat deprecation warnings as errors
- `--allow-unstable` - Suppress unstable API warnings
- `--stability-report` - Generate usage report of deprecated/unstable APIs

**Stability Guarantees:**
- `@stable` APIs follow semantic versioning
- Breaking changes to `@stable` APIs require major version increment
- `@deprecated` APIs have migration period (minimum 1 minor version)
- Compiler warns about unstable/deprecated API usage by default

### 8.2 Layout and Inlining Decorators

These decorators change the emitted LLVM, not just metadata. The compiler has two
code generators (the AST generator and the MIR generator); `@inline` is honoured
by both, while `@repr`, `@packed` and `@flags` are honoured by the AST generator
only. The routing rule in 8.2.5 makes sure every file that needs them is compiled
by the AST generator.

#### 8.2.1 `@inline`

Dispatches on its argument:

```tml
@inline           // request inlining  -> LLVM `alwaysinline`
func fast() { }

@inline(always)   // force inlining    -> LLVM `alwaysinline`
func hot() { }

@inline(never)    // forbid inlining   -> LLVM `noinline`
func cold_path() { }
```

`@inline(never)` emits `noinline`, the opposite of `@inline` / `@inline(always)`.
The aliases `@always_inline` (same as `@inline(always)`) and `@noinline` /
`@never_inline` (same as `@inline(never)`) are also accepted. The attribute is
emitted on free functions and on methods in `impl` blocks, by both code
generators.

#### 8.2.2 `@repr(U8 | U16 | I32 | I64)`: enum tag type

By default an enum's tag is an `I32`. `@repr` sets the type the tag is stored in:

```tml
@repr(U8)
enum Color { Red, Green, Blue }   // tag is i8; size_of == 1 (4 without @repr)

@repr(U16)
enum Opcode { Nop, Load, Store }  // tag is i16; size_of == 2

@repr(I64)
enum Wide { First, Second, Third } // tag is i64; size_of == 8
```

- **Accepted types.** The checker accepts `U8`, `U16`, `I32` and `I64`; any other
  argument, or a missing one, is error `T086`. `@repr(I32)` is the default
  layout.
- **Tag value.** The tag is the variant's index in declaration order (0, 1, 2, ...).
  `Color::Blue as I64` is `2`.
- **Unsigned tags.** `U8` and `U16` tags are unsigned: casts zero-extend, and
  comparisons (`PartialOrd`, `<`, `>`) and `Hash` treat the tag as unsigned, so
  variant 200 of a `@repr(U8)` enum orders after variant 1.
- **Variant limit (`T088`).** A `@repr(U8)` enum can have at most 256 variants
  and a `@repr(U16)` enum at most 65536. More variants is error `T088`
  ("too many variants for the @repr type").
- **Where the tag type is used.** Construction, `when`, `if let`, `let ... else`,
  drop of the payload, casts, and every derived behavior that reads the tag
  (`PartialEq`, `PartialOrd`, `Hash`, `Debug`, `Display`, `Serialize`,
  `Deserialize`, `FromStr`, `Reflect::variant_tag`). This also holds when the
  enum is declared in another module and when it is generic.
- **Enums with a payload.** The tag still comes first and only the tag field
  changes type. Alignment of the payload is unchanged, so a `@repr(U8)` enum
  whose payload is an `I64` is `{ i8, i64 }`, 16 bytes, the same size as without
  `@repr`.
- **`std::sync::Ordering`** keeps an `I32` tag, which the atomics code relies on.

#### 8.2.3 `@packed`: remove struct padding

`@packed` emits the LLVM packed layout `<{ ... }>`, so fields sit back-to-back
with no alignment padding (matching C `__attribute__((packed))`). This applies to
plain structs, to generic structs (each instantiation, e.g. `Pair[U8, I32]`, is
`<{ i8, i32 }>`), and to structs declared in another module (the module data
records whether a struct is packed).

```tml
@packed
type Fixed { a: I8, b: I64, c: I8 }   // size_of == 10, not 24
```

#### 8.2.4 `@flags`

`@flags` turns an enum of unit variants into a bit set (see 04-TYPES.md 3.2.1).
The underlying type is `U32` by default, or the argument: `U8`, `U16`, `U32`,
`U64`. Variants get the values 1, 2, 4, ... in declaration order; a variant may
give an explicit integer literal instead. The type gets the operators `|`, `&`,
`^`, `~` and the methods `has`, `is_empty`, `bits`, `add`, `remove`, `toggle`,
`none`, `all`, `from_bits`, `eq`, `to_string`, `debug_string` and `to_json`.
Errors: `T081` generic parameters, `T082` a variant with data, `T083` more
variants than bits in the underlying type, `T084` an explicit value that is not
an integer literal.

#### 8.2.5 Which code generator compiles a file

A file is compiled by the AST generator when it declares a `@packed` struct, an
enum with `@repr(U8)`, `@repr(U16)` or `@repr(I64)`, or a `@flags` enum, or when
any module it loads (library or local, directly or through another module)
declares a `@packed` struct or such a `@repr` enum. This is in addition to the
existing reasons (library imports, generics, `Drop`). The MIR generator emits
every struct unpacked, every enum tag as an `i32`, and has no bitflag
operations, so these files must not reach it. The rule looks at every loaded
module, not only at the types the file names: it can send to the AST generator
a file that the MIR generator could have compiled, and never the opposite.

#### 8.2.6 Known gaps

- **Explicit discriminants are ignored outside `@flags`.** In
  `@repr(U8) enum Code { A = 5, B, C = 20 }` the checker accepts the values, but
  the tags stored are still 0, 1, 2 and `Code::A as I64` is `0`. A value that
  does not fit the `@repr` type (for example `A = 300` under `@repr(U8)`) is not
  reported.
- **A `@flags` enum declared in another module** is not recognised as a bit set
  by the importer: module data does not record `@flags` or the flag values, and
  the routing rule above covers only `@flags` enums declared in the file itself.
- **`align_of`** returns 8 for every struct, packed or not.
- **The `--legacy` and Cranelift paths** do not apply the routing rule in 8.2.5.

## 9. @derive Decorator

The `@derive` decorator automatically generates behavior implementations for structs and enums. This is the primary mechanism for reducing boilerplate code.

> **Note:** Earlier documentation used `@auto(...)` syntax. The canonical name is **`@derive(...)`**.

### 9.1 Standard Derive Implementations

```tml
@derive(PartialEq, Ord, Hash, Debug, Duplicate, Default)
type Point = {
    x: F64,
    y: F64,
}
```

### 9.2 Available Derives

| Name | Generated Method | Description |
|--------|-----------|-------------|
| `PartialEq` | `eq(ref this, other: ref Self) -> Bool` | Field-by-field equality |
| `PartialOrd` | `partial_cmp(ref this, other: ref Self) -> Maybe[Ordering]` | Lexicographic partial ordering |
| `Ord` | `cmp(ref this, other: ref Self) -> Ordering` | Total ordering |
| `Hash` | `hash(ref this) -> I64` | FNV-1a hash of all fields |
| `Debug` | `debug_string(ref this) -> Str` | String representation for debugging |
| `Duplicate` | `duplicate(ref this) -> Self` | Field-by-field copy |
| `Default` | `default() -> Self` | Zero-initialized instance (static method) |
| `Reflect` | `variant_name(this) -> Str`, `variant_tag(this) -> I64` | Runtime type introspection (enums) |

### 9.3 Custom Auto

```tml
decorator auto_builder {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Type(t) -> {
                let builder_type: Type = generate_builder_type(t)
                let builder_impl: Impl = generate_builder_impl(t)
                DecoratorResult.AddItems([builder_type, builder_impl])
            },
            _ -> DecoratorResult.Error("auto_builder only applies to types"),
        }
    }
}

@auto_builder
type Config = {
    host: String,
    port: U16,
    timeout: Duration,
}

// Generates ConfigBuilder with .host(), .port(), .timeout(), .build()
```

## 10. Validation Decorators

```tml
decorator validate_email {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Field(f) -> {
                if f.type != Type.String then {
                    return DecoratorResult.Error("@validate_email requires String field")
                }
                add_validation(f, EMAIL_REGEX)
            },
            _ -> DecoratorResult.Error("@validate_email only applies to fields"),
        }
    }
}

decorator validate_range(min: I64, max: I64) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Field(f) -> add_range_check(f, min, max),
            Param(p) -> add_range_check(p, min, max),
            _ -> DecoratorResult.Error("@validate_range applies to fields and params"),
        }
    }
}

type User = {
    @validate_email
    email: String,

    @validate_range(0, 150)
    age: U8,
}
```

## 11. Testing Decorators

```tml
@test
func test_addition() {
    assert_eq(2 + 2, 4)
}

@test(name = "User creation with valid email")
func test_user_creation() {
    let user: User = User.new("test@example.com")
    assert(user.is_ok())
}

@test
@should_panic(expected = "division by zero")
func test_division_by_zero() {
    let _: I32 = 1 / 0
}

@test
@timeout(Duration.seconds(5))
async func test_slow_operation() {
    let result: T = slow_fetch().await
    assert(result.is_ok())
}

@bench(iterations = 1000)
func bench_sorting() {
    let data: List[I32] = generate_random_data(10000)
    data.sort()
}
```

## 12. Framework Integration

### 12.1 Web Framework Example

```tml
decorator route(method: HttpMethod, path: String) {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Func(f) -> {
                // Register route in framework
                router.register(method, path, f)
                DecoratorResult.Unchanged
            },
            _ -> DecoratorResult.Error("@route only applies to functions"),
        }
    }
}

decorator middleware(handler: func(Request, Next) -> Response) {
    // Add middleware to function
}

@route(HttpMethod.Get, "/users/{id}")
@middleware(auth_required)
func get_user(req: Request) -> Response {
    let id: String = req.params.get("id")!
    let user: User = db.find_user(id)!
    Response.json(user)
}
```

### 12.2 Dependency Injection

```tml
decorator inject {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Param(p) -> {
                // Mark parameter for injection
                p.metadata.insert("inject", true)
                DecoratorResult.Modified(Param(p))
            },
            _ -> DecoratorResult.Error("@inject only applies to parameters"),
        }
    }
}

func process(@inject db: Database, @inject logger: Logger, data: Data) {
    // db and logger are injected by the DI container
}
```

## 13. Compiler API

Decorators have access to compiler utilities:

```tml
decorator warn_unused_fields {
    func apply(target: DecoratorTarget) -> DecoratorResult {
        when target {
            Type(t) -> {
                for field in t.fields {
                    if not is_field_used(t, field) then {
                        compiler.warn(field.span, "unused field: " + field.name)
                    }
                }
                DecoratorResult.Unchanged
            },
            _ -> DecoratorResult.Error("applies to types only"),
        }
    }
}
```

### 13.1 Compiler Functions

| Function | Description |
|----------|-------------|
| `compiler.warn(span, msg)` | Emit warning |
| `compiler.error(span, msg)` | Emit error |
| `compiler.note(span, msg)` | Emit note |
| `compiler.type_of(expr)` | Get expression type |
| `compiler.span_of(node)` | Get source location |
| `compiler.resolve(path)` | Resolve path to definition |

## 14. IR Representation

### 14.1 Decorator Definition

```json
{
  "kind": "decorator_def",
  "id": "dec_abc123",
  "name": "retry",
  "params": [
    { "name": "max_attempts", "type": "U32", "default": 3 },
    { "name": "delay_ms", "type": "U32", "default": 1000 }
  ],
  "execution": "compile_time",
  "targets": ["func"],
  "apply_func": { ... }
}
```

### 14.2 Decorated Item

```json
{
  "kind": "func_def",
  "name": "fetch_data",
  "decorators": [
    {
      "name": "retry",
      "resolved": "my_module::retry",
      "args": {
        "max_attempts": 5,
        "delay_ms": 500
      },
      "span": { "file": "main.tml", "start": 10, "end": 35 }
    }
  ],
  "body": { ... }
}
```

## 15. Best Practices

### 15.1 Do

- Keep decorators focused on single responsibility
- Provide clear error messages for invalid usage
- Document expected targets and parameters
- Use compile-time decorators when possible
- Test decorator transformations

### 15.2 Don't

- Modify program semantics unexpectedly
- Create decorators with side effects at definition time
- Rely on decorator application order for correctness
- Generate overly complex code
- Use runtime decorators for compile-time concerns

## 16. FFI Decorators (Foreign Function Interface)

TML provides built-in decorators for seamless C/C++ interoperability.

### 16.1 @extern - External Function Declaration

Declares a function implemented in C/C++ without a TML body:

```tml
// Basic C function (ABI required)
@extern("c")
func puts(s: Str) -> I32

// C function with custom symbol name
@extern("c", name = "GetTickCount64")
func get_tick_count() -> U64

// Windows API with stdcall convention
@extern("stdcall")
func MessageBoxA(hwnd: I32, text: Str, caption: Str, utype: I32) -> I32

// C++ with mangled name
@extern("c++", name = "_ZN3foo3barEi")
func foo_bar(x: I32) -> I32
```

**Supported ABIs:**

| ABI | LLVM Convention | Use Case |
|-----|-----------------|----------|
| `"c"` | (default) | Standard C functions |
| `"c++"` | (default) | C++ with name mangling |
| `"stdcall"` | `x86_stdcallcc` | Windows API |
| `"fastcall"` | `x86_fastcallcc` | Performance-critical |
| `"thiscall"` | `x86_thiscallcc` | C++ methods on Windows |

**Parameters:**

- **First argument (required)**: ABI string - specifies calling convention
- **`name` (optional)**: External symbol name if different from function name

**Constraints:**

- `@extern` functions MUST NOT have a body
- ABI MUST be one of the supported values
- The function signature must match the external symbol exactly

### 16.2 @link - Library Linking

Specifies external libraries to link:

```tml
// Link by library name
@link("user32")
@extern("stdcall")
func MessageBoxA(hwnd: I32, text: Str, caption: Str, utype: I32) -> I32

// Link with path
@link("./vendor/mylib.dll")
@extern("c")
func my_custom_func(x: I32) -> I32

// Link math library (Unix)
@link("m")
@extern("c")
func sin(x: F64) -> F64
```

**Behavior:**

- Library names (no path separators) are passed as `-l<name>` to the linker
- Full paths are passed directly to the linker
- Multiple `@link` decorators can be applied to the same function
- Link libraries are collected and deduplicated during compilation

### 16.3 Complete FFI Example

```tml
// Windows MessageBox example
@link("user32")
@extern("stdcall")
func MessageBoxA(hwnd: I32, text: Str, caption: Str, utype: I32) -> I32

func main() -> I32 {
    MessageBoxA(0, "Hello from TML!", "TML FFI", 0)
    return 0
}

// Unix system call example
@extern("c")
func getenv(name: Str) -> Str

@link("m")
@extern("c")
func sqrt(x: F64) -> F64

@extern("c")
func cos(x: F64) -> F64

func main() -> I32 {
    let home: Str = getenv("HOME")
    let val: F64 = sqrt(2.0) + cos(0.0)
    return 0
}
```

### 16.4 Generated LLVM IR

For `@extern` functions, TML generates LLVM `declare` statements:

```llvm
; @extern("c") func puts(s: Str) -> I32
declare i32 @puts(ptr)

; @extern("stdcall") func MessageBoxA(...) -> I32
declare x86_stdcallcc i32 @MessageBoxA(i32, ptr, ptr, i32)

; @extern("c", name = "atoi") func string_to_int(s: Str) -> I32
declare i32 @atoi(ptr)
```
