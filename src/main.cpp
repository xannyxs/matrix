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

    std::cout << "add:" << uAdd.toRaw() << "\n";
    std::cout << "sub:" << uSub.toRaw() << "\n";
    std::cout << "scl:" << uScl.toRaw() << "\n";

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
