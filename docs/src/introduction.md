# How this project works

This book explains the **Enter the Matrix** project: a small linear algebra
library written in C++. Start here, then read the exercises in order, since
each one builds on the previous ones.

## The big idea

Linear algebra is the math of **vectors** and **matrices**:

| Word | What it is | Example |
|------|------------|---------|
| scalar | a single number | `2.5` |
| vector | a list of numbers (a point or arrow in space) | `[4, 2]` |
| matrix | a grid of numbers (a transformation of space) | `[[2, 0], [0, 2]]` |

Exercises 00-06 are about vectors, exercises 07-13 are about matrices.

## Running it

```sh
nix develop          # enter a shell with all tools installed
make                 # compile, creates ./matrix
./matrix ex03        # show exercise 03 with the subject's examples
python3 test.py --ex ex03   # check exercise 03 against numpy
```

Inputs are printed in orange and results in green.

## The code in 4 files

| File | Contents |
|------|----------|
| `inc/Vector.hpp` | the `Vector<T>` class and every vector exercise (00-06) |
| `inc/Matrix.hpp` | the `Matrix<T>` class and every matrix exercise (07-13) |
| `inc/ft_cmath.hpp` | `lerp` (ex02) and `ft_abs` (our own `abs`) |
| `src/main.cpp` | one `runExNN()` function per exercise; `main` picks one by name |

### Vector

A `Vector<T>` just wraps a `std::vector<T>`:

```cpp
Vector<float> u({1., 2., 3.});
u[0];        // 1, read one coordinate
u.size();    // 3
```

### Matrix

A `Matrix<T>` stores all its numbers in **one flat list**, row after row, and
remembers its number of rows and columns:

```cpp
Matrix<float> m = {{1, 2},
                   {3, 4}};   // stored as [1, 2, 3, 4], rows = 2, cols = 2
m(1, 0);     // 3  -> row 1, column 0 (counting from 0)
```

Under the hood, `m(row, col)` reads `data[row * cols + col]`.

### Templates

`T` is the number type. Everything is written as a template (`Vector<T>`,
`Matrix<T>`) so it is not tied to `float`: the same code could work with
another number type, such as complex numbers.

### Operators

Basic math uses normal C++ operators, so code reads like the formulas:

```cpp
u + v;      // ex00 add
u - v;      // ex00 subtract
u * 2.f;    // ex00 scale
m * u;      // ex07 matrix x vector
m * m;      // ex07 matrix x matrix
```

Everything else is a named function: `u.dot(v)`, `u.norm()`, `m.transpose()`,
`m.determinant()`, `m.inverse()`, `m.rank()`...

## Rules from the subject

- **No math library** unless the exercise allows it. That's why we wrote our
  own `ft_abs` instead of `std::abs`. The usual allowed function is `std::fma`
  (fused multiply-add: `a * b + c` in one step, slightly more precise).
- **Complexity limits**: each exercise has a maximum speed, like $O(n)$ or
  $O(n^3)$. The README lists the limit for each exercise.
- **Undefined behaviour**: when an input makes no sense (vectors of different
  sizes, a non-square matrix for the determinant...), the subject lets us do
  anything. We throw an exception with a clear message.
