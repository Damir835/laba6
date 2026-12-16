#ifndef LAB6_VARIANT6_DEQUE_H_
#define LAB6_VARIANT6_DEQUE_H_

#include <iostream>
#include <stdexcept>
#include <vector>

/**
 * @brief Простой шаблонный двусторонний контейнер.
 * @tparam T Тип хранимых элементов.
 */
template <typename T>
class Deque {
 public:
  /**
   * @brief Создаёт пустой дек.
   */
  Deque() = default;

  /**
   * @brief Возвращает количество элементов.
   */
  std::size_t size() const { return data_.size(); }

  /**
   * @brief Проверяет, пуст ли дек.
   */
  bool empty() const { return data_.empty(); }

  /**
   * @brief Добавляет элемент в начало.
   */
  void pushFront(const T& value) { data_.insert(data_.begin(), value); }

  /**
   * @brief Добавляет элемент в конец.
   */
  void pushBack(const T& value) { data_.push_back(value); }

  /**
   * @brief Удаляет элемент из начала.
   * @throws std::out_of_range Если дек пуст.
   */
  void popFront() {
    checkNotEmpty();
    data_.erase(data_.begin());
  }

  /**
   * @brief Удаляет элемент с конца.
   * @throws std::out_of_range Если дек пуст.
   */
  void popBack() {
    checkNotEmpty();
    data_.pop_back();
  }

  /**
   * @brief Выводит элементы от начала к концу.
   */
  void print() const {
    if (empty()) {
      std::cout << "(дек пуст)";
    } else {
      for (const T& item : data_) {
        std::cout << item << " ";
      }
    }
    std::cout << '\n';
  }

 private:
  std::vector<T> data_;

  /**
   * @brief Проверяет, что дек не пуст.
   */
  void checkNotEmpty() const {
    if (empty()) {
      throw std::out_of_range("Нельзя удалить элемент из пустого дека.");
    }
  }
};

#endif  // LAB6_VARIANT6_DEQUE_H_
