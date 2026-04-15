#include "Vector.hpp"
#include <iostream>

#define RESET "\033[0m"
#define ORANGE "\033[38;5;214m"
#define GREEN "\033[32m"
#define CYAN "\033[36m"
#define BOLD "\033[1m"
#define DIM "\033[2m"

using FnPtr = void (*)();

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
  printTitle("Exercise 00 - Add, Subtract, Scale");

  {
    Vector<float> u = {{2., 3.}};
    Vector<float> v = {{5., 7.}};
    std::cout << BOLD << "── Vector Add ──────────────────────────" << RESET
              << std::endl;
    std::cout << ORANGE << "  u = " << u << RESET;
    std::cout << ORANGE << "  v = " << v << RESET;
    u += v;
    std::cout << GREEN << "  u + v = " << u << RESET;
    std::cout << std::endl;
  }

  {
    Vector<float> u = {{2., 3.}};
    Vector<float> v = {{5., 7.}};
    std::cout << BOLD << "── Vector Sub ──────────────────────────" << RESET
              << std::endl;
    std::cout << ORANGE << "  u = " << u << RESET;
    std::cout << ORANGE << "  v = " << v << RESET;
    u -= v;
    std::cout << GREEN << "  u - v = " << u << RESET;
    std::cout << std::endl;
  }

  {
    Vector<float> u = {{2., 3.}};
    std::cout << BOLD << "── Vector Scale ────────────────────────" << RESET
              << std::endl;
    std::cout << ORANGE << "  u = " << u << RESET;
    std::cout << DIM << "  scalar = 2.0" << RESET << std::endl;
    u *= 2.;
    std::cout << GREEN << "  u * 2 = " << u << RESET;
    std::cout << std::endl;
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cout << "Usage: ./matrix <exercise>" << std::endl;
    return 1;
  }

  std::string arg = argv[1];
  const std::pair<std::string, FnPtr> exercises[] = {
      {"ex00", runEx00}, {"ex01", runEx00}, {"ex02", runEx00},
      {"ex03", runEx00}, {"ex04", runEx00}, {"ex05", runEx00},
      {"ex06", runEx00}, {"ex07", runEx00}, {"ex08", runEx00},
      {"", nullptr},
  };

  for (int i = 0; exercises[i].second != nullptr; i += 1) {
    if (exercises[i].first == arg) {
      exercises[i].second();
      return 0;
    }
  }

  std::cout << "Unknown exercise: " << arg << std::endl;
  return 1;
}

// Can you now add a possiblilty to add a Matrix or Vector manually so we can
// pass  it from  python3 Numpy . Or do have a better suggesions
