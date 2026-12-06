# ex02 — Identify real type (`dynamic_cast`)

## What the exercise asks
- A class `Base` with **only a public virtual destructor**.
- Three empty classes `A`, `B`, `C` that publicly inherit from `Base`.
- `Base* generate(void)` → randomly creates an `A`, `B` or `C`, returns it as `Base*`.
- `void identify(Base* p)` → prints the real type using the pointer.
- `void identify(Base& p)` → prints the real type using a reference,
  **without using a pointer inside**.
- `<typeinfo>` is **forbidden** (so no `typeid`, no `std::bad_cast`).

## The cast used: `dynamic_cast`
We have a `Base*` but we don't know if it's really an `A`, `B` or `C`.
Going from parent to child is called a **downcast**. `dynamic_cast` checks
**at runtime** if the object really is of that type.

### With a pointer
```cpp
if (dynamic_cast<A*>(p))
```
- If `p` really points to an `A` → returns a valid `A*`.
- If not → returns **NULL**.
- So we just test the result. If all three are NULL → unknown (e.g. `p` is NULL).

### With a reference
```cpp
try {
    A& a = dynamic_cast<A&>(p);
    (void)a;
    std::cout << "A" << std::endl;
    return ;
} catch (const std::exception& e) {
}
```
- A reference **can't be NULL**, so on failure `dynamic_cast` **throws an
  exception** (`std::bad_cast`).
- `std::bad_cast` is declared in `<typeinfo>`, which is forbidden. But
  `std::bad_cast` **inherits from `std::exception`**, so we catch it as
  `const std::exception&` (same as in module 05) without naming `bad_cast`.
  `catch (...)` would also work: it catches anything.
- `(void)a;` is there because `a` is unused and `-Werror` would fail the build.
- We try A, then B, then C; the first one that doesn't throw is the answer.
- No pointer used anywhere inside this function, as required.

## Why `Base` needs a virtual destructor
1. **dynamic_cast only works on polymorphic classes** = classes with at least one
   virtual function. Without the `virtual`, `dynamic_cast<A*>(p)` doesn't even
   compile. The virtual destructor is the "minimum" virtual function.
2. Polymorphic objects have a hidden pointer (**vptr**) to a table (**vtable**)
   with type info. That's what `dynamic_cast` reads at runtime to know the real type.
3. `delete obj;` where `obj` is `Base*` but really an `A`: without a virtual
   destructor, only `~Base()` would run → undefined behavior. With virtual, the
   right destructor (`~A()` then `~Base()`) is called.

## Why not static_cast here?
`static_cast<A*>(p)` compiles fine but **does not check anything**. If `p` is
really a `B`, you get a wrong pointer and using it is undefined behavior.
`static_cast` is only OK for a downcast when you are **100% sure** of the type.
`dynamic_cast` is the safe one, with a small runtime cost.

## generate()
```cpp
srand(time(NULL));   // once, in main
int choise = rand() % 3;  // 0, 1 or 2
```
- `srand` seeds the random generator with the current time, so each run gives
  different results. Call it **once**, not in every `generate()` call.
- `new A` returned as `Base*` → this is an **upcast** (child → parent): it's
  implicit and always safe.
- Memory: every `new` has a `delete obj;` in main → no leaks.

## Orthodox Canonical Form?
The subject says these four classes **don't** need it. A, B and C are empty.

## Test it
```
make && ./identify
----- Test 1 -----
Generated: B
Identify by pointer: B
Identify by refrence: B
...
----- NULL pointer -----
Identify by pointer: Unknow type
```
Check that "generated" always matches both identify lines.

## Possible evaluation questions
- *Which cast and why?* → `dynamic_cast`, safe runtime-checked downcast.
- *What does dynamic_cast return on failure?* → pointer: NULL; reference: throws.
- *Why catch std::exception and not std::bad_cast?* → bad_cast is in `<typeinfo>` (forbidden), and it inherits from std::exception anyway.
- *What if you remove `virtual` from ~Base?* → `dynamic_cast` won't compile
  (Base is no longer polymorphic).
- *Upcast vs downcast?* → upcast child→parent (implicit, safe), downcast
  parent→child (needs a check → dynamic_cast).
- *Is there a cost?* → yes, a runtime check using the vtable / RTTI.

## Module 06 recap — one cast per exercise
| ex | cast | why |
|---|---|---|
| ex00 | `static_cast` | convert between scalar types (char/int/float/double) |
| ex01 | `reinterpret_cast` | pointer ↔ integer (unrelated types, same bits) |
| ex02 | `dynamic_cast` | find the real type of a polymorphic object at runtime |
