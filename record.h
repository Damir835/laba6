#ifndef LAB6_VARIANT6_RECORD_H_
#define LAB6_VARIANT6_RECORD_H_

#include <ostream>
#include <string>

/**
 * @brief Пользовательская запись для проверки шаблонного дека.
 */
struct Record {
  int id;
  std::string name;

  /**
   * @brief Сравнивает записи по идентификатору.
   */
  bool operator==(const Record& other) const { return id == other.id; }

  /**
   * @brief Сравнивает записи по идентификатору.
   */
  bool operator<(const Record& other) const { return id < other.id; }
};

/**
 * @brief Выводит запись.
 */
inline std::ostream& operator<<(std::ostream& out, const Record& record) {
  return out << "{id: " << record.id << ", имя: " << record.name << '}';
}

#endif  // LAB6_VARIANT6_RECORD_H_
