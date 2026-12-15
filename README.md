# matrix

A small, generic linear algebra library in C++20, written for the 42 project
**Enter the Matrix**. Everything is header-only templates (`Vector<T>`,
`Matrix<T>`), so it works for `float` today and can be reused with a custom
complex type for the bonus.

## Quick start

### 1. Get the tools

With Nix (recommended):

```sh
git add flake.nix flake.lock   # flakes only see files tracked by git
nix develop                     # clang, gcc, make, clangd, bear, gdb, python+numpy, mdbook
```

`nix-shell` (using `shell.nix`) works too. Without Nix you need a C++20
compiler (`clang++` or `g++` with `<format>` support), `make`, and Python 3 with
`numpy` for the tests.

### 2. Build

```sh
make        # builds ./matrix
make re     # clean rebuild
make clean  # removes the binary
```

### 3. Run an exercise

```sh
./matrix ex00   # prints the subject's examples for exercise 00
./matrix ex07   # ...and so on, up to ex13
```

Each exercise prints its inputs (orange) and results (green) using the
examples from the subject, so you can compare them side by side with the PDF.

### 4. Run the tests

`test.py` feeds fixed test cases to `./matrix <ex> --test` and compares the
output against numpy.

```sh
python3 test.py --ex ex00 ex01 ex02 ex03 ex04 ex05 ex06 ex07 ex08 ex09 ex10 ex11 ex12 ex13
python3 test.py --ex ex07 -v    # one exercise, showing values
```

With no `--ex` argument only `ex00` runs.

### 5. Read the notes

```sh
mdbook serve docs --open
```

## Project layout

| Path              | What it contains                                            |
| ----------------- | ----------------------------------------------------------- |
| `inc/Vector.hpp`  | `Vector<T>`: add/sub/scale, linear combination, dot, norms, cosine, cross product |
| `inc/Matrix.hpp`  | `Matrix<T>`: add/sub/scale, mat×vec, mat×mat, trace, transpose, row echelon, determinant, inverse, rank |
| `inc/ft_cmath.hpp`| `lerp` and `ft_abs` (own `abs`, since the std one isn't allowed) |
| `src/main.cpp`    | One demo per exercise, selected by `./matrix exNN`          |
| `test.py`         | numpy-based checks for every exercise                       |
| `docs/`           | mdbook notes explaining the math                            |

Matrices are stored row-major: `Matrix<float> m = {{1, 2}, {3, 4}};` has rows
`[1, 2]` and `[3, 4]`, matching how the subject's examples are computed.

## Exercises

The only math functions used are the ones each exercise allows (mostly
`std::fma`). Everything else, including `abs`, is written by hand.

| Ex | Topic | What it does | Where | Complexity |
| -- | ----- | ------------ | ----- | ---------- |
| 00 | Add, subtract, scale | Element-wise `u + v`, `u - v`, and `a · u` for vectors and matrices of the same shape. | `operator+ - *` (and `+= -= *=`) | O(n) |
| 01 | Linear combination | `λ₁u₁ + … + λₖuₖ`: scale each vector by its coefficient and sum them, accumulated with `fma`. | `Vector::linear_combination` | O(n) |
| 02 | Linear interpolation | `u + t(v − u)`: slides from `u` (t = 0) to `v` (t = 1). Works for scalars, vectors and matrices. | `lerp` | O(n) |
| 03 | Dot product | `Σ uᵢvᵢ`, which measures how much two vectors point the same way. | `Vector::dot` | O(n) |
| 04 | Norms | Length of a vector: 1-norm `Σ|vᵢ|` (taxicab), 2-norm `√Σvᵢ²` (Euclidean), ∞-norm `max|vᵢ|`. | `norm_1`, `norm`, `norm_inf` | O(n) |
| 05 | Cosine | `cos(u, v) = u·v / (‖u‖‖v‖)`, reusing ex03 and ex04. 1 = same direction, 0 = perpendicular, −1 = opposite. | `Vector::angle_cos` | O(n) |
| 06 | Cross product | 3D only: a vector perpendicular to both `u` and `v`, whose length is the area of the parallelogram they span. | `Vector::cross_product` | O(1) |
| 07 | Linear map / matrix multiplication | `A·u` (each output is a row of A dotted with u) and `A·B` (row i of A dotted with column j of B). | `Matrix * Vector`, `Matrix * Matrix` | O(nm), O(nmp) |
| 08 | Trace | Sum of the diagonal of a square matrix. | `Matrix::trace` | O(n) |
| 09 | Transpose | Swap rows and columns: `Bᵢⱼ = Aⱼᵢ`. | `Matrix::transpose` | O(nm) |
| 10 | Row echelon form | Reduced row echelon form by Gauss-Jordan elimination with partial pivoting: each pivot is 1 and is the only non-zero in its column. | `Matrix::row_echelon` | O(n³) |
| 11 | Determinant | Gaussian elimination to an upper-triangular matrix; det = product of pivots, sign flipped once per row swap. It is the factor by which the matrix scales areas/volumes; 0 means the matrix squashes space and has no inverse. | `Matrix::determinant` | O(n³) |
| 12 | Inverse | Gauss-Jordan on the augmented matrix `[A \| I]`: reducing `A` to `I` turns `I` into `A⁻¹`. Throws `std::domain_error` if `A` is singular (det = 0). | `Matrix::inverse` | O(n³) |
| 13 | Rank | Number of non-zero rows in the row echelon form = number of linearly independent columns = dimension of the image (what the matrix can "reach"). | `Matrix::rank` | O(n³) |
| 14 | Projection matrix (bonus) | *Not done yet.* | | |
| 15 | Complex numbers (bonus) | *Not done yet.* | | |

## Usage example

```cpp
#include "Matrix.hpp"

Vector<float> u({1., 2., 3.});
Vector<float> v({4., 5., 6.});

u.dot(v);                                   // 32
Vector<float>::cross_product(u, v);         // [-3, 6, -3]
Vector<float>::angle_cos(u, v);             // 0.974632

Matrix<float> a = {{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}};
a.determinant();                            // -174
a.inverse();                                // throws std::domain_error if singular
a.rank();                                   // 3
a.transpose();
a * u;                                      // matrix × vector
std::cout << a.row_echelon();               // pretty-printed with box borders
```
