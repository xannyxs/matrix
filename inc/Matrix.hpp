#include "Vector.hpp"
#include <cmath>
#include <cstddef>
#include <format>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <vector>

template <class T> class Matrix {
public:
  ~Matrix() = default;

  Matrix(std::size_t rows, std::size_t cols) {
    if (rows == 0 || cols == 0) {
      throw std::invalid_argument("Matrix dimensions cannot be zero");
    }

    _row = rows;
    _col = cols;
    _m = std::vector<T>(rows * cols, T(0));
  }
  Matrix(const std::vector<T> &rhs, std::size_t rows, std::size_t cols) {
    if (rhs.size() != rows * cols) {
      throw std::invalid_argument(
          "Vector size does not match matrix dimensions");
    }
    if (rows == 0 || cols == 0) {
      throw std::invalid_argument("Matrix dimensions cannot be zero");
    }

    _row = rows;
    _col = cols;

    for (std::size_t y = 0; y < _row; y += 1) {
      for (std::size_t x = 0; x < _col; x += 1) {
        auto val = rhs[y * cols + x];
        _m.push_back(val);
      }
    }
  }
  Matrix(const std::vector<std::vector<T>> &rhs) {
    _row = rhs.size();
    _col = _row == 0 ? 0 : rhs.begin()->size();

    for (const auto &row : rhs) {
      if (row.size() != _col) {
        throw std::invalid_argument(
            "All rows must have the same number of columns");
      }

      for (const auto &val : row) {
        _m.push_back(val);
      }
    }
  }
  Matrix(const std::initializer_list<std::initializer_list<T>> &rhs) {
    _row = rhs.size();
    _col = _row == 0 ? 0 : rhs.begin()->size();

    for (const auto &row : rhs) {
      if (row.size() != _col) {
        throw std::invalid_argument(
            "All rows must have the same number of columns");
      }

      for (const auto &val : row) {
        _m.push_back(val);
      }
    }
  }

  T &operator()(std::size_t row, std::size_t col) {
    return _m[row * _col + col];
  }
  const T &operator()(std::size_t row, std::size_t col) const {
    return _m[row * _col + col];
  }

  Matrix<T> &operator+=(const Matrix<T> &rhs) {
    if (this->empty() == true || rhs.empty() == true) {
      throw std::invalid_argument("Matrix is empty");
    }

    if (this->size() != rhs.size()) {
      throw std::invalid_argument("Size of Matrix is not equal");
    }

    for (std::size_t i = 0; i < this->size(); i += 1) {
      this->_m[i] += rhs._m[i];
    }

    return *this;
  }
  Matrix<T> operator+(const Matrix<T> &rhs) const {
    Matrix<T> result = *this;
    result += rhs;
    return result;
  }

  Matrix<T> &operator-=(const Matrix<T> &rhs) {
    if (this->empty() == true || rhs.empty() == true) {
      throw std::invalid_argument("Matrix is empty");
    }

    if (this->size() != rhs.size()) {
      throw std::invalid_argument("Size of Matrix is not equal");
    }

    for (std::size_t i = 0; i < this->size(); i += 1) {
      this->_m[i] -= rhs._m[i];
    }

    return *this;
  }
  Matrix<T> operator-(const Matrix<T> &rhs) const {
    Matrix<T> result = *this;
    result -= rhs;
    return result;
  }

  Vector<T> operator*(Vector<T> v) const {
    if (v.size() != this->cols()) {
      throw std::invalid_argument("Matrix columns must match vector size");
    }

    std::vector<T> r;
    for (std::size_t row = 0; row < this->rows(); row += 1) {
      T tmp = T(0);
      for (std::size_t col = 0; col < this->cols(); col += 1) {
        tmp = std::fma((*this)(row, col), v[col], tmp);
      }

      r.push_back(tmp);
    }

    return Vector<T>(r);
  }
  Matrix<T> operator*(const Matrix<T> m) const {
    if (this->cols() != m.rows()) {
      throw std::invalid_argument("Matrix columns must match matrix rows");
    }

    std::vector<T> r;
    for (std::size_t y = 0; y < this->rows(); y += 1) {
      for (std::size_t x = 0; x < m.cols(); x += 1) {
        T tmp = T(0);
        for (std::size_t i = 0; i < this->cols(); i += 1) {
          tmp = std::fma((*this)(y, i), m(i, x), tmp);
        }
        r.push_back(tmp);
      }
    }

    return Matrix<T>(r, this->rows(), m.cols());
  }
  Matrix<T> &operator*=(const T scaler) {
    if (this->empty() == true) {
      throw std::invalid_argument("Matrix is empty");
    }

    for (std::size_t i = 0; i < this->size(); i += 1) {
      this->_m[i] *= scaler;
    }

    return *this;
  }
  Matrix<T> operator*(const T scaler) const {
    Matrix<T> result = *this;
    result *= scaler;
    return result;
  }
  friend Matrix<T> operator*(T scalar, Matrix<T> const &v) {
    return v * scalar;
  }

  friend std::ostream &operator<<(std::ostream &stream, Matrix<T> const &m) {
    return stream << std::format("{}", m) << std::endl;
  }

  std::size_t dim() const { return _m.size(); }
  std::size_t size() const { return _m.size(); }
  bool empty() const { return _m.empty(); }

  std::size_t cols() const { return this->_col; }
  std::size_t rows() const { return this->_row; }

  std::string toRaw() const {
    std::string s = "[";
    for (std::size_t r = 0; r < _row; r++) {
      s += "[";
      for (std::size_t c = 0; c < _col; c++) {
        s += std::format("{}", _m[r * _col + c]);
        if (c < _col - 1)
          s += ",";
      }
      s += "]";
      if (r < _row - 1)
        s += ",";
    }
    return s + "]";
  }

  T trace(void) const {
    if (this->_col != this->_row) {
      throw std::invalid_argument("Matrix is not a square");
    }

    T t = T();
    for (std::size_t i = 0; i < this->_row; i += 1) {
      t += (*this)(i, i);
    }

    return t;
  }

  Matrix<T> transpose(void) const {
    Matrix<T> r(this->_col, this->_row);

    for (std::size_t y = 0; y < this->_row; y += 1) {
      for (std::size_t x = 0; x < this->_col; x += 1) {
        r(x, y) = (*this)(y, x);
      }
    }

    return r;
  }

  // Tolerance under which a value is treated as zero during elimination.
  static constexpr T epsilon = T(1e-6);

  // Reduced row-echelon form, Gauss-Jordan elimination with partial pivoting.
  // Time O(n^3), space O(n^2).
  Matrix<T> row_echelon(void) const {
    Matrix<T> r = *this;
    std::size_t pivot_row = 0;

    for (std::size_t col = 0; col < r.cols() && pivot_row < r.rows();
         col += 1) {
      // Partial pivoting: pick the row with the largest absolute value.
      std::size_t best = pivot_row;
      for (std::size_t y = pivot_row + 1; y < r.rows(); y += 1) {
        if (ft_abs(r(y, col)) > ft_abs(r(best, col))) {
          best = y;
        }
      }

      if (ft_abs(r(best, col)) < epsilon) {
        continue;
      }

      r.swap_rows(pivot_row, best);

      T d = r(pivot_row, col);
      for (std::size_t x = 0; x < r.cols(); x += 1) {
        r(pivot_row, x) /= d;
      }

      for (std::size_t y = 0; y < r.rows(); y += 1) {
        if (y == pivot_row) {
          continue;
        }

        // Plain arithmetic: ex10 (and ex13, which reuses this) allow no math
        // functions, not even fma.
        T m = r(y, col);
        for (std::size_t x = 0; x < r.cols(); x += 1) {
          r(y, x) -= m * r(pivot_row, x);
        }
      }

      pivot_row += 1;
    }

    // Clean rounding noise and negative zeros.
    for (auto &val : r._m) {
      if (ft_abs(val) < epsilon) {
        val = T(0);
      }
    }

    return r;
  }

  // Determinant via Gaussian elimination with partial pivoting.
  // Time O(n^3), space O(n^2).
  T determinant(void) const {
    if (this->empty()) {
      throw std::invalid_argument("Matrix is empty");
    }

    if (this->_col != this->_row) {
      throw std::invalid_argument("Matrix is not a square");
    }

    Matrix<T> r = *this;
    const std::size_t n = r.rows();
    T det = T(1);

    for (std::size_t col = 0; col < n; col += 1) {
      std::size_t best = col;
      for (std::size_t y = col + 1; y < n; y += 1) {
        if (ft_abs(r(y, col)) > ft_abs(r(best, col))) {
          best = y;
        }
      }

      if (ft_abs(r(best, col)) < epsilon) {
        return T(0);
      }

      if (best != col) {
        r.swap_rows(col, best);
        det = -det; // Each row swap flips the sign.
      }

      T pivot = r(col, col);
      det *= pivot;

      for (std::size_t y = col + 1; y < n; y += 1) {
        T factor = r(y, col) / pivot;
        for (std::size_t x = col; x < n; x += 1) {
          r(y, x) = std::fma(-factor, r(col, x), r(y, x));
        }
      }
    }

    return det;
  }

  // Inverse via Gauss-Jordan elimination on [A | I] with partial pivoting:
  // reducing A to I turns I into A^-1. Throws if A is singular.
  // Time O(n^3), space O(n^2).
  Matrix<T> inverse(void) const {
    if (this->empty()) {
      throw std::invalid_argument("Matrix is empty");
    }

    if (this->_col != this->_row) {
      throw std::invalid_argument("Matrix is not a square");
    }

    const std::size_t n = this->_row;
    Matrix<T> a = *this;
    Matrix<T> inv = Matrix<T>::identity(n);

    for (std::size_t col = 0; col < n; col += 1) {
      std::size_t best = col;
      for (std::size_t y = col + 1; y < n; y += 1) {
        if (ft_abs(a(y, col)) > ft_abs(a(best, col))) {
          best = y;
        }
      }

      if (ft_abs(a(best, col)) < epsilon) {
        throw std::domain_error("Matrix is singular, it has no inverse");
      }

      a.swap_rows(col, best);
      inv.swap_rows(col, best);

      T pivot = a(col, col);
      for (std::size_t x = 0; x < n; x += 1) {
        a(col, x) /= pivot;
        inv(col, x) /= pivot;
      }

      for (std::size_t y = 0; y < n; y += 1) {
        if (y == col) {
          continue;
        }

        T factor = a(y, col);
        for (std::size_t x = 0; x < n; x += 1) {
          a(y, x) = std::fma(-factor, a(col, x), a(y, x));
          inv(y, x) = std::fma(-factor, inv(col, x), inv(y, x));
        }
      }
    }

    for (auto &val : inv._m) {
      if (ft_abs(val) < epsilon) {
        val = T(0);
      }
    }

    return inv;
  }

  // Rank = number of non-zero rows in the row echelon form, i.e. the number
  // of linearly independent rows/columns (the dimension of the image).
  // Time O(n^3) (dominated by row_echelon).
  std::size_t rank(void) const {
    Matrix<T> r = this->row_echelon();
    std::size_t count = 0;

    for (std::size_t y = 0; y < r.rows(); y += 1) {
      for (std::size_t x = 0; x < r.cols(); x += 1) {
        if (r(y, x) != T(0)) {
          count += 1;
          break;
        }
      }
    }

    return count;
  }

  static Matrix<T> identity(std::size_t n) {
    Matrix<T> id(n, n);
    for (std::size_t i = 0; i < n; i += 1) {
      id(i, i) = T(1);
    }
    return id;
  }

  bool is_square(void) const { return _row == _col; }

private:
  void swap_rows(std::size_t a, std::size_t b) {
    if (a == b) {
      return;
    }
    for (std::size_t x = 0; x < _col; x += 1) {
      std::swap((*this)(a, x), (*this)(b, x));
    }
  }
  std::size_t _col;
  std::size_t _row;
  std::vector<T> _m;
}; /* Matrix */

template <class T> struct std::formatter<Matrix<T>> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }
  auto format(const Matrix<T> &m, std::format_context &ctx) const {
    if (m.empty())
      return std::format_to(ctx.out(), "[]");

    auto fmt = [](T val) -> std::string {
      if constexpr (std::is_floating_point_v<T>)
        return std::format("{:#}", val);
      else
        return std::format("{}", val);
    };

    std::vector<std::string> formatted;
    std::vector<std::size_t> colWidths(m.cols(), 0);
    for (std::size_t r = 0; r < m.rows(); r++) {
      for (std::size_t c = 0; c < m.cols(); c++) {
        std::string s = fmt(m(r, c));
        colWidths[c] = std::max(colWidths[c], s.size());
        formatted.push_back(std::move(s));
      }
    }

    std::size_t innerWidth = 0;
    for (std::size_t w : colWidths)
      innerWidth += w;
    if (m.cols() > 1)
      innerWidth += m.cols() - 1;

    auto out = ctx.out();
    out = std::format_to(out, "┌ {:>{}} ┐\n", "", innerWidth);
    for (std::size_t r = 0; r < m.rows(); r++) {
      out = std::format_to(out, "│ ");
      for (std::size_t c = 0; c < m.cols(); c++) {
        const std::string &s = formatted[r * m.cols() + c];
        out = std::format_to(out, "{:>{}}", s, colWidths[c]);
        if (c + 1 < m.cols())
          out = std::format_to(out, " ");
      }
      out = std::format_to(out, " │\n");
    }
    return std::format_to(out, "└ {:>{}} ┘", "", innerWidth);
  }
};
