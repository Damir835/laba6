#include "input.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>

std::string readLine(const std::string& prompt) {
  std::string value;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, value)) {
      throw std::runtime_error("Ввод завершён.");
    }
    if (!value.empty()) return value;
    std::cout << "Строка не должна быть пустой. Повторите ввод.\n";
  }
}

double readFiniteDouble(const std::string& prompt) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
      throw std::runtime_error("Ввод завершён.");
    }
    std::istringstream stream(line);
    double value;
    char extra;
    if ((stream >> value) && !(stream >> extra) && std::isfinite(value)) {
      return value;
    }
    std::cout << "Введите одно корректное конечное число.\n";
  }
}

double readNonNegativeDouble(const std::string& prompt) {
  while (true) {
    const double value = readFiniteDouble(prompt);
    if (value >= 0.0) return value;
    std::cout << "Значение не может быть отрицательным.\n";
  }
}

int readInt(const std::string& prompt, int minValue, int maxValue) {
  while (true) {
    const double value = readFiniteDouble(prompt);
    if (value >= minValue && value <= maxValue &&
        std::floor(value) == value) {
      return static_cast<int>(value);
    }
    std::cout << "Введите целое число от " << minValue << " до " << maxValue
              << ".\n";
  }
}
