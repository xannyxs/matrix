#pragma once

#include "ft_cmath.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <format>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <vector>

template <class T> class Vector {
public:
  Vector() = default;
  ~Vector() = default;

  Vector(const std::vector<T> &rhs) : _v(rhs) {}

  Vector<T> &operator+=(const Vector<T> &rhs) {
    if (this->empty() == true || rhs.empty()) {
      throw std::invalid_argument("Vector is empty");
    }

    if (this->_v.size() != rhs._v.size()) {
      throw std::invalid_argument("Size of Vector is not equal");
    }

    for (std::size_t i = 0; i < this->_v.size(); i += 1) {
      this->_v[i] += rhs._v[i];
    }

    return *this;
  }
  Vector<T> operator+(const Vector<T> &rhs) const {
    Vector<T> result = *this;
    result += rhs;
    return result;
  }

  Vector<T> &operator-=(const Vector<T> &rhs) {
    if (this->_v.empty() == true || rhs._v.empty() == true) {
      throw std::invalid_argument("Vector is empty");
    }

    if (this->_v.size() != rhs._v.size()) {
      throw std::invalid_argument("Size of Vector is not equal");
    }

    for (std::size_t i = 0; i < this->_v.size(); i += 1) {
      this->_v[i] -= rhs._v[i];
    }

    return *this;
  }
  Vector<T> operator-(const Vector<T> &rhs) const {
    Vector<T> result = *this;
    result -= rhs;
    return result;
  }

  Vector<T> &operator*=(const T scaler) {
    if (this->_v.empty() == true) {
      throw std::invalid_argument("Vector is empty");
    }

    for (std::size_t i = 0; i < this->_v.size(); i += 1) {
      this->_v[i] *= scaler;
    }

    return *this;
  }
  Vector<T> operator*(const T scaler) const {
    Vector<T> result = *this;
    result *= scaler;
    return result;
  }
  friend Vector<T> operator*(T scalar, Vector<T> const &v) {
    return v * scalar;
  }

  T &operator[](std::size_t i) { return this->_v[i]; }
  const T &operator[](std::size_t i) const { return this->_v[i]; }

  friend std::ostream &operator<<(std::ostream &stream, Vector<T> const &v) {
    return stream << std::format("{}", v) << std::endl;
  }

  std::size_t dim() const { return _v.size(); }
  std::size_t size() const { return _v.size(); }
  bool empty() const { return _v.empty(); }

  std::string toRaw() const {
    std::string s = "[";
    for (std::size_t i = 0; i < _v.size(); i++) {
      s += std::format("{}", _v[i]);

      if (i < _v.size() - 1) {
        s += ",";
      }
    }

    return s + "]";
  }

  static Vector<T> linear_combination(const std::initializer_list<Vector<T>> &u,
                                      const std::initializer_list<T> coefs) {
    return linear_combination(std::vector<Vector<T>>(u.begin(), u.end()),
                              std::vector<T>(coefs.begin(), coefs.end()));
  }

  static Vector<T> linear_combination(const std::vector<Vector<T>> &u,
                                      const std::vector<T> &coefs) {
    if (u.empty()) {
      throw std::invalid_argument("No vectors given");
    }
    if (u.size() != coefs.size()) {
      throw std::invalid_argument("Vectors and coefficients count differ");
    }

    const std::size_t dim = u[0].size();
    Vector<T> result(std::vector<T>(dim, T(0)));
    for (std::size_t i = 0; i < u.size(); i += 1) {
      if (u[i].size() != dim) {
        throw std::invalid_argument("Size of Vector is not equal");
      }

      for (std::size_t j = 0; j < dim; j += 1) {
        result[j] = std::fma(u[i][j], coefs[i], result[j]);
      }
    }

    return result;
  }

  T dot(const Vector<T> v) const {
    Vector<T> u = *this;
    if (u.size() != v.size()) {
      throw std::length_error("Vectors should be the same length");
    }

    T result = T(0);
    for (std::size_t i = 0; i < u.size(); i += 1) {
      result = std::fma(u[i], v[i], result);
    }

    return result;
  }

  T norm_1(void) const {
    if (this->empty()) {
      throw std::invalid_argument("Vector is empty");
    }

    T result = T(0);
    for (const auto &it : this->_v) {
      result += ft_abs(it);
    }

    return result;
  }
  T norm(void) const {
    if (this->empty()) {
      throw std::invalid_argument("Vector is empty");
    }

    T result = T(0);
    for (const auto &it : this->_v) {
      result = std::fma(it, it, result);
    }

    return std::pow(result, 0.5);
  }
  T norm_inf(void) const {
    if (this->empty()) {
      throw std::invalid_argument("Vector is empty");
    }

    T result = T(0);
    for (const auto &it : this->_v) {
      result = std::max(result, ft_abs(it));
    }

    return result;
  }

  float cos(const Vector<T> &v) const { return angle_cos(*this, v); }
  static float angle_cos(const Vector<T> &u, const Vector<T> &v) {
    float denorm = u.norm() * v.norm();
    if (denorm == 0) {
      throw std::invalid_argument("Cannot compute angle with a zero vector");
    }

    return u.dot(v) / denorm;
  }

  Vector<T> cross_product(const Vector<T> v) const {
    return cross_product(*this, v);
  }
  static Vector<T> cross_product(const Vector<T> &u, const Vector<T> v) {
    if (u.size() != 3 || v.size() != 3) {
      throw std::invalid_argument("Vector are not 3D vectors");
    }

    return Vector<T>({
        u[1] * v[2] - u[2] * v[1],
        u[2] * v[0] - u[0] * v[2],
        u[0] * v[1] - u[1] * v[0],
    });
  }

private:
  std::vector<T> _v;
}; /* Vector */

template <class T> struct std::formatter<Vector<T>> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const Vector<T> &v, std::format_context &ctx) const {
    if (v.empty() == true) {
      return std::format_to(ctx.out(), "[]");
    }

    std::size_t maxWidth = 1;
    for (std::size_t i = 0; i < v.dim(); i += 1) {
      std::size_t width = std::format("{}", v[i]).size();

      if (maxWidth < width) {
        maxWidth = width;
      }
    }
    maxWidth += 1;

    auto out = ctx.out();
    out = std::format_to(out, "┌ {:>{}} ┐\n", "", maxWidth);

    for (std::size_t i = 0; i < v.dim(); ++i) {
      if constexpr (std::is_floating_point_v<T>) {
        out = std::format_to(out, "│ {:>#{}} │", v[i], maxWidth);
      } else {
        out = std::format_to(out, "│ {:>{}} │", v[i], maxWidth);
      }
      if (i < v.dim() - 1) {
        out = std::format_to(out, "\n");
      }
    }

    return std::format_to(out, "\n└ {:>{}} ┘", "", maxWidth);
  }
};
