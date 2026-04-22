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
    for (std::size_t x = 0; x < this->rows(); x += 1) {
      T tmp = T(0);
      for (std::size_t y = 0; y < this->cols(); y += 1) {
        tmp = std::fma((*this)(y, x), v[y], tmp);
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

  Matrix<T> row_echelon(void) {
    Matrix<T> r = *this;
    std::size_t pivot_row = 0;

    for (std::size_t col = 0; col < r.cols() && pivot_row < r.rows();
         col += 1) {
      std::size_t s = pivot_row;

      while (s < r.rows() && r(s, col) == 0) {
        s += 1;
      }

      if (s == r.rows()) {
        continue;
      }

      if (s != pivot_row) {
        for (std::size_t x = 0; x < r.cols(); x += 1) {
          std::swap(r(pivot_row, x), r(s, x));
        }
      }

      T d = r(pivot_row, col);
      for (std::size_t x = 0; x < r.cols(); x += 1) {
        r(pivot_row, x) /= d;
      }

      for (std::size_t y = 0; y < r.rows(); y += 1) {
        if (y == pivot_row) {
          continue;
        }

        T m = r(y, col);
        for (std::size_t x = 0; x < r.cols(); x += 1) {
          r(y, x) -= r(pivot_row, x) * m;
        }
      }

      pivot_row += 1;
    }
    return r;
  }

  T determinant(void) {
    if (this->size() == 0) {
      throw std::invalid_argument("Matrix is empty");
    }

    if (this->_col != this->_row) {
      throw std::invalid_argument("Matrix is not a square");
    }

    if (this->_col == 1) {
      return (*this)(0, 0);
    }

    if (this->_col == 2) {
      return (*this)(0, 0) * (*this)(1, 1) - (*this)(1, 0) * (*this)(0, 1);
    }

    T r = T(0);
    Matrix<T> tmp = Matrix<T>(this->_row - 1, this->_col - 1);

    for (std::size_t p = 0; p < this->_col; p += 1) {
      std::size_t h = 0, k = 0;
      for (std::size_t i = 1; i < this->_col; i++) {
        for (std::size_t j = 0; j < this->_col; j++) {
          if (j == p) {
            continue;
          }

          tmp(h, k) = (*this)(i, j);
          k += 1;
          if (k == this->_col - 1) {
            h += 1;
            k = 0;
          }
        }
      }

      r += (*this)(0, p) * std::pow(-1, p) * tmp.determinant();
    }

    return r;
  }

private:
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
