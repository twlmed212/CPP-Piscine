# ex01 — Iter

## 1. Exercise Overview — What are we building?

One function template, `iter`, that **walks through an array and calls a function on
every element**:

```cpp
int nums[] = {1, 2, 3};
::iter(nums, 3, addOne);       // nums becomes {2, 3, 4}
::iter(nums, 3, print<int>);   // prints 2 3 4
```

It must work with **any type of array** (ints, strings, const doubles...) and **any
function** given as third parameter — one that modifies the elements (`T&`) or one that
only reads them (`const T&`).

Files: `Makefile`, `main.cpp`, `iter.hpp`.

---

## 2. Understanding the Subject — What exactly is required?

- **3 parameters, returns nothing** → `void iter(array, length, function)`.
- **"The first parameter is the address of an array"** → a pointer to the first element:
  `T* array`. (In C/C++, when you pass an array to a function, it becomes a pointer to its
  first element.)
- **"the length of the array, passed as a const value"** → `const size_t len`. By value,
  and `const` so the function body can't change it.
- **"a function that will be called on every element"** → the third parameter is
  something callable.
- **"The third parameter can be an instantiated function template"** → we must be able to
  pass `print<int>`, where `print` is itself a template.
- **"may take its argument by const reference or non-const reference"** and the hint
  **"Think carefully about how to support both const and non-const elements"** → this is
  the real difficulty of the exercise. Section 3.4 explains it.
- **"Submit a main.cpp that contains your tests"** → you write your own tests; there is no
  given main.

> Unclear point: the subject doesn't say what to do with a `NULL` array. We chose to do
> nothing (return immediately) — safe and easy to defend.

---

## 3. Concepts We Need to Learn

### 3.1 Arrays decay to pointers

```cpp
int nums[5];
int* p = nums;   // nums "decays" into &nums[0]
p[2] = 7;        // same as nums[2] = 7
```

A function never receives a whole C array, only a pointer to its first element. That's
why it **can't know the size** → the length must be passed separately.

### 3.2 Pointers to functions

A function's name can be used as a value: its address.

```cpp
void addOne(int& n) { n++; }

void (*f)(int&) = addOne;  // f points to addOne
f(x);                      // calls addOne(x)
```

The type `void (*)(int&)` reads: "pointer to a function taking an `int&` and returning
`void`". This is how you pass "a function" as a parameter in C++98.

### 3.3 A template with two type parameters

```cpp
template <typename T, typename F>
void iter(T* array, const size_t len, F func);
```

- `T` = type of the elements (deduced from the array).
- `F` = type of the function (deduced from the third argument).

With `iter(nums, 5, addOne)` the compiler deduces `T = int` and
`F = void (*)(int&)`. Inside, `func(array[i])` simply calls it.

Why `F` and not `void (*func)(T&)` directly? Because that would only accept functions
taking `T&` — a `const T&` function would have a different type and wouldn't match.
With `F` as a free parameter, **any** callable whose argument accepts `array[i]` works:
`void f(T&)`, `void f(const T&)`, `void f(T)`, even a functor (an object with
`operator()`).

### 3.4 The const / non-const problem (the hint of the subject)

Two kinds of functions, two kinds of arrays:

| | `void f(int&)` (modifies) | `void f(const int&)` (reads) |
|---|---|---|
| `int arr[]` | ✅ OK | ✅ OK (non-const → const is allowed) |
| `const int arr[]` | ❌ must NOT compile | ✅ OK |

The bottom-left case must be refused: you cannot modify a const array.

How our version handles it **without any extra code**: for a `const int` array the
compiler deduces `T = const int`. So `array` is a `const int*`, `array[i]` is a
`const int`, and `func(array[i])` with `addOne(int&)` fails:

```
error: binding reference of type 'int&' to 'const int' discards qualifiers
```

That's exactly the behaviour we want: the compiler protects const data.

**Other valid approach** (what some students do): two overloads instead of `F`:

```cpp
template <typename T>
void iter(T* array, const size_t len, void (*f)(T&));

template <typename T>
void iter(const T* array, const size_t len, void (*f)(const T&));
```

It works, but it's more code, it doesn't accept a `const T&` function on a non-const
array without a third overload, and it doesn't accept functors. The `F` version covers
every case with one template. Know both — evaluators like to ask.

### 3.5 Passing an instantiated function template: `print<int>`

```cpp
template <typename T>
void print(const T& x) { std::cout << x << " "; }

::iter(nums, 5, print<int>);  // OK
::iter(nums, 5, print);       // ERROR
```

`print` alone is not a function, it's a recipe. Since `F` is a free template parameter,
the compiler has nothing to deduce `F` from — it can't guess which `print` you want:

```
error: no matching function for call to 'iter(int [5], int, <unresolved overloaded function type>)'
```

`print<int>` is a real function (instantiated with `T = int`) with a real address → OK.
This is what the subject means by "an instantiated function template".

### 3.6 `size_t`

The standard unsigned type for sizes and indexes (what `sizeof` returns). It comes from
`<cstddef>`, so `iter.hpp` includes it — a header must include what it uses.

---

## 4. Important C++98 Rules

- No lambdas (`[](int& x){...}` is C++11) → we pass named functions.
- No `std::function` (C++11), no `<algorithm>` (`std::for_each` is forbidden before Module 08).
- No `nullptr` → `NULL`.
- Template code in the header is allowed (function templates exception).
- Include guards, no `using namespace`.

---

## 5. Understanding the Design

```
iter.hpp
 └── template <T, F> void iter(T* array, const size_t len, F func)

main.cpp (tests)
 ├── template print(const T&)   -> reads, used as print<int>, print<std::string>...
 ├── addOne(int&)               -> modifies ints
 └── toUpper(std::string&)      -> modifies strings
```

`iter` doesn't know or care what the function does. It only does the loop. This
separation ("the loop" vs "what to do with each element") is the idea behind
`std::for_each`, which you'll meet in Module 08.

---

## 6. Step-by-Step Implementation

### Step 1 — The template

```cpp
#ifndef ITER_HPP
#define ITER_HPP

# include <cstddef>

template <typename T, typename F>
void iter(T* array, const size_t len, F func){
    if (!array)
        return ;
    for (size_t i = 0; i < len; i++)
        func(array[i]);
}

#endif
```

Line by line:
- `# include <cstddef>` — for `size_t` and `NULL`.
- `template <typename T, typename F>` — element type and function type.
- `T* array` — address of the first element. If the array is const, `T` itself becomes
  `const something`.
- `const size_t len` — by value; `const` = we promise not to change it in the body.
- `F func` — by value: copying a function pointer is just copying an address (cheap).
- `if (!array) return ;` — protection against a `NULL` pointer: `array[i]` on `NULL` would
  crash (undefined behaviour).
- `for (size_t i = 0; i < len; i++)` — `size_t` for the index too, so we compare
  unsigned with unsigned (no `-Wextra` sign warning).
- `func(array[i]);` — `array[i]` is a reference to the element itself (not a copy), so a
  function taking `T&` really modifies the array.

### Step 2 — Test functions in `main.cpp`

```cpp
template <typename T>
void print(const T& x){
    std::cout << x << " ";
}
```
A function template — used to prove the subject's "instantiated function template" rule.
`const T&` because it only reads.

```cpp
void addOne(int& n){
    n++;
}
```
Takes `int&` → modifies the element in the array.

```cpp
void toUpper(std::string& s){
    for (size_t i = 0; i < s.size(); i++)
        s[i] = std::toupper(static_cast<unsigned char>(s[i]));
}
```
Another modifying function, with another type. `std::toupper` comes from `<cctype>`.
The `static_cast<unsigned char>` is there because `toupper` is only defined for values
that fit in an `unsigned char` (or `EOF`): a negative `char` (accented letters on most
systems) would be undefined behaviour.

### Step 3 — The tests in `main`

`main` is split into sections, each one printing a `----- title -----` line:

| Section | Call | What it proves |
|---|---|---|
| int array | `::iter(nums, 5, print<int>)` then `::iter(nums, 5, addOne)` | read with a `const T&` function, then modify with a `T&` function |
| string array | `::iter(words, 3, toUpper)` | works with a class type, modifying |
| const double array | `::iter(dbl, 3, print<double>)` | const array + const function is OK |
| NULL array | `::iter(static_cast<int*>(NULL), 3, addOne)` | nothing happens, no crash |

To show the evaluator that a const array can't be modified, add
`::iter(dbl, 3, addOne);` to `main.cpp` and run `make`: it must **not** compile.

Why `static_cast<int*>(NULL)`? `NULL` alone is just `0` (an integer), so the compiler
can't deduce `T*` from it. The cast gives it a pointer type.

---

## 7. Code Explanation — the important details

| Detail | Why |
|---|---|
| `typename F` instead of `void (*)(T&)` | accepts `T&`, `const T&` functions and functors with one template |
| `T*` (not `const T*`) | `T` is deduced as `const X` for const arrays, so constness is kept automatically |
| `array[i]` passed directly | it's an lvalue (the real element), so `T&` functions can modify it |
| `if (!array)` | avoid dereferencing `NULL` |
| `size_t` | right type for sizes, no signed/unsigned warning |
| `print<int>` | a template name alone can't be passed — it must be instantiated |

---

## 8. Program Execution — what happens

For `::iter(nums, 5, addOne);`:
1. Compile time: `T = int`, `F = void (*)(int&)` → the compiler writes
   `iter<int, void(*)(int&)>`.
2. Run time: `i = 0` → `addOne(nums[0])` → `nums[0]` becomes 2. And so on until `i = 4`.
3. `i = 5` → `5 < 5` is false → loop ends.

For `::iter(dbl, 3, print<double>);`:
1. `T = const double`, `F = void (*)(const double&)`.
2. `print<double>(dbl[0])` → prints `1.5 `, etc.

Output:

```
----- int array -----
before: 1 2 3 4 5 
after addOne: 2 3 4 5 6 

----- string array -----
before: hello from iter 
after toUpper: HELLO FROM ITER 

----- const double array -----
1.5 2.25 3.75 

----- NULL array -----
nothing happens
```

---

## 9. Testing

| Test | Expected | Why it matters |
|---|---|---|
| int array + `print<int>` | `1 2 3 4 5` | basic case + instantiated template |
| int array + `addOne` | `2 3 4 5 6` | proves elements are modified (references, not copies) |
| string array + `toUpper` | `HELLO FROM ITER` | works with a class type |
| const array + `print<double>` | `1.5 2.25 3.75` | const array works with a const function |
| const array + `addOne` (add the line) | **compile error** | const data is protected |
| `print` without `<int>` | **compile error** | shows why we instantiate |
| `NULL` array | nothing, no crash | robustness |
| `len = 0` | nothing | loop doesn't run |
| `len` too big | **undefined behaviour** | `iter` can't check it — the caller must pass the right length |

You can also test a functor to show the `F` version is general:

```cpp
struct Counter {
    int total;
    Counter() : total(0) {}
    void operator()(const int& x) { total += x; }
};
```

Careful: `F func` is a **copy**, so the `Counter` you pass is not the one that's
incremented. A nice "why?" question for the evaluation.

---

## 10. Common Mistakes

- **`void (*f)(T&)` only** → `print<int>` (`const T&`) doesn't match.
- **`void (*f)(const T&)` only** → can't modify (`addOne` doesn't match).
- **`const T* array` only** → can never modify the elements.
- **Calling `func(copy)`** like `T tmp = array[i]; func(tmp);` → modifications lost.
- **Using `int` for the index** → signed/unsigned comparison warning → `-Werror` fails.
- **Passing `print` instead of `print<int>`** → compile error.
- **Forgetting `<cstddef>`** → works by luck if `<iostream>` is included first, but the
  header is not independent (rule of the subject).
- **Using `std::for_each`** → `<algorithm>` is forbidden.

---

## 11. Evaluation Preparation

**Q: Why does `iter` need the length?**
The array decays to a pointer; a pointer doesn't know how many elements follow.

**Q: Why two template parameters?**
`T` for the elements, `F` for the function. With `F` free, any function whose parameter
accepts `array[i]` works: `T&`, `const T&`, by value, or a functor.

**Q: How do you support const and non-const arrays?**
`T` is deduced as `const X` for a const array, so `array[i]` is const and a modifying
function is refused at compile time. Nothing to write — the type system does it.

**Q: Show me that a const array can't be modified.**
Add `::iter(dbl, 3, addOne);` to `main.cpp` → compile error "discards qualifiers".

**Q: Why `print<int>` and not `print`?**
`print` is a template, not a function; there is no way to deduce which version to pass.
`print<int>` is an actual function with an address.

**Q: Why is the length `const`?**
The subject asks it. It's passed by value, so it only means the body can't change it —
it protects against bugs like modifying `len` inside the loop.

**Q: What if `len` is larger than the real array?**
Undefined behaviour (reading/writing past the end). `iter` has no way to know; that's the
caller's responsibility. This is why Module 08 containers know their size.

**Q: Why is `func` passed by value?**
A function pointer is just an address — copying it is cheap. (For a functor it means
`iter` works on a copy.)

---

## 12. Final Knowledge Checklist

- [ ] I know what "array decays to pointer" means and why `len` is needed.
- [ ] I can read the type `void (*)(int&)`.
- [ ] I can explain how `T` becomes `const X` for a const array.
- [ ] I can show the compile error for const array + modifying function.
- [ ] I know why `print` must be written `print<int>`.
- [ ] I can explain the two-overload alternative and why we chose `F`.
- [ ] I could rewrite `iter.hpp` from memory.
