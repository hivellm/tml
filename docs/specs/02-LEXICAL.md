# TML v1.0 — Lexical Specification

## 1. Encoding

| Aspect | Specification |
|--------|---------------|
| Encoding | UTF-8 (mandatory) |
| Newlines | LF (`\n`) canonical; CRLF normalized |
| Indentation | Spaces (2 or 4); tabs prohibited |
| BOM | Prohibited |

## 2. Keywords (70 reserved words)

```
// Declarations
func      type      enum      union
behavior  impl      mod       use
pub       let       var       const
decorator crate     super     where

// Control flow
if        then      else      when
loop      while     for       in
to        through   break     continue
return    do        throw

// Logical operators (words, not symbols)
and       or        not

// Bitwise operators (word forms)
xor       shl       shr

// Types and references
this      This      as        is
dyn       mut       ref       lowlevel
life      volatile

// Closures
move

// Modules & capabilities
with

// Async
async     await     quote

// OOP (C#-style object-oriented programming)
class     interface extends   implements
override  virtual   abstract  sealed
namespace base      protected private
static    new       prop
```

> **Status:** `decorator` and `quote` are reserved words only. The lexer produces their tokens (`compiler/src/lexer/lexer_core.cpp`), and the parser has no rule for either: a declaration that starts with `decorator` is rejected with `P001` "Expected declaration" (`compiler/src/parser/parser_decl.cpp`). User-defined decorators and `quote`/splice are planned, not implemented. See [25-DECORATORS.md](./25-DECORATORS.md).
>
> **Note:** `enum` is a keyword alias for `type` — both produce the same token.
> **Note:** `true` and `false` are lexed as `BoolLiteral`, not keywords.
> **Note:** `null` is lexed as `NullLiteral` and represents the null pointer value.

### Why Words Over Symbols

| Symbol-based | TML (Word-based) | Reason |
|--------------|------------------|--------|
| `&&` `\|\|` `!` | `and` `or` `not` | Natural language, unambiguous |
| `&T` `&mut T` | `ref T` `mut ref T` | Clear meaning, no symbol overload |
| `..` `..=` | `to` `through` | Reads like English |
| `^` (logical) | `xor` | Unambiguous bitwise XOR |
| `<<` `>>` | `shl` `shr` | Word alternatives for shifts |
| `unsafe` | `lowlevel` | Neutral, descriptive |
| `trait` | `behavior` | Describes what it defines |
| `instanceof` | `is` | Type checking |
| `throw` | `throw` | Error/exception throwing |

## 3. Identifiers

```ebnf
Ident  = Letter (Letter | Digit | '_')*
Letter = 'a'..'z' | 'A'..'Z' | '_'
Digit  = '0'..'9'
```

### Conventions

| Type | Style | Example |
|------|-------|---------|
| Variables | snake_case | `my_value` |
| Functions | snake_case | `calculate_total` |
| Types | PascalCase | `HttpClient` |
| Behaviors | PascalCase | `Comparable` |
| Constants | SCREAMING_CASE | `MAX_SIZE` |
| Modules | snake_case | `http_client` |

### Reserved Identifiers

```
_        // placeholder (discards value)
_name    // private by convention
```

## 4. Literals

### 4.1 Integers

```ebnf
IntLit  = DecInt | HexInt | BinInt | OctInt
DecInt  = Digit (Digit | '_')*
HexInt  = '0x' HexDigit (HexDigit | '_')*
BinInt  = '0b' ('0' | '1' | '_')+
OctInt  = '0o' OctDigit (OctDigit | '_')*
```

**Type suffixes:**
```
i8  i16  i32  i64  i128    // signed
u8  u16  u32  u64  u128    // unsigned
```

**Examples:**
```tml
42
1_000_000
0xFF_AA_BB
0b1010_1010
0o755

42i32
255u8
1_000_000i64
```

### 4.2 Floats

```ebnf
FloatLit = DecInt '.' DecInt Exponent?
Exponent = ('e' | 'E') ('+' | '-')? DecInt
```

**Suffixes:**
```
f32  f64
```

**Examples:**
```tml
3.14159
2.5e10
1.0e-5
3.14f32
```

### 4.3 Strings

```ebnf
String    = '"' StringChar* '"'
StringChar = EscapeSeq | [^"\\\n]

RawString = 'r"' [^"]* '"'
          | 'r#"' .* '"#'

MultiLine = '"""' .* '"""'
```

**Escape sequences:**
| Escape | Meaning |
|--------|---------|
| `\\` | Backslash |
| `\"` | Quote |
| `\n` | Newline |
| `\r` | Carriage return |
| `\t` | Tab |
| `\0` | Null |
| `\xNN` | Hex byte |
| `\u{NNNN}` | Unicode codepoint |
| `\{` | Literal open brace |
| `\}` | Literal close brace |

**Examples:**
```tml
"hello world"
"line1\nline2"
"path: C:\\Users"

r"no \escapes here"
r#"can "quote" freely"#

"""
Multi-line
string
"""
```

### 4.4 Interpolated Strings

Interpolated strings allow embedding expressions within string literals using `{expr}` syntax.

```ebnf
InterpString = '"' (InterpChar | '{' Expr '}')* '"'
InterpChar   = EscapeSeq | [^"\\{\n]
```

**Lexer tokens:**
- `InterpStringStart` - Opening part before first `{`
- `InterpStringMiddle` - Part between `}` and next `{`
- `InterpStringEnd` - Closing part after last `}`

**Examples:**
```tml
// Simple variable interpolation
let name: String = "World"
let msg: String = "Hello {name}!"        // "Hello World!"

// Expression interpolation
let a: I32 = 5
let b: I32 = 3
let result: String = "Sum: {a + b}"      // "Sum: 8"

// Method calls in interpolation
let items: List[I32] = [1, 2, 3]
let info: String = "Count: {items.len()}" // "Count: 3"

// Escaped braces
let code: String = "Use \{ and \} for literals"

// Nested interpolation
let greeting: String = "Hi {user.name}!"
```

**Implementation notes:**
- Expressions in `{}` are evaluated and converted to strings
- Any expression type with `to_string()` method can be interpolated
- Lexer tracks interpolation depth for nested braces
- Type checker validates all interpolated expressions

### 4.5 Template Literals

Template literals use backticks and produce the `Text` type (dynamic, growable strings).

```ebnf
TemplateLiteral = '`' (TemplateChar | '{' Expr '}')* '`'
TemplateChar    = EscapeSeq | [^`\\{\n] | '\n'
```

**Key differences from interpolated strings:**
| Feature | Interpolated Strings (`"..."`) | Template Literals (`` `...` ``) |
|---------|-------------------------------|--------------------------------|
| Result type | `Str` (static) | `Text` (dynamic) |
| Multi-line | No | Yes |
| Heap allocation | No | Yes (with SSO) |
| Growable | No | Yes |

**Lexer tokens:**
- `TemplateLiteralStart` - Opening part before first `{`
- `TemplateLiteralMiddle` - Part between `}` and next `{`
- `TemplateLiteralEnd` - Closing part after last `}`

**Examples:**
```tml
use std::text::Text

// Simple template literal
let greeting: Text = `Hello, World!`

// Variable interpolation
let name: Str = "Alice"
let msg: Text = `Hello, {name}!`       // "Hello, Alice!"

// Expression interpolation with type conversion
let age: I32 = 25
let info: Text = `Age: {age}`          // "Age: 25"

// Multiple interpolations
let x: I32 = 10
let y: I32 = 20
let coords: Text = `x={x}, y={y}`      // "x=10, y=20"

// Multi-line templates
let poem: Text = `Roses are red,
Violets are blue,
TML is great,
And so are you!`

// Escaped braces
let code: Text = `Use \{ and \} for literals`

// Empty template
let empty: Text = ``
```

**Supported interpolation types:**
- `Str` - Directly embedded
- `I32`, `I64` - Converted via `i32_to_str`, `i64_to_str`
- `F64` - Converted via `f64_to_str`
- `Bool` - Converted to `"true"` or `"false"`

**Implementation notes:**
- Template literals always produce `Text` type, even without interpolation
- Text type has Small String Optimization (SSO) for strings ≤23 bytes
- Interpolated expressions are converted and concatenated at runtime
- Lexer tracks template depth separately from interpolated strings

### 4.6 Bytes

```ebnf
Bytes    = 'b"' ByteChar* '"'
ByteChar = EscapeSeq | [\x00-\x7F]
```

**Examples:**
```tml
b"hello"
b"\x00\xFF"
```

### 4.6 Characters

```ebnf
Char = "'" (EscapeSeq | [^'\\\n]) "'"
```

**Examples:**
```tml
'a'
'\n'
'\u{1F600}'
```

### 4.7 Null Literal

The `null` literal represents a null pointer value. It has the type `Ptr[Unit]` and is compatible with any pointer type.

```ebnf
NullLit = 'null'
```

**Type:** `Ptr[Unit]` (compatible with any `Ptr[T]`)

**Examples:**
```tml
// Assign null to a pointer
let ptr: Ptr[I32] = null

// Compare with null
if ptr == null {
    println("Pointer is null")
}

// Use in conditionals
let value: Ptr[String] = get_optional_value()
if value != null {
    println(value)
}

// Return null from functions
func find_item(id: I32) -> Ptr[Item] {
    if not found {
        return null
    }
    return item_ptr
}
```

**Notes:**
- `null` is compatible with any `Ptr[T]` type
- Comparing `null` with non-pointer types is a type error
- Dereferencing `null` causes undefined behavior (use `lowlevel` blocks)

## 5. Operators

### 5.1 Arithmetic

| Operator | Meaning |
|----------|---------|
| `+` | Addition |
| `-` | Subtraction / Negation |
| `*` | Multiplication |
| `/` | Division |
| `%` | Modulo |
| `**` | Exponentiation |

### 5.2 Comparison

| Operator | Meaning |
|----------|---------|
| `==` | Equal |
| `!=` | Not equal |
| `<` | Less than |
| `>` | Greater than |
| `<=` | Less or equal |
| `>=` | Greater or equal |

### 5.3 Logical (Keywords Only)

| Keyword | Meaning |
|---------|---------|
| `and` | Logical AND (short-circuit) |
| `or` | Logical OR (short-circuit) |
| `not` | Logical negation |

**Why keywords?**
```tml
// TML - reads like English
if a and b or not c then ...

// Symbol-based languages - cryptic
if a && b || !c { ... }
```

### 5.4 Bitwise

| Operator | Meaning |
|----------|---------|
| `&` | Bitwise AND |
| `\|` | Bitwise OR |
| `^` | Bitwise XOR |
| `~` | Bitwise NOT |
| `<<` | Shift left |
| `>>` | Shift right |

**Note:** `&` is **only** bitwise AND in TML. References use the `ref` keyword.

### 5.5 Assignment

| Operator | Meaning |
|----------|---------|
| `=` | Assignment |
| `+=` | Add-assign |
| `-=` | Sub-assign |
| `*=` | Mul-assign |
| `/=` | Div-assign |
| `%=` | Mod-assign |
| `&=` | Bitwise And-assign |
| `\|=` | Bitwise Or-assign |
| `^=` | Bitwise Xor-assign |
| `<<=` | Shl-assign |
| `>>=` | Shr-assign |

### 5.6 Conditional

| Operator | Meaning | Example |
|----------|---------|---------|
| `? :` | Ternary conditional | `x > 0 ? x : -x` |

**Examples:**
```tml
// Basic ternary
let max: I32 = a > b ? a : b

// Nested ternary
let max3: I32 = a > b ? (a > c ? a : c) : (b > c ? b : c)

// In expressions
let result: I32 = score > 60 ? score * 2 : score + 10
```

**Precedence:** Between assignment and logical OR (right-associative)

### 5.7 Postfix

| Operator | Meaning | Example |
|----------|---------|---------|
| `!` | Error propagation (try) | `file.read()!` |
| `++` | Postfix increment | `count++` |
| `--` | Postfix decrement | `count--` |

### 5.8 Optional Chaining

| Operator | Meaning | Example |
|----------|---------|---------|
| `?.` | Optional field/method access | `user?.name`, `list?.get(0)` |

If the left-hand side is `Nothing`, the entire expression evaluates to `Nothing`.
Auto-flattening: if the method returns `Maybe[V]`, result is `Maybe[V]` (not `Maybe[Maybe[V]]`).

### 5.9 Type Operators

| Operator | Meaning | Example |
|----------|---------|---------|
| `as` | Type cast | `x as I64` |
| `is` | Type check (returns Bool) | `value is String` |

### 5.10 Pipe Forward

| Operator | Meaning | Example |
|----------|---------|---------|
| `\|>` | Pipe forward | `data \|> process()` |

Desugars `a \|> f(b)` to `f(a, b)` and `a \|> f` to `f(a)`.

### 5.11 Other

| Operator | Meaning |
|----------|---------|
| `->` | Return type arrow |
| `=>` | Match arm separator |
| `..` | Range / struct spread |

### 5.12 Range Keywords

| Keyword | Meaning | Example |
|---------|---------|---------|
| `to` | Exclusive range | `0 to 10` = 0, 1, 2, ... 9 |
| `through` | Inclusive range | `0 through 10` = 0, 1, 2, ... 10 |

```tml
// Ranges in loops
for i in 0 to 10 {
    print(i)  // 0 through 9
}

for i in 1 through 5 {
    print(i)  // 1 through 5
}

// While loops
while count < 10 {
    count = count + 1
}

// Ranges in slices
let first_five: T = items[0 to 5]
let all_from_three: T = items[3 to items.len()]
```

## 6. Type Modifiers

### 6.1 Reference Types

| Modifier | Meaning | Example |
|----------|---------|---------|
| `ref T` | Immutable reference | `ref String` |
| `mut ref T` | Mutable reference | `mut ref String` |
| `ptr T` | Raw pointer (lowlevel) | `ptr U8` |
| `mut ptr T` | Mutable raw pointer | `mut ptr U8` |

**Examples:**
```tml
// Immutable reference
func length(s: ref String) -> U64 {
    return s.len()
}

// Mutable reference
func append(s: mut ref String, suffix: String) {
    s.push(suffix)
}

// Raw pointers (lowlevel only)
@lowlevel
func read_byte(p: ptr U8) -> U8 {
    return p.read()
}
```

**Why `ref` instead of `&`?**
```tml
// TML - clear and unambiguous
func process(data: ref String) -> ref String

// Symbol-based - & has multiple meanings
fn process(data: &String) -> &String
```

## 7. Punctuation

| Symbol | Use |
|--------|-----|
| `(` `)` | Calls, grouping, parameters |
| `[` `]` | Generics, arrays, indices |
| `{` `}` | Blocks |
| `,` | Separator |
| `;` | Terminator (optional) |
| `:` | Type annotation |
| `::` | Path separator |
| `.` | Member access |
| `?.` | Optional chaining |
| `->` | Return type arrow |
| `=>` | Match arm separator |
| `..` | Range / struct spread |
| `\|>` | Pipe forward |
| `!` | Error propagation (postfix) |
| `@` | Directive prefix |
| `$` `${` | Metaprogramming splice |

### Why `[]` for Generics?

```tml
// TML - no ambiguity
List[I32]
Map[String, Value]
a < b   // always comparison

// Symbol-based - ambiguous
Vec<i32>
HashMap<String, Value>
a < b   // comparison or generic?
```

## 8. Directives

Directives use `@` prefix with natural language syntax.

```ebnf
Directive     = '@' DirectiveName DirectiveArgs?
DirectiveName = Ident
DirectiveArgs = '(' (DirectiveArg (',' DirectiveArg)*)? ')'
DirectiveArg  = Ident (':' Value)?
```

**Examples:**
```tml
@test
@when(os: linux)
@derive(PartialEq, Hash, Debug)
@deprecated("Use new_func instead")
@hint(inline: always)
@lowlevel
```

### 8.1 Builtin Directives

| Directive | Meaning |
|-----------|---------|
| `@test` | Marks test function |
| `@test(should_fail)` | Test expected to fail |
| `@benchmark` | Marks benchmark function |
| `@when(...)` | Conditional compilation |
| `@unless(...)` | Negative conditional |
| `@derive(...)` | Auto-derive behavior implementations |
| `@hint(...)` | Compiler optimization hints |
| `@deprecated(...)` | Marks as obsolete |
| `@lowlevel` | Allows low-level operations |
| `@export` | Public API marker |
| `@doc(...)` | Documentation |

### 8.2 Conditional Directives

```tml
@when(os: linux)
func linux_only() { ... }

@when(os: windows)
func windows_only() { ... }

@when(arch: x86_64)
func x64_optimized() { ... }

@when(feature: async)
func async_version() { ... }

@when(debug)
func debug_only() { ... }

@unless(os: windows)
func not_windows() { ... }
```

### 8.3 Derive Directives

> **Note:** `@auto(...)` has been renamed to `@derive(...)`. The old syntax is no longer supported.

```tml
@derive(Debug)            // Generate debug_string() method
@derive(Duplicate)        // Generate .duplicate() method
@derive(PartialEq)        // Generate equality comparison (eq)
@derive(PartialOrd)       // Generate partial ordering (partial_cmp)
@derive(Ord)              // Generate total ordering (cmp)
@derive(Hash)             // Generate hashing (FNV-1a)
@derive(Default)          // Generate default() static method
@derive(Reflect)          // Generate variant_name/variant_tag (enums)

@derive(PartialEq, Hash, Debug)  // Multiple at once
type Point { x: F64, y: F64 }
```

### 8.4 Optimization Hints

```tml
@hint(inline)             // Suggest inlining
@hint(inline: always)     // Force inlining
@hint(inline: never)      // Prevent inlining
@hint(cold)               // Unlikely code path
@hint(hot)                // Hot code path
```

## 9. Preprocessor Directives

TML supports C-style preprocessor directives for conditional compilation.

### 9.1 Conditional Directives

```ebnf
Directive   = '#' DirectiveName DirectiveArgs?
DirectiveName = 'if' | 'ifdef' | 'ifndef' | 'elif' | 'else' | 'endif'
              | 'define' | 'undef' | 'error' | 'warning'
DirectiveExpr = Symbol | '!' DirectiveExpr | DirectiveExpr ('&&' | '||') DirectiveExpr
              | '(' DirectiveExpr ')' | 'defined' '(' Symbol ')'
```

**Examples:**
```tml
// Platform-specific code
#if WINDOWS
func get_platform() -> Str {
    return "Windows"
}
#elif LINUX
func get_platform() -> Str {
    return "Linux"
}
#else
func get_platform() -> Str {
    return "Unknown"
}
#endif

// Feature detection
#ifdef DEBUG
func log(msg: Str) {
    print(msg)
}
#endif

// Negated conditions
#ifndef RELEASE
func debug_assert(cond: Bool) {
    if not cond { panic("Assertion failed") }
}
#endif

// Logical expressions
#if WINDOWS && X86_64
func optimized_impl() { ... }
#endif

#if DEBUG || TEST
func verbose_logging() { ... }
#endif

// defined() function
#if defined(FEATURE_A) && !defined(FEATURE_B)
func feature_a_only() { ... }
#endif
```

### 9.2 Define/Undef Directives

```tml
// Define a symbol
#define MY_FEATURE

// Define with value
#define VERSION "1.0.0"

// Undefine a symbol
#undef MY_FEATURE
```

### 9.3 Error/Warning Directives

```tml
// Emit compilation error
#if !defined(REQUIRED_FEATURE)
#error "REQUIRED_FEATURE must be defined"
#endif

// Emit warning (compilation continues)
#ifdef DEPRECATED_API
#warning "This API is deprecated"
#endif
```

### 9.4 Predefined Symbols

| Category | Symbols | Description |
|----------|---------|-------------|
| **OS** | `WINDOWS`, `LINUX`, `MACOS`, `ANDROID`, `IOS`, `FREEBSD` | Target operating system |
| **OS Family** | `UNIX`, `POSIX` | OS family (Linux, macOS, BSD are UNIX/POSIX) |
| **Architecture** | `X86_64`, `X86`, `ARM64`, `ARM`, `WASM32`, `RISCV64` | Target CPU architecture |
| **Pointer Size** | `PTR_32`, `PTR_64` | Pointer width in bits |
| **Endianness** | `LITTLE_ENDIAN`, `BIG_ENDIAN` | Byte order |
| **Environment** | `MSVC`, `GNU`, `MUSL` | Target environment/ABI |
| **Build Mode** | `DEBUG`, `RELEASE`, `TEST` | Compilation mode |

### 9.5 Expression Operators

| Operator | Description | Example |
|----------|-------------|---------|
| `&&` or `and` | Logical AND | `#if A && B` |
| `\|\|` or `or` | Logical OR | `#if A \|\| B` |
| `!` or `not` | Logical NOT | `#if !A` |
| `defined()` | Check if symbol exists | `#if defined(X)` |
| `()` | Grouping | `#if (A && B) \|\| C` |

**Note:** Both C-style operators (`&&`, `||`, `!`) and TML keywords (`and`, `or`, `not`) are supported in preprocessor expressions.

## 10. Comments

```ebnf
LineComment  = '//' [^\n]* '\n'
BlockComment = '/*' .* '*/'
DocComment   = '///' [^\n]* '\n'
ModuleDoc    = '//!' [^\n]* '\n'
```

**Examples:**
```tml
// Line comment

/* Block
   comment */

/// Documents the following item
/// Supports **markdown**
func example() { }

//! Documents the current module
module utils
```

## 11. Whitespace

- Spaces and newlines ignored between tokens
- No indentation significance (unlike Python)
- Newlines significant only in strings

## 12. Precedence Table

| Precedence | Operators | Associativity |
|------------|-----------|---------------|
| 1 (lowest) | `=` `+=` `-=` `*=` `/=` `%=` `&=` `\|=` `^=` `<<=` `>>=` | Right |
| 2 | `or` | Left |
| 3 | `and` | Left |
| 4 | `not` | Unary |
| 5 | `==` `!=` `<` `>` `<=` `>=` | None |
| 6 | `\|` | Left |
| 7 | `^` `xor` | Left |
| 8 | `&` | Left |
| 9 | `<<` `>>` `shl` `shr` | Left |
| 10 | `+` `-` | Left |
| 11 | `*` `/` `%` | Left |
| 12 | `**` | Right |
| 13 | `as` `is` | Left |
| 14 | Unary `-` `~` `not` `ref` | Unary |
| 15 | `\|>` | Left |
| 16 (highest) | `.` `?.` `()` `[]` `!` `++` `--` | Left |

## 13. Tokenization Example

**Source:**
```tml
func first[T](items: ref List[T]) -> Maybe[T] {
    return items.get(0)
}
```

**Tokens:**
```
KEYWORD(func)
IDENT(first)
LBRACKET
IDENT(T)
RBRACKET
LPAREN
IDENT(items)
COLON
KEYWORD(ref)
IDENT(List)
LBRACKET
IDENT(T)
RBRACKET
RPAREN
ARROW
IDENT(Maybe)
LBRACKET
IDENT(T)
RBRACKET
LBRACE
KEYWORD(return)
IDENT(items)
DOT
IDENT(get)
LPAREN
INT(0)
RPAREN
RBRACE
```

---

*Previous: [01-OVERVIEW.md](./01-OVERVIEW.md)*
*Next: [03-GRAMMAR.md](./03-GRAMMAR.md) — EBNF Grammar*
