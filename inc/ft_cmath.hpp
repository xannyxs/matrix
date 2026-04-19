#pragma once

#include <cmath>

template <typename T> T lerp(const T &u, const T &v, float t) {
  if constexpr (std::is_floating_point_v<T>) {
    return std::fma(t, v - u, u);
  }

  return u + t * (v - u);
}
