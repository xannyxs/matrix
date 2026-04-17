#include "Matrix.hpp"
#include "Vector.hpp"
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
  int padding = width - (int)str.size();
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

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cout << "Usage: ./matrix <exercise>" << std::endl;
    return 1;
  }
  std::string arg = argv[1];
  g_test = argc > 2 && std::string(argv[2]) == "--test";

  const std::pair<std::string, FnPtr> exercises[] = {
      {"ex00", runEx00},
      {"ex01", runEx01},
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
