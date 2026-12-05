# TML v1.0 — Memory Management

## 1. Philosophy

TML doesn't use Garbage Collector. Memory is managed via:
- **Ownership** — each value has an owner
- **Borrowing** — temporary loans
- **RAII** — resources released automatically

## 2. Stack vs Heap

### 2.1 Stack (Automatic)

```tml
func example() {
    let x: I32 = 42           // stack
    let point: Point = Point { x: 1.0, y: 2.0 }  // stack (if small)
    let arr: [U8; 16] = [0; 16]  // stack (fixed size)
}  // all released automatically
```

### 2.2 Heap (Managed)

```tml
func example() {
    let s: String = String.from("hello")  // heap
    let list: List[I32] = List.of(1, 2, 3)   // heap
    let map: Map[String, I32] = Map.new()           // heap
}  // heap released when owner goes out of scope
```

## 3. Ownership

### 3.1 Single Rule

Every value has exactly one owner:

```tml
let s1: String = String.from("hello")
// s1 is owner of "hello"

let s2 = s1
// s2 is now owner
// s1 is no longer valid

print(s1)  // ERROR: s1 moved
print(s2)  // OK
```

### 3.2 Move vs Copy

**Move** (heap types):
```tml
let a: String = String.from("hello")
let b: String = a   // move
// a invalid
```

**Copy** (small types):
```tml
let a: I32 = 42
let b: I32 = a   // copy
// both valid
print(a)    // OK
print(b)    // OK
```

Copy types:
- Primitives: `Bool`, `I8`-`I128`, `U8`-`U128`, `F32`, `F64`, `Char`
- Tuples of Copy types
- Arrays of Copy types with fixed size

### 3.3 Duplicate

For explicit copy of non-Copy types:

```tml
let a: String = String.from("hello")
let b: Shared[List[I32]] = a.duplicate()  // deep copy

print(a)  // OK: a still valid
print(b)  // OK: b is independent copy
```

## 4. Borrowing

### 4.1 Immutable References (ref T)

```tml
func print_len(s: ref String) {
    print(s.len().to_string())
}

let s: String = String.from("hello")
print_len(ref s)   // borrow s
print(s)           // s still valid
```

### 4.2 Mutable References (mut ref T)

```tml
func append(s: mut ref String, suffix: String) {
    s.push(suffix)
}

var s: String = String.from("hello")
append(mut ref s, " world")
print(s)  // "hello world"
```

### 4.3 Borrowing Rules

| Scenario | Allowed |
|----------|---------|
| Multiple `ref T` | Yes |
| One `mut ref T` | Yes |
| `ref T` and `mut ref T` together | No |
| Use owner during borrow | Depends |

```tml
var data: List[I32] = List.of(1, 2, 3)

// OK: multiple immutable
let r1: ref List[I32] = ref data
let r2: ref List[I32] = ref data
print(r1.len())

// OK: one mutable
let r3: mut ref List[I32] = mut ref data
r3.push(4)

// ERROR: mixing
let r4: ref List[I32] = ref data
let r5: mut ref List[I32] = mut ref data  // error: r4 still exists
```

## 5. Smart Pointers

### 5.1 Heap[T] — Heap Allocation

```tml
// Allocate on heap
let boxed: Heap[I32] = Heap.new(42)

// Access
print(boxed.get())

// Useful for recursive types
type Tree[T] = Leaf(T) | Node(Heap[Tree[T]], Heap[Tree[T]])
```

### 5.2 Shared[T] — Reference Counting

```tml
use std::shared::Shared

let a: Shared[List[I32]] = Shared.new(List.of(1, 2, 3))
let b: Shared[List[I32]] = a.duplicate()  // increments counter, doesn't copy data

// a and b point to same data
// data released when last Shared is dropped
```

### 5.3 Sync[T] — Atomic Reference Counting

```tml
use std::sync::Sync

let shared: Sync[T] = Sync.new(data)

// Can be sent between threads
spawn(do() {
    let local: Sync[T] = shared.duplicate()
    process(local)
})
```

### 5.4 Weak[T] — Weak Reference

```tml
use std::shared::{Shared, Weak}

let strong: Shared[Node] = Shared.new(Node { value: 42 })
let weak: Weak[Node] = Shared.downgrade(ref strong)

// weak doesn't keep alive
when weak.upgrade() {
    Just(shared) -> use(shared),
    Nothing -> print("already released"),
}
```

## 6. Interior Mutability

Interior mutability allows mutation through shared references for types that
provide their own synchronization or single-threaded access patterns. This is
safe because the type itself guarantees correct access.

**Built-in interior mutable types:**

| Type | Description | Thread-safe? |
|------|-------------|--------------|
| `Cell[T]` | Single-threaded mutation for Copy types | No |
| `RefCell[T]` | Runtime borrow checking for any type | No |
| `Mutex[T]` | Thread-safe with locking | Yes |
| `Shared[T]` | Reference counted (Rc equivalent) | No |
| `Sync[T]` | Thread-safe reference counted (Arc equivalent) | Yes |

### 6.1 Cell[T] — For Copy Types

```tml
use std::cell::Cell

type Counter {
    value: Cell[I32],
}

extend Counter {
    func increment(this) {  // note: this, not mut ref this
        let current: I64 = this.value.get()
        this.value.set(current + 1)
    }
}
```

### 6.2 RefCell[T] — With Runtime Borrow Checking

```tml
use std::cell::RefCell

let data: RefCell[List[I32]] = RefCell.new(List.of(1, 2, 3))

// Immutable borrow
{
    let borrowed: ref List[I32] = data.borrow()
    print(borrowed.len())
}

// Mutable borrow
{
    let mut_borrowed: mut ref List[I32] = data.borrow_mut()
    mut_borrowed.push(4)
}

// Panic if try borrow_mut while borrow exists
```

### 6.3 Custom Interior Mutable Types

You can mark custom types as interior mutable using the `@interior_mutable`
decorator:

```tml
@interior_mutable
type MySyncPrimitive {
    data: I32,
}

extend MySyncPrimitive {
    // This method can mutate through a shared reference
    func set(this, value: I32) {
        // Interior mutation through this (not mut ref this)
        this.data = value  // W001 warning: bypasses borrow checking
    }
}
```

### 6.4 W001 Warning

When mutating through a shared reference to an interior mutable type, the
compiler emits warning W001 to alert that normal borrow checking rules are
being bypassed:

```tml
let c: Cell[I32] = Cell::new(42)
let r: ref Cell[I32] = ref c  // Shared reference
r.set(100)  // W001: interior mutability bypasses borrow checking
```

This warning serves as a reminder that:
- Multiple shared references may exist simultaneously
- Mutation is allowed despite having only a shared reference
- The type itself must ensure safe access patterns

### 6.5 When to Use Interior Mutability

Use interior mutability when:
- You need shared mutable state with multiple owners
- A type must appear immutable externally but mutate internally (e.g., caching)
- Implementing synchronization primitives

Avoid interior mutability when:
- Regular mutable references (`mut ref T`) suffice
- The mutation pattern is straightforward
- Performance is critical (runtime checks have overhead)

## 7. Destruction

### 7.1 Automatic Drop

```tml
func example() {
    let file: Outcome[File, Error] = File.open("data.txt")
    // use file...
}  // file.drop() called automatically
   // file closed
```

### 7.2 Disposable Behavior

```tml
behavior Disposable {
    func drop(this);
}

extend Connection with Disposable {
    func drop(this) {
        this.close()
        log("connection closed")
    }
}
```

### 7.3 Drop Order

Reverse order of declaration:

```tml
func example() {
    let a: Resource = Resource.new("a")
    let b: Resource = Resource.new("b")
    let c: Resource = Resource.new("c")
}
// Drop order: c, b, a
```

## 8. Arenas

For bulk allocation:

```tml
use std::arena::Arena

func process_batch(items: List[Data]) {
    let arena: Arena = Arena.new()

    loop item in items {
        // Allocate in arena, very fast
        let processed: ref T = arena.alloc(transform(item))
        use(processed)
    }
}  // Arena and all allocations released at once
```

## 9. Low-Level Operations

### 9.1 Lowlevel Blocks

The `lowlevel` keyword creates a block where raw pointer operations are used.

> **Status: partial. `lowlevel` restricts nothing in the checker.** What it changes today:
> - Inside a `lowlevel { }` block the type checker types `&x` as `*T` and `&mut x` as `*mut T` instead of `ref T` and `mut ref T` (`compiler/src/types/checker/expr_ops.cpp`, `check_lowlevel` in `expr_special.cpp`). This is the only effect of the block in the type checker; code generation treats the block like an ordinary block.
> - A `lowlevel func` without a body is declared as an external C function by code generation (`compiler/src/codegen/llvm/decl/func.cpp`, `core/runtime_modules.cpp`), and calls to it pass a `ref [T]` argument as its data pointer (`expr/call_user.cpp`). Documentation, formatter and module metadata also record the flag.
> - Nothing refuses a pointer type, a pointer method, or a call to a `lowlevel` function outside a `lowlevel` block. Neither the type checker nor the borrow checker reads the function-level flag (`is_lowlevel`, `is_unsafe`), and the borrow checker contains no reference to `lowlevel` at all. The keyword marks code for the reader and adjusts the typing of `&`; it is not a boundary the compiler enforces.
> - No effect, capability or purity mechanism exists.

```tml
func raw_pointer_example() {
    var x: I32 = 42

    lowlevel {
        // Inside lowlevel, & returns a pointer (*T) instead of a reference (ref T)
        let ptr: *I32 = &x

        // Read value through pointer
        let value: I32 = ptr.read()

        // Write value through pointer
        ptr.write(100)
    }

    // x is now 100
}
```

### 9.2 Pointer Type (*T)

The pointer type `*T` represents a raw pointer to a value of type `T`:

```tml
lowlevel {
    var value: I32 = 42
    let p: *I32 = &value    // Pointer to I32

    var flag: Bool = true
    let q: *Bool = &flag    // Pointer to Bool
}
```

### 9.3 Pointer Methods

Pointers have the following methods:

| Method | Signature | Description |
|--------|-----------|-------------|
| `read` | `func read(this) -> T` | Read the value at the pointer location |
| `write` | `func write(this, value: T)` | Write a value to the pointer location |
| `offset` | `func offset(this, n: I64) -> *T` | Return a pointer offset by n elements |
| `is_null` | `func is_null(this) -> Bool` | Check if pointer is null |

Example:

```tml
func pointer_operations() {
    var a: I32 = 100
    var b: I32 = 200

    lowlevel {
        let pa: *I32 = &a
        let pb: *I32 = &b

        // Read values
        let val_a: I32 = pa.read()  // 100
        let val_b: I32 = pb.read()  // 200

        // Swap using pointers
        let temp: I32 = pa.read()
        pa.write(pb.read())
        pb.write(temp)

        // Check for null
        let not_null: Bool = pa.is_null()  // false

        // Pointer arithmetic
        let next: *I32 = pa.offset(1)  // Pointer to next I32
    }

    // a is now 200, b is now 100
}
```

### 9.4 When to Use Lowlevel

Lowlevel blocks are needed for:
- Raw pointer operations
- FFI (Foreign Function Interface) calls
- Implementing unsafe behaviors
- Memory-mapped I/O
- Custom allocators

```tml
// FFI example
lowlevel {
    // Calling a C function that takes a pointer
    let buffer: *U8 = allocate_buffer(1024)
    external_c_function(buffer)
    free_buffer(buffer)
}
```

### 9.5 Safety Considerations

Because the checker enforces no `lowlevel` boundary (section 9.1), the following applies to pointer code inside and outside `lowlevel` blocks:
- The borrow checker does not track pointer operations
- Dangling pointers are possible
- Null pointer dereference is possible
- Buffer overflows are possible

Always minimize the scope of `lowlevel` blocks and validate pointer operations carefully.

### 9.6 Other Low-Level Operations

- FFI calls
- Access to static mut
- Implementing lowlevel behaviors

## 10. Optimizations

### 10.1 Small String Optimization

```tml
// Small strings (< 24 bytes) don't use heap
let s: String = "hello"  // stack, not heap
```

### 10.2 Move Elision

```tml
func create() -> BigStruct {
    let result: BigStruct = BigStruct { ... }
    return result  // move elided, built in-place
}
```

### 10.3 Zero-Cost Abstractions

```tml
// Iterator chains compile to simple loops
let sum: I32 = items
    .filter(do(x) x > 0)
    .map(do(x) x * 2)
    .sum()

// Equivalent to:
var sum: I32 = 0
loop x in items {
    if x > 0 then sum += x * 2
}
```

## 11. Common Errors

### 11.1 Use After Move

```tml
let s: String = String.from("hello")
let s2 = s
print(s)  // ERROR: s moved

// Fix: duplicate if you need both
let s: String = String.from("hello")
let s2 = s.duplicate()
print(s)   // OK
print(s2)  // OK
```

**Enforcement.** Move semantics are enforced by default (phase0a): use-after-move,
double-consume, borrow-after-move and assign-after-move are hard B-class compile
errors, checked during `build`/`run`. Setting `TML_STRICT_MOVES=0` is a
**deprecated** escape hatch, kept for one release, that suppresses the
move-derived diagnostics — the resulting program falls back to the old behavior
(internal codegen errors or unsound drops at runtime). Do not rely on it.

### 11.2 Dangling Reference

```tml
func dangling() -> ref String {
    let s: String = String.from("hello")
    return ref s  // ERROR: s will be destroyed
}

// Fix: return owned
func valid() -> String {
    let s: String = String.from("hello")
    return s  // move, not reference
}
```

### 11.3 Borrow of Temporary

```tml
let r: ref String = ref String.from("temp")  // ERROR: temporary destroyed

// Fix: bind first
let s: String = String.from("temp")
let r: ref String = ref s
```

## 12. Complex Borrowing Scenarios

This section documents advanced borrowing patterns for LLM reference.

### 12.1 Closure Capture

Closures capture variables from their environment:

```tml
func closure_capture_example() {
    var data: List[T] = List.new()
    data.push(1)

    // Closure captures mut ref data implicitly
    let modifier: func() -> Unit = do() {
        data.push(2)  // Mutable borrow captured
    }

    // ERROR: Cannot borrow data while closure holds mut ref
    // print(data.len())

    modifier()  // Closure executes, releases borrow
    print(data.len())  // OK: borrow released, prints "2"
}

// Move into closure with explicit capture
func move_into_closure() {
    let data: String = String.from("owned")

    // 'move' transfers ownership to closure
    let consumer: func() -> Unit = move do() {
        print(data)  // data moved into closure
    }

    // ERROR: data moved
    // print(data)

    consumer()  // OK
}
```

### 12.2 Struct Field Borrowing

Different struct fields can be borrowed independently:

```tml
type Container {
    items: List[I32],
    metadata: String,
}

func process(c: mut ref Container) {
    // Can borrow different fields simultaneously
    let items_ref: mut ref List[T] = mut ref c.items   // Borrows items field
    let meta_ref: ref Metadata = ref c.metadata     // Borrows metadata field (OK - different fields)

    items_ref.push(42)
    print(meta_ref)
}

func conflict_example(c: mut ref Container) {
    let items_ref: mut ref List[T] = mut ref c.items

    // ERROR: Cannot borrow c.items again
    // let items_ref2 = ref c.items

    // But this is OK: different field
    let meta_ref: ref Metadata = ref c.metadata
}
```

### 12.3 Reborrowing

Temporary borrows from existing references:

```tml
func reborrow_example() {
    var data: String = String.from("hello")
    let r1: mut ref List[I32] = mut ref data

    // Reborrow: temporarily create new reference from existing
    helper(r1)     // r1 is reborrowed as mut ref inside helper
    r1.push("!")   // OK: reborrow ended, r1 still valid
}

func helper(s: mut ref String) {
    s.push(" world")
}

// Reborrow coercion
func reborrow_coercion() {
    var data: String = String.from("test")
    let r: mut ref String = mut ref data

    // mut ref T can be reborrowed as ref T
    let len: U64 = get_len(r)  // r reborrowed as ref String

    r.push("!")  // OK: mutable access restored
}

func get_len(s: ref String) -> U64 {
    return s.len()
}
```

### 12.4 Return Reference Lifetime

When returning references, lifetime must be unambiguous:

```tml
// ERROR: Ambiguous lifetime - which input does output reference?
func longest_error(a: ref String, b: ref String) -> ref String {
    if a.len() > b.len() then a else b
}

// SOLUTION 1: Return owned value (always works)
func longest_owned(a: ref String, b: ref String) -> String {
    if a.len() > b.len() then a.duplicate() else b.duplicate()
}

// SOLUTION 2: Single source reference (lifetime unambiguous)
func longest_from_list(items: ref List[String]) -> ref String {
    // Lifetime tied to items - unambiguous
    var longest: ref String = ref items[0]
    loop item in items.iter() {
        if item.len() > longest.len() then {
            longest = item
        }
    }
    return longest
}

// SOLUTION 3: Return index instead of reference
func longest_index(a: ref String, b: ref String) -> U8 {
    if a.len() > b.len() then 0 else 1
}
```

### 12.5 Non-Lexical Lifetimes (NLL)

Borrows end at last use, not at scope end:

```tml
func nll_example() {
    var data: List[I32] = List.of(1, 2, 3)

    let r: ref List[I32] = ref data[0]
    print(r)          // Last use of r

    // In lexical lifetimes: ERROR (r still in scope)
    // In NLL (TML default): OK (r not used after this point)
    data.push(4)      // Mutable access allowed

    print(data.len()) // Prints 4
}

func nll_conditional() {
    var data: List[I32] = List.of(1, 2, 3)

    let r: ref List[I32] = ref data[0]

    if some_condition() then {
        print(r)      // r used in this branch
    }

    // OK even though r is "in scope" - NLL sees it's not used after if
    data.push(4)
}
```

### 12.5.1 Polonius Borrow Checker (Alternative)

TML also provides the **Polonius** borrow checker as an alternative to NLL. Polonius uses a Datalog-style constraint solver and is strictly more permissive — it accepts all programs NLL accepts, plus additional safe programs that NLL conservatively rejects.

Enable Polonius with the `--polonius` flag:

```bash
tml build file.tml --polonius
tml test tests/ --polonius
```

**Key Concepts:**

| Concept | Description |
|---------|-------------|
| **Origin** | Where a reference came from. Each reference variable has an `OriginId`. Origins flow through assignments and reborrows. |
| **Loan** | A specific borrow operation (`ref x` or `mut ref x`). Loans are created at borrow sites and invalidated by mutations/moves. |
| **Point** | A program point in the control flow graph. Each statement gets a unique `PointId`. |
| **Subset** | `origin1 ⊆ origin2` means origin1's loans flow into origin2. Generated by reborrows and function calls. |

**Algorithm:**
1. Generate input facts from AST traversal (loans, invalidations, CFG edges, subset constraints, liveness)
2. Optionally run location-insensitive pre-check (fast path for simple code)
3. Run fixed-point solver: propagate loans through CFG edges and subset constraints, filtered by origin liveness
4. Detect errors: loan invalidated while still reachable through a live origin

**Example — Polonius accepts, NLL rejects:**

```tml
func conditional_borrow(cond: Bool) {
    var data: I32 = 42
    var result: I32 = 0

    if cond then {
        let r: ref I32 = ref data
        result = r              // Borrow only used in this branch
    } else {
        data = 100              // Mutation only in this branch
    }

    // NLL may reject: sees `ref data` and `data = 100` in same function
    // Polonius accepts: loan from `ref data` is not live at `data = 100`
    //                   because the borrow and mutation are in different branches
    print(result)
}
```

Polonius and NLL produce identical error formats (`BorrowError`), so the rest of the compiler pipeline is unaffected by the choice of checker.

### 12.6 Self-Referential Structures

Self-referential structures require special handling:

```tml
// ERROR: Cannot create self-referential struct directly
type SelfRef {
    data: String,
    // ptr: ref String,  // Would reference data - not allowed
}

// SOLUTION: Use indices instead of references
type Document {
    paragraphs: List[String],
    current_index: U64,  // Index instead of reference
}

extend Document {
    func current(this) -> ref String {
        return ref this.paragraphs[this.current_index]
    }
}

// SOLUTION 2: Use Pin for async/generator contexts
use std::pin::Pin

type Generator {
    // Pin allows controlled self-reference for async
}
```

### 12.7 Iterator Invalidation Prevention

TML's borrow checker prevents iterator invalidation:

```tml
func safe_iteration() {
    var list: List[I32] = List.of(1, 2, 3)

    // ERROR: Cannot mutate while iterating
    // loop item in list.iter() {
    //     list.push(item * 2)  // Would invalidate iterator
    // }

    // SOLUTION 1: Collect first
    let doubled: List[I32] = list.iter().map(do(x) x * 2).collect()
    list.extend(doubled)

    // SOLUTION 2: Index-based iteration
    let len: U64 = list.len()
    loop i in 0 to len {
        let val: I32 = list[i]
        list.push(val * 2)
    }
}
```

### 12.8 Two-Phase Borrow

Method chains with temporary borrows:

```tml
type Builder {
    value: String,
}

extend Builder {
    func append(this, s: ref String) -> mut ref This {
        this.value.push(s)
        return this  // Returns mut ref This
    }

    func build(this) -> String {
        return this.value.duplicate()
    }
}

func builder_chain() {
    var builder: Builder = Builder { value: String.new() }

    // Two-phase borrow enables method chaining
    let result: String = builder
        .append(ref "hello")
        .append(ref " ")
        .append(ref "world")
        .build()

    print(result)  // "hello world"
}
```

## 13. Explicit Lifetimes (Optional)

TML normally infers lifetimes automatically. However, when the compiler cannot
determine which input reference's lifetime should be used for the output, you
can use explicit lifetime annotations.

### 13.1 When Lifetimes Are Ambiguous

When a function has multiple reference parameters and returns a reference,
the compiler cannot determine which parameter's lifetime the return should use:

```tml
// ERROR E031: Cannot determine lifetime of return reference
// Multiple ref params, no 'this' - ambiguous!
func longest(a: ref Str, b: ref Str) -> ref Str {
    if a.len() > b.len() { return a } else { return b }
}
```

### 13.2 Explicit Lifetime Syntax

Use the `life` keyword to declare lifetime parameters:

```tml
// Declare lifetime 'a' and use it to tie input and output lifetimes
func longest[life a](x: ref[a] Str, y: ref[a] Str) -> ref[a] Str {
    if x.len() > y.len() { return x } else { return y }
}

// Multiple lifetimes
func choose_first[life a, life b](x: ref[a] Str, y: ref[b] Str) -> ref[a] Str {
    return x
}
```

### 13.3 The `static` Lifetime

Use `life static` for references that live for the entire program duration:

```tml
// Returns a reference to a string literal (lives forever)
func get_greeting[life static]() -> ref[static] Str {
    return ref "Hello, world!"
}
```

### 13.4 Lifetime Elision Rules

TML automatically infers lifetimes when unambiguous:

| Scenario | Rule |
|----------|------|
| Single ref param | Output uses that param's lifetime |
| Method with `this` | Output uses `this`'s lifetime |
| Multiple ref params, no `this` | **Ambiguous - E031 error** |

```tml
// Rule: single ref param → output uses its lifetime
func identity(s: ref Str) -> ref Str { return s }  // OK, inferred

// Rule: method with this → output uses this's lifetime
extend Container {
    func get_data(this) -> ref Data {
        return ref this.data  // OK, uses this's lifetime
    }
}
```

### 13.5 Workarounds Without Explicit Lifetimes

If you prefer not to use explicit lifetimes, you can restructure your code:

```tml
// Option 1: Return owned value instead of reference
func longest(a: ref Str, b: ref Str) -> Str {
    if a.len() > b.len() { return a.duplicate() } else { return b.duplicate() }
}

// Option 2: Use a method with 'this' to disambiguate
type StringPair {
    first: Str,
    second: Str,
}

extend StringPair {
    func longest(this) -> ref Str {
        if this.first.len() > this.second.len() {
            return ref this.first
        } else {
            return ref this.second
        }
    }
}
```

---

*Previous: [05-SEMANTICS.md](./05-SEMANTICS.md)*
*Next: [07-MODULES.md](./07-MODULES.md) — Module System*
