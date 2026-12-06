# ex01 — Serialization (`reinterpret_cast`)

## What the exercise asks
A class `Serializer` (not instantiable) with two static methods:
```cpp
static uintptr_t serialize(Data* ptr);
static Data*     deserialize(uintptr_t raw);
```
- `serialize` turns a **pointer** into an **unsigned integer**.
- `deserialize` turns that integer back into a `Data*`.
- In main: serialize `&data`, deserialize the result, and check it's **equal**
  to the original pointer.

`Data` must be a non-empty struct (it has members: `id`, `name`).

## The cast used: `reinterpret_cast`
```cpp
return reinterpret_cast<uintptr_t>(ptr);
return reinterpret_cast<Data*>(raw);
```
**Why reinterpret_cast?**
- A pointer and an integer are **unrelated types**. `static_cast` refuses this:
  `static_cast<uintptr_t>(ptr)` → compile error. Try it in the evaluation!
- `reinterpret_cast` says: "don't convert anything, just **re-read the same bits**
  as another type". The address `0x16dcde530` becomes the number `6137177392`
  — same bits, different type.
- It does no check at all, compile time or runtime. It's the most dangerous cast,
  you are responsible for using it correctly.

## What is `uintptr_t`?
- An unsigned integer type **guaranteed to be big enough to hold a pointer**.
- On 64-bit machines pointers are 8 bytes, but `int` is 4 bytes → putting
  a pointer in an `int` would **cut the address** and you'd lose it.
  `uintptr_t` is always the right size (8 here).
- Included from `<stdint.h>` (in C++98 we use the C header; `<cstdint>` is C++11).

The first lines of `main` print `sizeof(int)`, `sizeof(void*)` and
`sizeof(uintptr_t)` → `4 8 8` to show exactly this.

## What is serialization (in general)?
Turning an object/value into a format that can be **stored or sent** (bytes,
a number, text) and later **rebuilt** (deserialization). Here it's the simplest
version: the pointer becomes a number and comes back.

⚠️ Important: we only serialize the **address**, not the data itself. The
number is only valid while the object is alive and in the same program. If you
save the number to a file and read it in another run, the pointer means nothing.

## Pointer arithmetic experiment (in main)
```cpp
Data arr[2];
uintptr_t r = Serializer::serialize(&arr[0]);
Data* q = Serializer::deserialize(r + sizeof(Data));
q == &arr[1]   // true
```
Once the address is an integer, `+1` means **+1 byte**, not +1 element.
So to go to the next `Data` you add `sizeof(Data)` by hand. With a real
pointer, `&arr[0] + 1` already jumps `sizeof(Data)` bytes.

## Why the class is not instantiable
Same as ex00: only static functions, no state → constructors, copy, `operator=`
and destructor are **private**.

## The 4 C++ casts (summary — good to know for the whole module)
| cast | used for | checked |
|---|---|---|
| `static_cast` | related types: numbers, upcast/downcast you are sure of | compile time |
| `reinterpret_cast` | unrelated types: pointer ↔ integer, pointer ↔ other pointer | nothing |
| `dynamic_cast` | safe downcast in polymorphic classes | runtime |
| `const_cast` | add/remove `const` | compile time |

## Possible evaluation questions
- *Why reinterpret_cast and not static_cast?* → pointer ↔ integer are unrelated
  types; static_cast doesn't compile.
- *Why uintptr_t and not int / unsigned long?* → guaranteed to hold a pointer;
  `int` is too small on 64 bits.
- *Does deserialize create a new Data?* → No. It gives back the **same address**,
  so it points to the same object (`back->name` is still "Mohamed").
- *Is it safe?* → Only if the integer really came from a valid `Data*` that is
  still alive.
