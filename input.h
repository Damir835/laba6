#ifndef LAB6_VARIANT6_INPUT_H_
#define LAB6_VARIANT6_INPUT_H_

#include <string>

/**
 * @brief Безопасный ввод строки.
 */
std::string readLine(const std::string& prompt);

/**
 * @brief Безопасный ввод конечного неотрицательного числа.
 */
double readNonNegativeDouble(const std::string& prompt);

/**
 * @brief Безопасный ввод целого числа в заданном диапазоне.
 */
int readInt(const std::string& prompt, int minValue, int maxValue);

/**
 * @brief Безопасный ввод вещественного числа.
 */
double readFiniteDouble(const std::string& prompt);

#endif  // LAB6_VARIANT6_INPUT_H_
