#ifndef LAB6_VARIANT6_LAST_INDEX_H_
#define LAB6_VARIANT6_LAST_INDEX_H_

#include <cstddef>
#include <vector>

/**
 * @brief Находит индекс последнего элемента, равного заданному значению.
 * @tparam T Тип элементов.
 * @param values Исходный вектор.
 * @param target Искомое значение.
 * @return Индекс последнего совпадения или -1.
 */
template <typename T>
std::ptrdiff_t lastIndex(const std::vector<T>& values, const T& target) {
  for (std::size_t i = values.size(); i > 0; --i) {
    if (values[i - 1] == target) {
      return static_cast<std::ptrdiff_t>(i - 1);
    }
  }
  return -1;
}

#endif  // LAB6_VARIANT6_LAST_INDEX_H_
