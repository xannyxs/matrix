#pragma once

#include <iostream>
#include <stdexcept>
#include <vector>

template <class T> class Vector {
public:
  Vector() = default;
  ~Vector() = default;

  Vector(const std::vector<T> &rhs) : _v(rhs) {}

  Vector<T> &operator+=(const Vector<T> &rhs) {
    if (this->_v.empty() == true || rhs._v.empty()) {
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
  Vector<T> &operator*=(const Vector<T> &rhs) {
    if (this->_v.empty() == true || rhs._v.empty() == true) {
      throw std::invalid_argument("Vector is empty");
    }

    if (this->_v.size() != rhs._v.size()) {
      throw std::invalid_argument("Size of Vector is not equal");
    }

    for (std::size_t i = 0; i < this->_v.size(); i += 1) {
      this->_v[i] *= rhs._v[i];
    }

    return *this;
  }
  Vector<T> operator*(const Vector<T> &rhs) const {
    Vector<T> result = *this;
    result *= rhs;
    return result;
  }

  friend std::ostream &operator<<(std::ostream &o, const Vector<T> &rhs) {
    o << "[ ";

    for (const auto &val : rhs._v) {
      o << val << " ";
    }

    o << "]" << std::endl;
    return o;
  }

private:
  std::vector<T> _v;
}; /* Vector */
