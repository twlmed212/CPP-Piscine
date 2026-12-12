# ex02 — Array

## 1. Exercise Overview — What are we building?

A **class template** `Array<T>`: a small dynamic array that

- knows its own size (`size()`),
- allocates its memory with `new[]` and frees it itself,
- can be copied safely (each copy has its **own** memory),
- checks every access: `arr[i]` with a bad index **throws an exception** instead of
  reading random memory.

```cpp
Array<int> a(5);       // 5 ints, all 0
a[2] = 42;
Array<int> b(a);       // independent copy
b[2] = 0;              // a[2] is still 42
a[10] = 1;             // throws
```

It's a mini `std::vector` — and writing it shows you what containers do behind the
scenes before you're allowed to use them in Module 08.

Files: `Makefile`, `main.cpp`, `Array.hpp`, `Array.tpp` (optional, we use it).

---

## 2. Understanding the Subject — What exactly is required?

| Requirement | What it means for the code |
|---|---|
| Construction with no parameter → empty array | `Array()` : size 0, **no allocation** |
| Construction with `unsigned int n` → n elements initialized by default | `Array(unsigned int n)` with `new T[n]()` |
| Tip: compile `int * a = new int();` then display `*a` | shows that `()` initializes (prints `0`) |
| Copy constructor + assignment: modifying one musn't affect the other | **deep copy** |
| MUST use `new[]` | no `malloc`, no `std::vector` |
| Preventive allocation forbidden | don't allocate "a bit more in advance"; allocate exactly `n` |
| Never access non-allocated memory | check every index |
| `operator[]` | access elements |
| out of bounds → throw a `std::exception` | our exception class inherits from `std::exception` |
| `size()` takes no parameter, must not modify the instance | `unsigned int size() const;` |
| main.cpp with tests | our own tests |

General rules that apply here:
- **Orthodox Canonical Form**: default constructor, copy constructor, assignment
  operator, destructor.
- No leaks: every `new[]` has its `delete[]`.
- No function bodies in headers *except templates* → a class template's member
  functions **are** templates, so they can (must) be visible from the header.
  `Array.tpp` is the file the subject allows for that.

---

## 3. Concepts We Need to Learn

### 3.1 Class templates

Same idea as function templates (ex00), for a whole class:

```cpp
template <typename T>
class Box {
    T value;
public:
    T get() const { return value; }
};

Box<int> bi;          // the compiler generates a class Box<int>
Box<std::string> bs;  // and another class Box<std::string>
```

Differences with function templates:
- `T` is **never deduced** from a constructor in C++98: you always write `Array<int>`.
- `Array<int>` and `Array<double>` are two **completely different classes**.
- Each member function defined outside the class is itself a template:

```cpp
template <typename T>
unsigned int Array<T>::size() const { return _size; }
```

Read it as: "for any `T`, here is the `size` function of the class `Array<T>`".

Inside the class body, `Array` alone means `Array<T>` (that's why we can write
`Array(const Array& other);` without `<T>`).

### 3.2 Why a `.tpp` file?

Same reason as ex00: the compiler needs the bodies when it instantiates `Array<int>` in
`main.cpp`. So the bodies must be reachable from the header. Two choices:
- everything inside `Array.hpp` (works, but long and messy),
- declarations in `Array.hpp`, bodies in `Array.tpp`, and `Array.hpp` does
  `#include "Array.tpp"` **at the end**.

The `.tpp` is **not compiled on its own** (it's not in `SRC` in the Makefile) — it's just
pasted into the header. It is in `HEADERS` so `make` recompiles when you edit it.

### 3.3 Dynamic memory: `new[]` / `delete[]`

```cpp
int* p = new int[5];   // 5 ints on the heap, values = garbage
int* q = new int[5](); // 5 ints, all set to 0
delete[] p;            // free an array -> delete[], never delete
delete[] q;
```

- `new T[n]` creates `n` objects. For class types (`std::string`) the default constructor
  is called; for built-in types (`int`, `float`) the values are **uninitialized garbage**.
- `new T[n]()` — the `()` asks for **value-initialization of every element** (each one gets its default value): built-in
  types become `0` (`0.0`, `false`...), class types still use their default constructor.
  This is the subject's tip: `new int()` → `*a` prints `0`.
- Memory from `new[]` must be freed with `delete[]`. Using `delete` (no brackets) is
  undefined behaviour.
- `delete[] NULL;` is legal and does nothing — useful for the empty array.

### 3.4 Shallow copy vs deep copy (the heart of the exercise)

If we don't write a copy constructor, the compiler generates one that copies each member:

```
a: _data = 0x1000, _size = 3
b(a):  _data = 0x1000, _size = 3     <- SAME address!
```

That's a **shallow copy**. Problems:
1. `b[0] = 5` also changes `a[0]` → violates the subject.
2. When `a` and `b` die, both destructors do `delete[] 0x1000` → **double free → crash**.

A **deep copy** allocates new memory and copies the **values**:

```
a: _data = 0x1000 -> [1][2][3]
b: _data = 0x2000 -> [1][2][3]       <- own memory
```

This is why the Orthodox Canonical Form matters as soon as a class owns memory.

### 3.5 Copy constructor vs assignment operator

```cpp
Array<int> b(a);   // copy constructor (b is being created)
Array<int> c = a;  // ALSO copy constructor (creation), not operator=!
c = a;             // assignment operator (c already exists)
```

- The copy constructor builds a **new** object: nothing to free before.
- The assignment operator works on an **existing** object: it already owns memory, which
  must be freed — and must survive `a = a;` (self-assignment).

### 3.6 Exceptions

```cpp
throw SomeException();     // stop here, jump to the nearest matching catch

try {
    risky();
} catch (const std::exception& e) {
    std::cout << e.what() << std::endl;
}
```

The subject wants a `std::exception` to be thrown. We make our own class **derived from
`std::exception`** and override `what()`, so the message is clear, and any
`catch (const std::exception&)` catches it.

`what()` must have exactly this signature in C++98:

```cpp
const char* what() const throw();
```

`throw()` (empty) is a C++98 exception specification: "this function throws nothing".
It must match `std::exception::what`, otherwise it doesn't compile.

### 3.7 Two `operator[]`: const and non-const

```cpp
T&       operator[](unsigned int index);        // for normal arrays: read + write
const T& operator[](unsigned int index) const;  // for const arrays: read only
```

- On a non-const `Array`, `a[0] = 5` uses the first one (returns a modifiable reference).
- On a `const Array` (or a `const Array&` parameter), only `const` member functions can
  be called → without the second version, `constArr[0]` would not compile.
- They return **references** so that `a[0] = 5` modifies the real element, not a copy.

### 3.8 `const` member functions

```cpp
unsigned int size() const;
```

The `const` after the parentheses = "this function doesn't modify the object". That's
the subject's "must not modify the current instance", and it lets you call `size()` on
a const array.

---

## 4. Important C++98 Rules

- `NULL`, not `nullptr`. We include `<cstddef>` for it (headers must be independent).
- `throw()` exception specification on `what()` (in C++11 it would be `noexcept`).
- No `std::vector`, no `<algorithm>` (`std::copy` forbidden) → we copy with a loop.
- No `malloc`/`free` → grade 0. The subject also says **MUST** use `new[]`.
- Orthodox Canonical Form required.
- `std::exception` comes from `<exception>`.

---

## 5. Understanding the Design

```cpp
template <typename T>
class Array {
    private:
        T*              _data;   // address of the first element on the heap (or NULL)
        unsigned int    _size;   // number of elements

    public:
        Array();                              // OCF: empty
        Array(unsigned int n);                // n default-initialized elements
        Array(const Array& other);            // OCF: deep copy
        Array& operator=(const Array& other); // OCF: deep copy on existing object
        ~Array();                             // OCF: free memory

        T& operator[](unsigned int index);
        const T& operator[](unsigned int index) const;
        unsigned int size() const;

        class OutOfBoundsException : public std::exception {
            public:
                const char* what() const throw();
        };
};
```

Why each member exists:

| Member | Why |
|---|---|
| `_data` | the elements must live on the heap: their number is only known at run time |
| `_size` | a pointer doesn't know how many elements it points to; we need it for `size()` and bounds checks |
| private | nobody outside can break the link between `_data` and `_size` |
| nested exception class | it belongs to `Array`; caught as `std::exception` anyway |

Invariant (always true between two calls): **`_data` points to exactly `_size`
elements, or is `NULL` when `_size == 0`.** Every function keeps this true.

---

## 6. Step-by-Step Implementation

### Step 1 — `Array.hpp`: the declaration

The class above, inside include guards, with `<exception>` and `<cstddef>`, and at the
very end, before `#endif`:

```cpp
# include "Array.tpp"
```

At the end because the bodies refer to the class, which must be declared first.

### Step 2 — Default constructor

```cpp
template <typename T>
Array<T>::Array(): _data(NULL), _size(0){
}
```

- Empty array: no memory, size 0.
- `NULL` so the destructor's `delete[]` is safe.
- We don't allocate anything "just in case" (preventive allocation is forbidden).

### Step 3 — Constructor with `n`

```cpp
template <typename T>
Array<T>::Array(unsigned int n): _data(NULL), _size(n){
    if (n > 0)
        _data = new T[n]();
}
```

- `new T[n]()` → exactly `n` elements, initialized by default (ints = 0).
- `n == 0` → we keep `NULL`. (`new T[0]` is legal too, but there's nothing to allocate.)
- If `new` fails it throws `std::bad_alloc` — nothing to handle here.

### Step 4 — Copy constructor (deep copy)

```cpp
template <typename T>
Array<T>::Array(const Array& other): _data(NULL), _size(other._size){
    if (_size > 0){
        _data = new T[_size];
        for (unsigned int i = 0; i < _size; i++)
            _data[i] = other._data[i];
    }
}
```

- `const Array&` — by reference, because passing by value would itself need a copy, so the
  copy constructor would call itself forever (the compiler refuses it). `const` because we
  only read `other`.
- New memory of the same size, then copy **element by element** with `T`'s own
  `operator=` (for `std::string` that copies the text correctly; `memcpy` would not).
- We can read `other._data` even though it's private: access rules are per **class**,
  not per object.
- No `()` after `new T[_size]` here: every element is overwritten right after.

### Step 5 — Assignment operator

```cpp
template <typename T>
Array<T>& Array<T>::operator=(const Array& other){
    if (this != &other){
        T* tmp = NULL;
        if (other._size > 0){
            tmp = new T[other._size];
            for (unsigned int i = 0; i < other._size; i++)
                tmp[i] = other._data[i];
        }
        delete[] _data;
        _data = tmp;
        _size = other._size;
    }
    return *this;
}
```

- `if (this != &other)` — `a = a;` would otherwise free `a`'s memory and then copy from
  freed memory.
- We build the copy in `tmp` **before** freeing the old data. If `new` throws (no memory),
  our object still has its old, valid data. (If we freed first and `new` failed, `_data`
  would point to freed memory → crash in the destructor.)
- `delete[] _data;` — free what we owned before (or nothing if `NULL`).
- `return *this;` returning `Array&` — allows chaining `a = b = c;`.

### Step 6 — Destructor

```cpp
template <typename T>
Array<T>::~Array(){
    delete[] _data;
}
```

`delete[]` with brackets because it was allocated with `new[]`. Safe on `NULL`.

### Step 7 — `operator[]`

```cpp
template <typename T>
T& Array<T>::operator[](unsigned int index){
    if (index >= _size)
        throw OutOfBoundsException();
    return _data[index];
}
```

- Valid indexes are `0` to `_size - 1` → `index >= _size` is out of bounds.
- No need to check `index < 0`: it's `unsigned`. If someone writes `arr[-1]`, `-1` is
  converted to `4294967295`, which is `>= _size` → exception. 
- The `const` version is identical but returns `const T&` and is marked `const`.

### Step 8 — `size()` and the exception

```cpp
template <typename T>
unsigned int Array<T>::size() const{
    return _size;
}

template <typename T>
const char* Array<T>::OutOfBoundsException::what() const throw(){
    return "Index out of bounds";
}
```

The exception is nested in a template, so its `what()` is also written with
`template <typename T>` and `Array<T>::`.

### Step 9 — The Makefile

```make
SRC = main.cpp
HEADERS = Array.hpp Array.tpp
```

Only `main.cpp` is compiled. Templates don't produce object files on their own; the
code is generated inside `main.o` when `main.cpp` uses `Array<int>`, `Array<std::string>`.

---

## 7. Code Explanation — the important details

| Detail | Why |
|---|---|
| `new T[n]()` | default initialization: ints start at 0, like the subject's tip |
| `_data(NULL)` in every constructor | the destructor is always safe |
| deep copy loop | each array owns its own memory |
| `tmp` then `delete[]` in `operator=` | the object stays valid if `new` throws |
| `this != &other` | self-assignment safe |
| `delete[]` (not `delete`) | memory from `new[]` |
| `unsigned int index` | negative index wraps to a huge number → caught by `>= _size` |
| two `operator[]` | write access on normal arrays, read access on const arrays |
| `size() const` | doesn't modify; callable on const arrays |
| exception derives from `std::exception` | the subject requires a `std::exception` |

---

## 8. Program Execution — what happens

`main.cpp` runs these sections:

1. **Empty array** — `Array<int> empty;` → size 0, `empty[0]` throws → caught.
2. **Default init** — `Array<int> zeros(5);` → prints `0 0 0 0 0` (thanks to `()`).
3. **Deep copy** — `a` = {"one","two","three"}; `b(a)` copy constructor; `c = a`
   assignment. Then we modify `a[0]` and `b[1]`: each change is visible only in its own
   array, `c` is untouched.
4. **Const access** — `const Array<std::string> constArr(a);` uses the const
   `operator[]` and `size()`.
5. **Out of bounds** — `constArr[3]` (size 3) and `zeros[-1]` both throw.
6. **Big random test** (the classic 42 test) — 750 random ints stored in an `Array` and in
   a plain `new int[]` "mirror"; inside a `{ }` block we make two copies, which are
   destroyed at the `}`. If the copies shared memory with `numbers`, the destructors would
   free it and the comparison after would fail (or crash). Values match → deep copy works.
7. End of `main`: every `Array` destructor runs, `mirror` is freed by `delete[]`.

Output:

```
----- Empty array -----
size: 0
Exception: Index out of bounds

----- Default init -----
0 0 0 0 0 

----- Deep copy -----
a: changed, two, three
b: one, changed too, three
c: one, two, three

----- Const array -----
constArr[2]: three, size: 3

----- Out of bounds -----
Exception: Index out of bounds
Exception: Index out of bounds

----- Big random test -----
values match
```

Check for leaks and memory errors:

```sh
valgrind --leak-check=full ./array
```

Expected: `All heap blocks were freed -- no leaks are possible` and 0 errors.
(On macOS: `leaks -atExit -- ./array`.)

---

## 9. Testing

| Test | Expected | Why |
|---|---|---|
| `Array<int> a;` → `a.size()` | `0` | empty array, no allocation |
| `a[0]` on empty | exception | no memory must ever be accessed |
| `Array<int> a(5)` → print | `0 0 0 0 0` | default init with `()` |
| `Array<std::string> s(3)` | 3 empty strings | class type default constructor |
| copy then modify original | copy unchanged | deep copy (copy constructor) |
| assign then modify copy | original unchanged | deep copy (`operator=`) |
| `a = a;` | nothing breaks | self-assignment check |
| `a = empty;` | `a.size()` becomes 0 | assigning a smaller (empty) array |
| `arr[arr.size()]` | exception | last valid index is `size() - 1` |
| `arr[-1]` | exception | unsigned wrap-around |
| `const Array<int> c(3); c[0]` | compiles, reads | const `operator[]` |
| `c[0] = 1` on const array | **compile error** | const returns `const T&` |
| copies in a block, then use original | values intact | no double free |
| valgrind | 0 leaks, 0 errors | every `new[]` has its `delete[]` |

A test without `new int()` to understand the tip:

```cpp
int* a = new int;    // value = whatever was in memory
int* b = new int();  // value = 0
std::cout << *b << std::endl;  // 0
delete a; delete b;
```

---

## 10. Common Mistakes

- **No copy constructor / `operator=`** → shallow copy → shared memory + double free.
- **`delete` instead of `delete[]`** → undefined behaviour.
- **Freeing before copying in `operator=` without self-check** → `a = a` reads freed memory.
- **Forgetting `_data(NULL)`** in the default constructor → `delete[]` on a garbage pointer.
- **`index > _size`** instead of `>=` → `arr[size]` is read out of bounds.
- **`new T[n]` without `()`** → ints are garbage, not "initialized by default".
- **Allocating extra space "for later"** → preventive allocation, forbidden.
- **Only one `operator[]`** → can't read a `const Array`.
- **`size()` without `const`** → violates "must not modify the instance" and breaks on const arrays.
- **Putting `Array.tpp` in `SRC`** → compiled alone it means nothing (and the guard hides it).
- **`what()` with a different signature** → doesn't override / doesn't compile.
- **Copying with `memcpy`** → wrong for `std::string` and any class that owns memory.

---

## 11. Evaluation Preparation

**Q: What is the difference between a class template and a class?**
A class template is a recipe; `Array<int>` is the class the compiler generates from it.
`Array<int>` and `Array<float>` are unrelated types.

**Q: Why is the implementation in a `.tpp` and not a `.cpp`?**
The compiler needs the bodies when it instantiates `Array<int>` in `main.cpp`. A `.cpp`
compiled separately can't know which `T` will be used. The `.tpp` is included at the end of
the header, so it's visible everywhere the header is.

**Q: Why `new T[n]()` with parentheses?**
Default initialization: built-in types become 0. Without `()`, ints contain garbage.
That's the subject's `new int()` tip.

**Q: Show me that the copy is deep.**
Copy, change one element in the original, print both. Explain the shallow copy problem
(same pointer, double free).

**Q: What's the difference between `Array<int> b = a;` and `b = a;`?**
The first creates `b` → copy constructor. The second, `b` already exists → `operator=`.

**Q: Why the check `this != &other`?**
`a = a;` would free its own memory before copying from it.

**Q: Why build `tmp` before `delete[]` in `operator=`?**
If `new` throws, the object keeps its old valid data instead of a freed pointer.

**Q: Why two `operator[]`?**
A const object can only call const member functions. The const one returns `const T&`
so you can read but not write.

**Q: Why don't you check for negative indexes?**
The parameter is `unsigned int`: `-1` becomes 4294967295, which is `>= _size`, so the
same check catches it.

**Q: What does `throw()` after `what()` mean?**
C++98 exception specification: `what()` promises not to throw. It must match
`std::exception::what()`.

**Q: What does `T` need for `Array<T>` to work?**
A default constructor (`new T[n]`) and an assignment operator (copies). A type without a
default constructor → compile error.

**Q: Why is `_size` needed? Can't you compute it?**
No. A pointer from `new[]` doesn't tell you how many elements it has.

**Q: Where does the program allocate and free memory?**
Allocate: constructor with `n`, copy constructor, `operator=`. Free: `operator=` (old data)
and the destructor.

---

## 12. Final Knowledge Checklist

- [ ] I can explain class template instantiation and why `<int>` is always written.
- [ ] I know why the `.tpp` is included at the end of the `.hpp` and not compiled.
- [ ] I can explain `new T[n]` vs `new T[n]()`.
- [ ] I can draw shallow vs deep copy and explain the double free.
- [ ] I know when the copy constructor vs `operator=` is called.
- [ ] I can explain the self-assignment check and the `tmp` order.
- [ ] I know why there are two `operator[]` and why `size()` is `const`.
- [ ] I know why negative indexes are caught.
- [ ] I can run valgrind and read its result.
- [ ] I could rewrite `Array.hpp` / `Array.tpp` from memory.
