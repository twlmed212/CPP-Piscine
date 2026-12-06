# ex00 — Conversion of scalar types (`static_cast`)

## What the exercise asks
Write a class `ScalarConverter` with **one static method** `convert(std::string)`.
It takes a C++ literal as a string (`'a'`, `42`, `4.2f`, `4.2`, `nan`, `-inff`...),
**detects its type**, converts it to that real type, then **explicitly** converts
it to the other three types (char, int, float, double) and prints them.

## The cast used: `static_cast`
```cpp
static_cast<int>(res)
static_cast<char>(res)
static_cast<float>(res)
static_cast<double>(str[0])
```
**Why static_cast?**
- It converts between related *value* types (numbers ↔ numbers, char ↔ int...).
- It is checked **at compile time**: the compiler refuses nonsense like
  `static_cast<int*>(someDouble)`.
- It has **no runtime cost** and no runtime check.
- It makes the conversion *visible* and *intentional* (the subject says "convert it
  **explicitly**"). An implicit conversion `int i = d;` works too, but hides what
  you're doing and may give warnings.

If the evaluator asks "why not a C-style cast `(int)res`?": a C-style cast will
silently try `static_cast`, then `const_cast`, then `reinterpret_cast` — it can do
dangerous things without telling you. The C++ casts each do **one** job, so the
intent is clear and mistakes are caught.

## Why the class is not instantiable
The class stores nothing, it's just a "toolbox". So:
- `convert` is `static` → called as `ScalarConverter::convert(argv[1])`, no object needed.
- The constructor, copy constructor, `operator=` and destructor are **private**
  → nobody can write `ScalarConverter s;` (compile error).
- We still write them (Orthodox Canonical Form), just private.

## How the program works (step by step)
1. **Pseudo-literals first**: `nan nanf +inf +inff -inf -inff` are handled
   separately → char and int are "impossible", float/double are printed as is.
2. **Detect the type** with small helper functions:
   - `is_char`: length 1, printable, and **not a digit** (so `"5"` is an int, not a char).
   - `is_int`: optional `+`/`-`, then only digits.
   - `is_double`: has a `.`, digits before and after.
   - `is_float`: same as double but ends with `f`.
   - anything else → everything "impossible".
3. **Convert to real type**: char → take `str[0]`; numbers → `std::strtod`.
   Everything is stored in a `double` because double can hold every value
   of char, int and float.
4. **Print each type**, checking limits before casting:
   - char: impossible if `nan` or outside 0..127; "Non displayable" if `!isprint`.
   - int: impossible if `nan` or `> INT_MAX` / `< INT_MIN`.
   - float: impossible if outside `±FLT_MAX`.
   - double: always printable.

## Important concepts to know for the evaluation

### Overflow / why we check before casting
Casting a double that is out of range of `int` (e.g. `static_cast<int>(1e20)`) is
**undefined behavior**. That's why we compare with `INT_MAX` / `INT_MIN`
(from `<climits>`) *before* casting.

### NaN trick
`res != res` is `true` only when `res` is NaN. NaN is never equal to anything,
even itself. (You could also use `std::isnan` but it's C++11 in `<cmath>` on
some compilers.)

### Printing `.0`
`std::cout << 42.0` prints `42`, not `42.0`. So when the number has no fractional
part (`v == floor(v)`) we add `".0"` by hand. For big numbers cout switches
to scientific notation (`2.14748e+09`) so we don't add `.0` there.

### float vs double precision
`4.2f` is stored as `4.19999980926513671875` — floats have ~7 significant digits,
doubles ~15. That's why we cast the float input with `static_cast<float>` first:
the value must be exactly what a real float would hold.

### Headers used
| header | for |
|---|---|
| `<cstdlib>` | `std::strtod` |
| `<climits>` | `INT_MAX`, `INT_MIN` |
| `<cfloat>` | `FLT_MAX` |
| `<cmath>` | `std::floor`, `std::fabs` |
| `<cctype>` | `std::isprint`, `std::isdigit` |

### Why `static_cast<unsigned char>` before `isdigit`/`isprint`?
These functions take an `int` that must be in `unsigned char` range or `EOF`.
A negative `char` (like accented chars) would be undefined behavior.

## Test it
```
./convert 0        -> Non displayable / 0 / 0.0f / 0.0
./convert nan      -> impossible / impossible / nanf / nan
./convert 42.0f    -> '*' / 42 / 42.0f / 42.0
./convert a        -> 'a' / 97 / 97.0f / 97.0
./convert -42      -> impossible / -42 / -42.0f / -42.0
./convert 2147483648 -> int impossible
./convert hello    -> all impossible
```

## Possible evaluation questions
- *Which cast did you use and why?* → `static_cast`, conversion between scalar
  types, checked at compile time.
- *Why static method?* → no state, no object needed.
- *How do you prevent instantiation?* → private constructors.
- *What happens with `./convert 300` for char?* → out of 0..127 → impossible.
- *Why store in a double?* → it can represent all values of the other three types.
