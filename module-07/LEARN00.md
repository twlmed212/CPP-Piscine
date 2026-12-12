# ex00 — Start with a few functions (`swap`, `min`, `max`)

## 1. Exercise Overview — What are we building?

Three small functions that work with **any type**:

| Function | What it does | Returns |
|---|---|---|
| `swap(a, b)` | exchanges the values of `a` and `b` | nothing |
| `min(a, b)` | the smallest of the two (**the second one if equal**) | one of the two values |
| `max(a, b)` | the greatest of the two (**the second one if equal**) | one of the two values |

"Any type" means: `int`, `double`, `std::string`, your own class... as long as both
arguments have **the same type** and that type supports the comparison operators.

Writing `swapInt`, `swapDouble`, `swapString`... would be copy-paste of the exact same
logic. Templates solve this: we write the logic **once**, the compiler writes the
versions for each type.

Files: `Makefile`, `main.cpp`, `whatever.hpp`.

---

## 2. Understanding the Subject — What exactly is required?

Read the subject line by line:

- **"function templates"** → not overloads, not macros: `template <typename T>`.
- **"swap ... does not return anything"** → return type `void`, and it must modify the
  caller's variables → parameters must be **references**.
- **"If they are equal, it returns the second one"** → this decides which operator we
  use (`<` or `<=`). Easy to get wrong, evaluators test it.
- **"the two arguments must have the same type"** → one template parameter `T` used for
  both arguments.
- **"Templates must be defined in the header files"** → all the code goes in
  `whatever.hpp`. This is the one case where code in a header is allowed (the general
  rules say: "except for function templates").
- The example `main` calls `::swap`, `::min`, `::max` with **`::`** in front. That is a
  hidden requirement: our functions must live in the **global namespace**.

> ⚠️ Small thing in the subject: the code prints `"min( a, b ) = "` (with spaces) but the
> "Should output" shows `min(a, b) = 2` (no spaces). The program prints what the code
> says. Don't panic if the evaluator notices — the code is the reference.

---

## 3. Concepts We Need to Learn

### 3.1 What is a template?

A template is a **recipe** for a function (or class). It is not code yet.

```cpp
template <typename T>
T twice(T x) { return x * 2; }
```

- `template <typename T>` says: "in what follows, `T` is a placeholder for a type".
- `typename` and `class` mean exactly the same thing here (`template <class T>`).
- Nothing is compiled until somebody **uses** it.

### 3.2 Instantiation and type deduction

```cpp
twice(21);      // compiler sees an int    -> generates twice<int>
twice(1.5);     // compiler sees a double  -> generates twice<double>
twice<float>(2) // explicit: we choose T = float
```

When you call a function template, the compiler:
1. looks at the argument types,
2. **deduces** `T`,
3. **instantiates** (= writes for you) a real function with `T` replaced,
4. compiles it like normal code.

That is why `T` must be the same for both arguments:

```cpp
::max(3, 4.5);   // T = int from the first, T = double from the second -> ERROR
```

The compiler refuses: it can't decide. That is exactly the subject's rule
"the two arguments must have the same type", enforced for free by the compiler.

### 3.3 Why templates must be in the header

When the compiler compiles `main.cpp` and sees `::min(c, d)` with `std::string`, it must
generate `min<std::string>` **right now**, so it needs the **full body** of the template.
If the body was in a `whatever.cpp`, `main.cpp` would only see a declaration → the
compiler can't generate anything → linker error (`undefined reference`).

So: templates = definitions in the header. That's why the subject says it.

### 3.4 References (`T&`) and const references (`const T&`)

```cpp
void byValue(int x)      { x = 0; }   // works on a COPY, caller unchanged
void byRef(int& x)       { x = 0; }   // works on the ORIGINAL
void byConstRef(const int& x);        // the original, read-only, no copy
```

- `swap` must change the caller's variables → `T&`.
- `min`/`max` only read → `const T&`: no copy (a `std::string` or a big object
  would be copied twice otherwise), and it also accepts constants and temporaries
  (`::min(1, 2)` works; with a plain `T&` it would not compile, because a
  temporary can't bind to a non-const reference).

### 3.5 The `::` scope operator and why it matters here

`::name` means "the `name` in the **global** namespace". The standard library already
has `std::swap`, `std::min`, `std::max`. Without `::`:

```cpp
std::string c, d;
min(c, d);   // could ALSO find std::min, because the arguments are std:: types
```

That rule is called **argument-dependent lookup (ADL)**: when an argument's type comes
from namespace `std`, the compiler also searches in `std`. Both `::min` and `std::min`
match equally → **ambiguous call**, compile error. Writing `::min` removes the doubt.
This is also why our functions must not be inside a namespace.

---

## 4. Important C++98 Rules

- Compiles with `c++ -Wall -Wextra -Werror -std=c++98`.
- No `auto`, no `decltype`, no `constexpr`, no `std::move` — none needed.
- No `using namespace std;` (grade -42).
- Include guards on the header (`#ifndef WHATEVER_HPP`).
- `std::swap` from `<algorithm>` is forbidden anyway (no `<algorithm>` before Module 08)
  — and the whole point is to write our own.

---

## 5. Understanding the Design

There are no classes. Just three free functions in the global namespace:

```
whatever.hpp
 ├── template swap(T&, T&)              -> void
 ├── template min(const T&, const T&)   -> const T&
 └── template max(const T&, const T&)   -> const T&
main.cpp  -> the subject's tests + one extra test for "equal values"
```

What `T` must support:

| Function | Needs from T |
|---|---|
| `swap` | copy constructor (`T tmp = a;`) and `operator=` |
| `min` | `operator<` |
| `max` | `operator>` |

---

## 6. Step-by-Step Implementation

### Step 1 — The header skeleton

```cpp
#ifndef WHATEVER_HPP
#define WHATEVER_HPP

// templates go here

#endif
```

The guard prevents errors if the header is included twice in the same file.
No `#include` is needed: our templates don't use anything from the library.

### Step 2 — `swap`

```cpp
template <typename T>
void swap(T& a, T& b){
    T tmp = a;
    a = b;
    b = tmp;
}
```

Line by line:
- `template <typename T>` — `T` is whatever type the caller uses.
- `void swap(T& a, T& b)` — references, so we touch the caller's variables.
- `T tmp = a;` — save `a` in a temporary (copy constructor of `T`).
- `a = b;` — `a` now holds `b`'s value (assignment operator of `T`).
- `b = tmp;` — `b` gets the saved old `a`.

What if we removed `tmp` and did `a = b; b = a;`? Both end up equal to `b` — the old
`a` is lost. That's why a temporary is needed.

What if we took `T a, T b` (by value)? We would swap two copies, and the caller's
variables would not change. The test `a = 3, b = 2` would fail.

### Step 3 — `min`

```cpp
template <typename T>
const T& min(const T& a, const T& b){
    if (a < b)
        return a;
    return b;
}
```

- If `a` is **strictly** smaller → `a`.
- Otherwise (`a > b` **or** equal) → `b`. That gives "the second one if equal".
- If we had written `a <= b`, equal values would return `a` → wrong.

Why return `const T&` and not `T`? No copy, and the result refers to one of the
caller's own objects. We return `const` because the parameters are `const`: we can't
give back a modifiable reference to something we promised not to modify.

### Step 4 — `max`

```cpp
template <typename T>
const T& max(const T& a, const T& b){
    if (a > b)
        return a;
    return b;
}
```

Same reasoning: strictly greater → `a`, otherwise → `b`.

### Step 5 — `main.cpp`

The subject's main, a few other types (`double`, `char`), plus a test that proves the "equal → second" rule. With equal
values you can't see the difference by printing (5 and 5 look the same), so we compare
**addresses**: the reference returned must be the very object `y`.

```cpp
int first = 5;
int second = 5;
std::cout << "min returns second: " << (&::min(first, second) == &second ? "yes" : "no") << std::endl;
std::cout << "max returns second: " << (&::max(first, second) == &second ? "yes" : "no") << std::endl;
```

This only works because we return a reference. If `min` returned `T` (a copy), you
couldn't take the address of the result like that.

---

## 7. Code Explanation — the important details

| Detail | Why |
|---|---|
| `template <typename T>` before **each** function | a template declaration covers only the one function after it |
| `T&` in `swap` | modify the caller's variables |
| `const T&` in `min`/`max` | no copy, works with constants and temporaries |
| `<` strictly / `>` strictly | equal values fall to `return b;` = the second |
| code in `.hpp` | the compiler needs the body to instantiate |
| no namespace | the subject calls them with `::` |

---

## 8. Program Execution — what happens

1. The compiler reads `main.cpp`, includes `whatever.hpp` (only recipes so far).
2. It sees `::swap(a, b)` with two `int` → generates `swap<int>`.
3. `::min(a, b)` → generates `min<int>`, `::max(a, b)` → `max<int>`.
4. Then `std::string` versions: `swap<std::string>`, `min<std::string>`, `max<std::string>`.
   For strings, `<` compares **alphabetically** (character by character):
   `"chaine1" < "chaine2"` because `'1' < '2'`.
5. At run time it's just normal functions — templates cost nothing at run time.

Output:

```
----- Subject test -----
a = 3, b = 2
min( a, b ) = 2
max( a, b ) = 3
c = chaine2, d = chaine1
min( c, d ) = chaine1
max( c, d ) = chaine2

----- Other types -----
min( x, y ) = 2.4
max( x, y ) = 4.2
c1 = z, c2 = a

----- Equal values return the second one -----
min returns second: yes
max returns second: yes
```

---

## 9. Testing

| Test | Expected | Why |
|---|---|---|
| subject main (int, string) | output above | the mandatory behaviour |
| equal values, compare addresses | `yes` / `yes` | proves "returns the second one" |
| `::min(1.5, 2.5)` | `1.5` | works with another type |
| `::min('a', 'b')` | `a` | chars compare by ASCII |
| `::max(3, 4.5)` | **compile error** | different types → deduction fails |
| a struct without `operator<` in `::min` | **compile error** | T must support comparison |
| `::swap(x, x)` | `x` unchanged | swapping with itself is safe |
| `::min(1, 2)` (literals) | `1` | only works because of `const T&` |

A compile error *is* the expected result for some tests: the template refuses types
that don't meet the requirements. You can show this to the evaluator by adding
the line to `main.cpp` and running `make`.

---

## 10. Common Mistakes

- **Using `<=` / `>=`** → equal values return the first argument. Wrong.
- **`swap(T a, T b)`** by value → nothing changes for the caller.
- **Putting the templates in a `.cpp`** → `undefined reference` at link time.
- **Putting them inside a namespace or a class** → `::swap` doesn't find them.
- **Calling without `::`** with `std::string` → ambiguous with `std::min` (ADL).
- **Including `<algorithm>`** → forbidden before Module 08.
- **Dangling reference**: `const int& r = ::min(1, 2);` → `1` and `2` are temporaries that
  die at the end of the line; `r` then refers to nothing. Use the result directly or copy it
  (`int r = ::min(1, 2);`). Not a bug in our code, but a good thing to know.

---

## 11. Evaluation Preparation

**Q: What is a template? Is it a function?**
A recipe the compiler uses to generate functions. `min` alone is not a function;
`min<int>` is, once the compiler instantiates it.

**Q: When is the code generated — compile time or run time?**
Compile time. At run time there is no difference with hand-written functions.

**Q: Why is the code in the header?**
To instantiate `min<std::string>` while compiling `main.cpp`, the compiler needs the full
body. A `.cpp` would only be compiled on its own, with no idea which types `main` needs.

**Q: Why `::` before the calls?**
It means global namespace. Without it, for `std::string` arguments the compiler also
looks in `std` (ADL) and finds `std::min` → ambiguous.

**Q: Why does `min` return a reference?**
No copy, and it returns one of the actual arguments (which is how we can prove "the second
one" is returned). `const` because the parameters are `const`.

**Q: What if both values are equal?**
`a < b` is false → `return b`. The second one, as asked.

**Q: What does `T` need to work with `swap`? with `min`?**
`swap`: copy constructor + `operator=`. `min`: `operator<`. `max`: `operator>`.

**Q: What happens with `::max(3, 4.5)`?**
Compile error: `T` would be `int` and `double` at the same time. You could force it with
`::max<double>(3, 4.5)` (then 3 is converted to 3.0).

**Q: `typename` vs `class` in `template <...>`?**
Same meaning there.

---

## 12. Final Knowledge Checklist

- [ ] I can explain what instantiation is and when it happens.
- [ ] I know why templates live in headers.
- [ ] I know why `swap` takes `T&` and `min`/`max` take `const T&`.
- [ ] I can explain why `<` (not `<=`) gives "the second one if equal".
- [ ] I know what `::` does and why it's needed with `std::string`.
- [ ] I can list what operations a type needs to be used with each function.
- [ ] I could rewrite `whatever.hpp` from memory in two minutes.
