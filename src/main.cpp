#include "Matrix.hpp"
#include "Vector.hpp"
#include "ft_cmath.hpp"

#include <iostream>

#define RESET "\033[0m"
#define ORANGE "\033[38;5;214m"
#define GREEN "\033[32m"
#define CYAN "\033[36m"
#define BOLD "\033[1m"
#define DIM "\033[2m"

using FnPtr = void (*)();

bool g_test = false;

void printTitle(const std::string &str) {
  const int width = 38;
  int padding = std::max(0, width - (int)str.size());
  int left = padding / 2;
  int right = padding - left;
  std::cout << std::endl;
  std::cout << BOLD << CYAN << "╔══════════════════════════════════════╗"
            << RESET << std::endl;
  std::cout << BOLD << CYAN << "║" << std::string(left, ' ') << str
            << std::string(right, ' ') << "║" << RESET << std::endl;
  std::cout << BOLD << CYAN << "╚══════════════════════════════════════╝"
            << RESET << std::endl;
  std::cout << std::endl;
}

void runEx00(void) {
  if (g_test) {
    std::string type;
    std::cin >> type;

    if (type == "vec") {
      float u0, u1, v0, v1, scalar;
      std::cin >> u0 >> u1 >> v0 >> v1 >> scalar;
      Vector<float> u = {{u0, u1}};
      Vector<float> v = {{v0, v1}};
      auto uAdd = u;
      uAdd += v;
      auto uSub = u;
      uSub -= v;
      auto uScl = u;
      uScl *= scalar;
      std::cout << "vec_add:" << uAdd.toRaw() << "\n";
      std::cout << "vec_sub:" << uSub.toRaw() << "\n";
      std::cout << "vec_scl:" << uScl.toRaw() << "\n";
    } else if (type == "mat") {
      float m00, m01, m10, m11, n00, n01, n10, n11, scalar;
      std::cin >> m00 >> m01 >> m10 >> m11;
      std::cin >> n00 >> n01 >> n10 >> n11;
      std::cin >> scalar;
      Matrix<float> mu = {{m00, m01}, {m10, m11}};
      Matrix<float> mv = {{n00, n01}, {n10, n11}};
      auto mAdd = mu;
      mAdd += mv;
      auto mSub = mu;
      mSub -= mv;
      auto mScl = mu;
      mScl *= scalar;
      std::cout << "mat_add:" << mAdd.toRaw() << "\n";
      std::cout << "mat_sub:" << mSub.toRaw() << "\n";
      std::cout << "mat_scl:" << mScl.toRaw() << "\n";
    }
    return;
  }

  printTitle("Exercise 00 - Add, Subtract, Scale");
  {
    Vector<float> u = {{2., 3.}};
    Vector<float> v = {{5., 7.}};
    std::cout << BOLD << "── Vector Add ──────────────────────────" << RESET
              << std::endl;
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    u += v;
    std::cout << GREEN << u << RESET;
    std::cout << std::endl;
  }
  {
    Vector<float> u = {{2., 3.}};
    Vector<float> v = {{5., 7.}};
    std::cout << BOLD << "── Vector Sub ──────────────────────────" << RESET
              << std::endl;
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    u -= v;
    std::cout << GREEN << u << RESET;
    std::cout << std::endl;
  }
  {
    Vector<float> u = {{2., 3.}};
    std::cout << BOLD << "── Vector Scale ────────────────────────" << RESET
              << std::endl;
    std::cout << ORANGE << u << RESET;
    std::cout << DIM << "  scalar = 2.0" << RESET << std::endl;
    u *= 2.;
    std::cout << GREEN << u << RESET;
    std::cout << std::endl;
  }

  {
    Matrix<float> u = {{1., 2.}, {3., 4.}};
    Matrix<float> v = {{7., 4.}, {-2., 2.}};

    std::cout << BOLD << "── Matrix Add ──────────────────────────" << RESET
              << std::endl;
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    u += v;
    std::cout << GREEN << u << RESET;
    std::cout << std::endl;
  }
  {
    Matrix<float> u = {{1., 2.}, {3., 4.}};
    Matrix<float> v = {{7., 4.}, {-2., 2.}};

    std::cout << BOLD << "── Matrix Subtract ──────────────────────────"
              << RESET << std::endl;
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    u -= v;
    std::cout << GREEN << u << RESET;
    std::cout << std::endl;
  }
  {
    Matrix<float> u = {{1., 2.}, {3., 4.}};
    std::cout << BOLD << "── Matrix Scale ────────────────────────" << RESET
              << std::endl;
    std::cout << ORANGE << u << RESET;
    std::cout << DIM << "  scalar = 2.0" << RESET << std::endl;
    u *= 2;
    std::cout << GREEN << u << RESET;
    std::cout << std::endl;
  }
}

void runEx01(void) {
  if (g_test) {
    std::size_t numVecs, dim;
    std::cin >> numVecs >> dim;

    std::vector<Vector<float>> vecs;
    for (std::size_t i = 0; i < numVecs; i++) {
      std::vector<float> vals(dim);
      for (std::size_t j = 0; j < dim; j++) {
        std::cin >> vals[j];
      }

      vecs.push_back(Vector<float>(vals));
    }

    std::vector<float> coefs(numVecs);
    for (std::size_t i = 0; i < numVecs; i++) {
      std::cin >> coefs[i];
    }

    auto result = Vector<float>::linear_combination(vecs, coefs);
    std::cout << "lc:" << result.toRaw() << "\n";
    return;
  }

  printTitle("Exercise 01 - Linear Combination");
  {
    Vector<float> e1 = {{1., 0., 0.}};
    Vector<float> e2 = {{0., 1., 0.}};
    Vector<float> e3 = {{0., 0., 1.}};
    std::cout << BOLD << "── Linear Combination (e1, e2, e3) ────" << RESET
              << std::endl;
    std::cout << ORANGE << e1 << RESET;
    std::cout << ORANGE << e2 << RESET;
    std::cout << ORANGE << e3 << RESET;
    auto result =
        Vector<float>::linear_combination({e1, e2, e3}, {10., -2., 0.5});
    std::cout << GREEN << result << RESET;
    std::cout << std::endl;
  }
  {
    Vector<float> v1 = {{1., 2., 3.}};
    Vector<float> v2 = {{0., 10., -100.}};
    std::cout << BOLD << "── Linear Combination (v1, v2) ─────────" << RESET
              << std::endl;
    std::cout << ORANGE << v1 << RESET;
    std::cout << ORANGE << v2 << RESET;
    auto result = Vector<float>::linear_combination({v1, v2}, {10., -2.});
    std::cout << GREEN << result << RESET;
    std::cout << std::endl;
  }
}

void runEx02(void) {
  if (g_test) {
    std::string type;
    std::cin >> type;
    if (type == "scalar") {
      float u, v, t;
      std::cin >> u >> v >> t;
      std::cout << "lerp:" << lerp(u, v, t) << "\n";
    } else if (type == "vec") {
      std::size_t dim;
      float t;
      std::cin >> dim;
      std::vector<float> uvals(dim), vvals(dim);
      for (auto &x : uvals)
        std::cin >> x;
      for (auto &x : vvals)
        std::cin >> x;
      std::cin >> t;
      std::cout << "lerp:"
                << lerp(Vector<float>(uvals), Vector<float>(vvals), t).toRaw()
                << "\n";
    } else if (type == "mat") {
      std::size_t rows, cols;
      float t;
      std::cin >> rows >> cols;
      std::vector<std::vector<float>> uvals(rows, std::vector<float>(cols));
      std::vector<std::vector<float>> vvals(rows, std::vector<float>(cols));
      for (auto &row : uvals)
        for (auto &x : row)
          std::cin >> x;
      for (auto &row : vvals)
        for (auto &x : row)
          std::cin >> x;
      std::cin >> t;
      std::cout << "lerp:"
                << lerp(Matrix<float>(uvals), Matrix<float>(vvals), t).toRaw()
                << "\n";
    }
    return;
  }

  printTitle("Exercise 02 - Linear Interpolation");

  std::cout << BOLD << "── Scalar floats ────────────────────────" << RESET
            << std::endl;
  std::cout << GREEN << lerp(0.f, 1.f, 0.f) << RESET << std::endl;
  std::cout << GREEN << lerp(0.f, 1.f, 1.f) << RESET << std::endl;
  std::cout << GREEN << lerp(0.f, 1.f, 0.5f) << RESET << std::endl;
  std::cout << GREEN << lerp(21.f, 42.f, 0.3f) << RESET << std::endl;

  std::cout << std::endl;
  std::cout << BOLD << "── Vectors ──────────────────────────────" << RESET
            << std::endl;
  {
    Vector<float> u = {{2., 1.}};
    Vector<float> v = {{4., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << lerp(u, v, 0.3f) << RESET;
  }

  std::cout << std::endl;
  std::cout << BOLD << "── Matrices ─────────────────────────────" << RESET
            << std::endl;
  {
    Matrix<float> u = {{{2., 1.}, {3., 4.}}};
    Matrix<float> v = {{{20., 10.}, {30., 40.}}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << lerp(u, v, 0.5f) << RESET;
  }
}

void runEx03(void) {
  if (g_test) {
    std::size_t dim;
    std::cin >> dim;
    std::vector<float> uvals(dim), vvals(dim);
    for (auto &x : uvals)
      std::cin >> x;
    for (auto &x : vvals)
      std::cin >> x;
    std::cout << "dot:" << Vector<float>(uvals).dot(Vector<float>(vvals))
              << "\n";
    return;
  }

  printTitle("Exercise 03 - Dot Product");
  std::cout << std::endl;
  std::cout << BOLD << "── Vectors ──────────────────────────────" << RESET
            << std::endl;
  {
    Vector<float> u = {{0., 0.}};
    Vector<float> v = {{1., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u.dot(v) << RESET << std::endl;
  }
  {
    Vector<float> u = {{1., 1.}};
    Vector<float> v = {{1., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u.dot(v) << RESET << std::endl;
  }
  {
    Vector<float> u = {{-1., 6.}};
    Vector<float> v = {{3., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u.dot(v) << RESET << std::endl;
  }
}

void runEx04(void) {
  if (g_test) {
    std::size_t dim;
    std::cin >> dim;
    std::vector<float> uvals(dim);
    for (auto &x : uvals)
      std::cin >> x;
    Vector<float> u(uvals);
    std::cout << "norm_1:" << u.norm_1() << "\n";
    std::cout << "norm:" << u.norm() << "\n";
    std::cout << "norm_inf:" << u.norm_inf() << "\n";
    return;
  }

  printTitle("Exercise 04 - Norm");
  std::cout << std::endl;
  std::cout << BOLD << "── Vectors ──────────────────────────────" << RESET
            << std::endl;
  {
    Vector<float> u = {{0., 0., 0.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "norm_1=" << u.norm_1() << "  norm=" << u.norm()
              << "  norm_inf=" << u.norm_inf() << RESET << std::endl;
  }
  {
    Vector<float> u = {{1., 2., 3.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "norm_1=" << u.norm_1() << "  norm=" << u.norm()
              << "  norm_inf=" << u.norm_inf() << RESET << std::endl;
  }
  {
    Vector<float> u = {{-1., -2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "norm_1=" << u.norm_1() << "  norm=" << u.norm()
              << "  norm_inf=" << u.norm_inf() << RESET << std::endl;
  }
}

void runEx05(void) {
  if (g_test) {
    std::size_t dim;
    std::cin >> dim;
    std::vector<float> uvals(dim), vvals(dim);
    for (auto &x : uvals)
      std::cin >> x;
    for (auto &x : vvals)
      std::cin >> x;
    std::cout << "angle_cos:"
              << Vector<float>::angle_cos(Vector<float>(uvals),
                                          Vector<float>(vvals))
              << "\n";
    return;
  }

  printTitle("Exercise 05 - Angle Cosine");
  std::cout << std::endl;
  std::cout << BOLD << "── Vectors ──────────────────────────────" << RESET
            << std::endl;
  {
    Vector<float> u = {{1., 0.}};
    Vector<float> v = {{1., 0.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u.cos(v) << RESET << std::endl;
  }
  {
    Vector<float> u = {{1., 0.}};
    Vector<float> v = {{0., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u.cos(v) << RESET << std::endl;
  }
  {
    Vector<float> u = {{-1., 1.}};
    Vector<float> v = {{1., -1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u.cos(v) << RESET << std::endl;
  }
  {
    Vector<float> u = {{2., 1.}};
    Vector<float> v = {{4., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u.cos(v) << RESET << std::endl;
  }
  {
    Vector<float> u = {{1., 2., 3.}};
    Vector<float> v = {{4., 5., 6.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u.cos(v) << RESET << std::endl;
  }
}

void runEx06(void) {
  if (g_test) {
    std::vector<float> uvals(3), vvals(3);
    for (auto &x : uvals)
      std::cin >> x;
    for (auto &x : vvals)
      std::cin >> x;
    auto result = Vector<float>::cross_product(Vector<float>(uvals),
                                               Vector<float>(vvals));
    std::cout << "cross:" << result.toRaw() << "\n";
    return;
  }

  printTitle("Exercise 06 - Cross Product");
  std::cout << std::endl;
  std::cout << BOLD << "── Vectors ──────────────────────────────" << RESET
            << std::endl;
  {
    Vector<float> u = {{0., 0., 1.}};
    Vector<float> v = {{1., 0., 0.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << Vector<float>::cross_product(u, v) << RESET
              << std::endl;
  }
  {
    Vector<float> u = {{1., 2., 3.}};
    Vector<float> v = {{4., 5., 6.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << Vector<float>::cross_product(u, v) << RESET
              << std::endl;
  }
  {
    Vector<float> u = {{4., 2., -3.}};
    Vector<float> v = {{-2., -5., 16.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << Vector<float>::cross_product(u, v) << RESET
              << std::endl;
  }
}

void runEx07(void) {
  if (g_test) {
    std::string type;
    std::cin >> type;
    if (type == "mul_vec") {
      std::size_t rows, cols, dim;
      std::cin >> rows >> cols;
      std::vector<std::vector<float>> mvals(rows, std::vector<float>(cols));
      for (auto &row : mvals)
        for (auto &x : row)
          std::cin >> x;
      std::cin >> dim;
      std::vector<float> vvals(dim);
      for (auto &x : vvals)
        std::cin >> x;
      auto result = Matrix<float>(mvals) * Vector<float>(vvals);
      std::cout << "mul_vec:" << result.toRaw() << "\n";
    } else if (type == "mul_mat") {
      std::size_t rows1, cols1, rows2, cols2;
      std::cin >> rows1 >> cols1;
      std::vector<std::vector<float>> m1(rows1, std::vector<float>(cols1));
      for (auto &row : m1)
        for (auto &x : row)
          std::cin >> x;
      std::cin >> rows2 >> cols2;
      std::vector<std::vector<float>> m2(rows2, std::vector<float>(cols2));
      for (auto &row : m2)
        for (auto &x : row)
          std::cin >> x;
      auto result = Matrix<float>(m1) * Matrix<float>(m2);
      std::cout << "mul_mat:" << result.toRaw() << "\n";
    }
    return;
  }

  printTitle("Exercise 07 - Linear Map / Matrix Multiply");
  std::cout << std::endl;
  std::cout << BOLD << "── Matrix × Vector ──────────────────────" << RESET
            << std::endl;
  {
    Matrix<float> u = {{1., 0.}, {0., 1.}};
    Vector<float> v = {{4., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u * v << RESET << std::endl;
  }
  {
    Matrix<float> u = {{2., 0.}, {0., 2.}};
    Vector<float> v = {{4., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u * v << RESET << std::endl;
  }
  {
    Matrix<float> u = {{2., -2.}, {-2., 2.}};
    Vector<float> v = {{4., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u * v << RESET << std::endl;
  }
  std::cout << std::endl;
  std::cout << BOLD << "── Matrix × Matrix ──────────────────────" << RESET
            << std::endl;
  {
    Matrix<float> u = {{1., 0.}, {0., 1.}};
    Matrix<float> v = {{1., 0.}, {0., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u * v << RESET << std::endl;
  }
  {
    Matrix<float> u = {{1., 0.}, {0., 1.}};
    Matrix<float> v = {{2., 1.}, {4., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u * v << RESET << std::endl;
  }
  {
    Matrix<float> u = {{3., -5.}, {6., 8.}};
    Matrix<float> v = {{2., 1.}, {4., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << ORANGE << v << RESET;
    std::cout << GREEN << u * v << RESET << std::endl;
  }
}

void runEx08(void) {
  if (g_test) {
    std::size_t rows, cols;
    std::cin >> rows >> cols;
    std::vector<std::vector<float>> mvals(rows, std::vector<float>(cols));
    for (auto &row : mvals)
      for (auto &x : row)
        std::cin >> x;
    auto result = Matrix<float>(mvals).trace();
    std::cout << "trace:" << result << "\n";
    return;
  }

  printTitle("Exercise 08 - Trace");
  std::cout << std::endl;
  std::cout << BOLD << "── Matrices ─────────────────────────────" << RESET
            << std::endl;
  {
    Matrix<float> u = {{1., 0.}, {0., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "trace = " << u.trace() << RESET << std::endl;
  }
  {
    Matrix<float> u = {{2., -5., 0.}, {4., 3., 7.}, {-2., 3., 4.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "trace = " << u.trace() << RESET << std::endl;
  }
  {
    Matrix<float> u = {{-2., -8., 4.}, {1., -23., 4.}, {0., 6., 4.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "trace = " << u.trace() << RESET << std::endl;
  }
}

void runEx09(void) {
  if (g_test) {
    std::size_t rows, cols;
    std::cin >> rows >> cols;
    std::vector<std::vector<float>> mvals(rows, std::vector<float>(cols));
    for (auto &row : mvals)
      for (auto &x : row)
        std::cin >> x;
    auto result = Matrix<float>(mvals).transpose();
    std::cout << "transpose:" << result.toRaw() << "\n";
    return;
  }

  printTitle("Exercise 09 - Transpose");
  std::cout << std::endl;
  std::cout << BOLD << "── Matrices ─────────────────────────────" << RESET
            << std::endl;
  {
    Matrix<float> u = {{1., 0.}, {0., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << u.transpose() << RESET << std::endl;
  }
  {
    Matrix<float> u = {{1., 2.}, {3., 4.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << u.transpose() << RESET << std::endl;
  }
  {
    Matrix<float> u = {{1., 2., 3.}, {4., 5., 6.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << u.transpose() << RESET << std::endl;
  }
  {
    Matrix<float> u = {{1., 2.}, {3., 4.}, {5., 6.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << u.transpose() << RESET << std::endl;
  }
}

void runEx10(void) {
  if (g_test) {
    std::size_t rows, cols;
    std::cin >> rows >> cols;
    std::vector<std::vector<float>> mvals(rows, std::vector<float>(cols));
    for (auto &row : mvals)
      for (auto &x : row)
        std::cin >> x;
    auto result = Matrix<float>(mvals).row_echelon();
    std::cout << "row_echelon:" << result.toRaw() << "\n";
    return;
  }

  printTitle("Exercise 10 - Row Echelon Form");
  std::cout << std::endl;
  std::cout << BOLD << "── Matrices ─────────────────────────────" << RESET
            << std::endl;
  {
    Matrix<float> u = {{1., 0., 0.}, {0., 1., 0.}, {0., 0., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << u.row_echelon() << RESET << std::endl;
  }
  {
    Matrix<float> u = {{1., 2.}, {3., 4.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << u.row_echelon() << RESET << std::endl;
  }
  {
    Matrix<float> u = {{1., 2.}, {2., 4.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << u.row_echelon() << RESET << std::endl;
  }
  {
    Matrix<float> u = {
        {8., 5., -2., 4., 28.}, {4., 2.5, 20., 4., -4.}, {8., 5., 1., 4., 17.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << u.row_echelon() << RESET << std::endl;
  }
}

void runEx11(void) {
  if (g_test) {
    std::size_t rows, cols;
    std::cin >> rows >> cols;
    std::vector<std::vector<float>> mvals(rows, std::vector<float>(cols));
    for (auto &row : mvals)
      for (auto &x : row)
        std::cin >> x;
    auto result = Matrix<float>(mvals).determinant();
    std::cout << "determinant:" << result << "\n";
    return;
  }

  printTitle("Exercise 11 - Determinant");
  std::cout << std::endl;
  std::cout << BOLD << "── Matrices ─────────────────────────────" << RESET
            << std::endl;
  {
    Matrix<float> u = {{1., -1.}, {-1., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "determinant = " << u.determinant() << RESET
              << std::endl;
  }
  {
    Matrix<float> u = {{4., 3.}, {6., 3.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "determinant = " << u.determinant() << RESET
              << std::endl;
  }
  {
    Matrix<float> u = {{2., 0., 0.}, {0., 2., 0.}, {0., 0., 2.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "determinant = " << u.determinant() << RESET
              << std::endl;
  }
  {
    Matrix<float> u = {{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "determinant = " << u.determinant() << RESET
              << std::endl;
  }
  {
    Matrix<float> u = {{8., 5., -2., 4.},
                       {4., 2.5, 20., 4.},
                       {8., 5., 1., 4.},
                       {28., -4., 17., 1.}};
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "determinant = " << u.determinant() << RESET
              << std::endl;
  }
}

static Matrix<float> readMatrix(void) {
  std::size_t rows, cols;
  std::cin >> rows >> cols;
  std::vector<std::vector<float>> mvals(rows, std::vector<float>(cols));
  for (auto &row : mvals)
    for (auto &x : row)
      std::cin >> x;
  return Matrix<float>(mvals);
}

void runEx12(void) {
  if (g_test) {
    Matrix<float> m = readMatrix();
    try {
      std::string raw = m.inverse().toRaw();
      std::cout << "inverse:" << raw << "\n";
    } catch (const std::domain_error &) {
      std::cout << "singular:true\n";
    }
    return;
  }

  printTitle("Exercise 12 - Inverse");
  std::cout << std::endl;
  std::cout << BOLD << "── Matrices ─────────────────────────────" << RESET
            << std::endl;
  const Matrix<float> cases[] = {
      {{1., 0., 0.}, {0., 1., 0.}, {0., 0., 1.}},
      {{2., 0., 0.}, {0., 2., 0.}, {0., 0., 2.}},
      {{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}},
      {{1., 2.}, {2., 4.}}, // singular
  };
  for (const auto &u : cases) {
    std::cout << ORANGE << u << RESET;
    try {
      std::cout << GREEN << u.inverse() << RESET << std::endl;
    } catch (const std::domain_error &e) {
      std::cout << GREEN << "error: " << e.what() << RESET << std::endl
                << std::endl;
    }
  }
}

void runEx13(void) {
  if (g_test) {
    std::cout << "rank:" << readMatrix().rank() << "\n";
    return;
  }

  printTitle("Exercise 13 - Rank");
  std::cout << std::endl;
  std::cout << BOLD << "── Matrices ─────────────────────────────" << RESET
            << std::endl;
  const Matrix<float> cases[] = {
      {{1., 0., 0.}, {0., 1., 0.}, {0., 0., 1.}},
      {{1., 2., 0., 0.}, {2., 4., 0., 0.}, {-1., 2., 1., 1.}},
      {{8., 5., -2.}, {4., 7., 20.}, {7., 6., 1.}, {21., 18., 7.}},
  };
  for (const auto &u : cases) {
    std::cout << ORANGE << u << RESET;
    std::cout << GREEN << "rank = " << u.rank() << RESET << std::endl
              << std::endl;
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cout << "Usage: ./matrix <exercise>" << std::endl;
    return 1;
  }
  std::string arg = argv[1];
  g_test = argc > 2 && std::string(argv[2]) == "--test";

  const std::pair<std::string, FnPtr> exercises[] = {
      {"ex00", runEx00}, {"ex01", runEx01}, {"ex02", runEx02},
      {"ex03", runEx03}, {"ex04", runEx04}, {"ex05", runEx05},
      {"ex06", runEx06}, {"ex07", runEx07}, {"ex08", runEx08},
      {"ex09", runEx09}, {"ex10", runEx10}, {"ex11", runEx11},
      {"ex12", runEx12}, {"ex13", runEx13},
      {"", nullptr},
  };

  for (int i = 0; exercises[i].second != nullptr; i++) {
    if (exercises[i].first == arg) {
      exercises[i].second();
      return 0;
    }
  }
  std::cout << "Unknown exercise: " << arg << std::endl;
  return 1;
}
