#pragma once

#include <cstddef>
#include <format>
#include <iostream>
#include <iterator>
#include <stdexcept>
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
  Vector<T> &operator*(const T scaler) const { return *this *= scaler; }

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
    return std::vector<Vector<T>>(u.begin(), u.end()),
           std::vector<T>(coefs.begin(), coefs.end());
  }

  static Vector<T> linear_combination(const std::vector<Vector<T>> &u,
                                      const std::vector<T> &coefs) {
    Vector<T> result;
    for (std::size_t i = 0; i < u.size(); i += 1) {
      auto tmp = u[i];
      tmp *= coefs[i];
      result += tmp;
    }

    return result;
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
