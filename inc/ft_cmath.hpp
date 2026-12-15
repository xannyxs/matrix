#pragma once

#include <cmath>
#include <type_traits>

template <typename T> T ft_abs(const T &x) { return x < T(0) ? -x : x; }

template <typename T> T lerp(const T &u, const T &v, float t) {
  if constexpr (std::is_floating_point_v<T>) {
    return std::fma(t, v - u, u);
  }

  return u + t * (v - u);
}
