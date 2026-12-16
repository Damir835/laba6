#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "deque.h"
#include "delivery.h"
#include "input.h"
#include "last_index.h"
#include "record.h"

namespace {

/**
 * @brief Вводит один объект курьерской доставки.
 */
std::unique_ptr<Delivery> inputCourier() {
  const std::string name = readLine("Название: ");
  const double distance = readNonNegativeDouble("Расстояние (км): ");
  const double price = readNonNegativeDouble("Тариф за км (руб.): ");
  const double fee = readNonNegativeDouble("Фиксированный сбор (руб.): ");
  return std::make_unique<CourierDelivery>(name, distance, price, fee);
}

/**
 * @brief Вводит один объект почтовой доставки.
 */
std::unique_ptr<Delivery> inputPostal() {
  const std::string name = readLine("Название: ");
  const double mass = readNonNegativeDouble("Масса (кг): ");
  const double price = readNonNegativeDouble("Тариф за кг (руб.): ");
  return std::make_unique<PostalDelivery>(name, mass, price);
}

/**
 * @brief Вводит один объект экспресс-доставки.
 */
std::unique_ptr<Delivery> inputExpress() {
  const std::string name = readLine("Название: ");
  const double distance = readNonNegativeDouble("Расстояние (км): ");
  const double price = readNonNegativeDouble("Тариф за км (руб.): ");
  const double fee = readNonNegativeDouble("Фиксированный сбор (руб.): ");
  return std::make_unique<ExpressDelivery>(name, distance, price, fee);
}

/**
 * @brief Задание 1: вводит по одному объекту каждого производного класса.
 */
void taskOne() {
  std::cout << "\n=== ЗАДАНИЕ 1. НАСЛЕДОВАНИЕ ===\n";
  std::cout << "\nКурьерская доставка\n";
  auto courier = inputCourier();
  std::cout << "\nПочтовая доставка\n";
  auto postal = inputPostal();
  std::cout << "\nЭкспресс-доставка\n";
  auto express = inputExpress();
  courier->print();
  postal->print();
  express->print();
}

/**
 * @brief Обрабатывает коллекцию полиморфных доставок.
 * @param deliveries Коллекция указателей на базовый класс.
 */
void processDeliveries(
    const std::vector<std::unique_ptr<Delivery>>& deliveries) {
  if (deliveries.empty()) {
    std::cout << "Коллекция пуста.\nСумма: 0\n";
    return;
  }

  double sum = 0.0;
  double maximum = deliveries.front()->value();
  const Delivery* maximumDelivery = deliveries.front().get();

  std::cout << "\nСведения обо всех доставках:\n";
  for (const auto& delivery : deliveries) {
    delivery->print();
    const double current = delivery->value();
    sum += current;
    if (current > maximum) {
      maximum = current;
      maximumDelivery = delivery.get();
    }
  }

  std::cout << "\nСумма: " << sum << " руб.\n"
            << "Среднее: " << sum / deliveries.size() << " руб.\n"
            << "Максимальная стоимость: " << maximum << " руб.\n"
            << "Доставка с максимумом: " << maximumDelivery->getName()
            << '\n';
}

/**
 * @brief Задание 2: вводит минимум два объекта каждого типа.
 */
void taskTwo() {
  std::cout << "\n=== ЗАДАНИЕ 2. АБСТРАКТНЫЕ КЛАССЫ И ПОЛИМОРФИЗМ ===\n";
  std::vector<std::unique_ptr<Delivery>> deliveries;
  std::cout << "Введите данные для двух курьерских доставок.\n";
  for (int i = 0; i < 2; ++i) {
    std::cout << "\nКурьерская доставка №" << i + 1 << '\n';
    deliveries.push_back(inputCourier());
  }
  std::cout << "\nВведите данные для двух почтовых доставок.\n";
  for (int i = 0; i < 2; ++i) {
    std::cout << "\nПочтовая доставка №" << i + 1 << '\n';
    deliveries.push_back(inputPostal());
  }
  std::cout << "\nВведите данные для двух экспресс-доставок.\n";
  for (int i = 0; i < 2; ++i) {
    std::cout << "\nЭкспресс-доставка №" << i + 1 << '\n';
    deliveries.push_back(inputExpress());
  }
  processDeliveries(deliveries);
}

/**
 * @brief Вводит вектор целых чисел и проверяет lastIndex.
 */
void testLastIndexInt() {
  const int count = readInt("Количество элементов int (0-100): ", 0, 100);
  std::vector<int> values;
  for (int i = 0; i < count; ++i) {
    values.push_back(readInt("Элемент: ", -1000000000, 1000000000));
  }
  const int target = readInt("Искомое целое число: ", -1000000000, 1000000000);
  std::cout << "Индекс последнего совпадения: "
            << lastIndex(values, target) << '\n';
}

/**
 * @brief Вводит вектор вещественных чисел и проверяет lastIndex.
 */
void testLastIndexDouble() {
  const int count = readInt("Количество элементов double (0-100): ", 0, 100);
  std::vector<double> values;
  for (int i = 0; i < count; ++i) {
    values.push_back(readFiniteDouble("Элемент: "));
  }
  const double target = readFiniteDouble("Искомое число: ");
  std::cout << "Индекс последнего совпадения: "
            << lastIndex(values, target) << '\n';
}

/**
 * @brief Вводит вектор строк и проверяет lastIndex.
 */
void testLastIndexString() {
  const int count = readInt("Количество строк (0-100): ", 0, 100);
  std::vector<std::string> values;
  for (int i = 0; i < count; ++i) {
    values.push_back(readLine("Строка: "));
  }
  const std::string target = readLine("Искомая строка: ");
  std::cout << "Индекс последнего совпадения: "
            << lastIndex(values, target) << '\n';
}

/**
 * @brief Задание 3: тестирует lastIndex на трёх требуемых типах.
 */
void taskThree() {
  std::cout << "\n=== ЗАДАНИЕ 3. ШАБЛОННАЯ ФУНКЦИЯ lastIndex ===\n";
  std::cout << "\n--- Тип int ---\n";
  testLastIndexInt();
  std::cout << "\n--- Тип double ---\n";
  testLastIndexDouble();
  std::cout << "\n--- Тип string ---\n";
  testLastIndexString();
}

/**
 * @brief Выводит меню операций над деком.
 * @tparam T Тип элементов дека.
 * @param deque Дек для изменения.
 * @param readValue Функция чтения элемента.
 */
template <typename T, typename Reader>
void runDequeMenu(Deque<T>& deque, Reader readValue) {
  while (true) {
    std::cout << "\n1 — добавить в начало\n"
              << "2 — добавить в конец\n"
              << "3 — удалить из начала\n"
              << "4 — удалить с конца\n"
              << "5 — показать дек\n"
              << "0 — завершить работу с этим деком\n";
    const int choice = readInt("Ваш выбор: ", 0, 5);
    try {
      if (choice == 0) break;
      if (choice == 1) deque.pushFront(readValue());
      if (choice == 2) deque.pushBack(readValue());
      if (choice == 3) deque.popFront();
      if (choice == 4) deque.popBack();
      if (choice == 5) deque.print();
      if (choice >= 1 && choice <= 4) {
        std::cout << "Операция выполнена. ";
        deque.print();
      }
    } catch (const std::out_of_range& error) {
      std::cout << "Ошибка: " << error.what() << '\n';
    }
  }
}

/**
 * @brief Вводит начальные элементы дека int.
 */
void taskDequeInt() {
  Deque<int> deque;
  const int count = readInt("Сколько целых чисел добавить (минимум 5): ", 5,
                            100);
  for (int i = 0; i < count; ++i) {
    deque.pushBack(readInt("Элемент: ", -1000000000, 1000000000));
  }
  std::cout << "Начальный дек: ";
  deque.print();
  runDequeMenu(deque, [] {
    return readInt("Введите целое число: ", -1000000000, 1000000000);
  });
}

/**
 * @brief Вводит начальные элементы дека string.
 */
void taskDequeString() {
  Deque<std::string> deque;
  const int count = readInt("Сколько строк добавить (минимум 5): ", 5, 100);
  for (int i = 0; i < count; ++i) {
    deque.pushBack(readLine("Строка: "));
  }
  std::cout << "Начальный дек: ";
  deque.print();
  runDequeMenu(deque, [] { return readLine("Введите строку: "); });
}

/**
 * @brief Вводит начальные элементы дека Record.
 */
void taskDequeRecord() {
  Deque<Record> deque;
  const int count = readInt("Сколько записей добавить (минимум 5): ", 5, 100);
  for (int i = 0; i < count; ++i) {
    Record record;
    record.id = readInt("ID: ", 0, 1000000000);
    record.name = readLine("Имя: ");
    deque.pushBack(record);
  }
  std::cout << "Начальный дек: ";
  deque.print();
  runDequeMenu(deque, [] {
    Record record;
    record.id = readInt("ID: ", 0, 1000000000);
    record.name = readLine("Имя: ");
    return record;
  });
}

/**
 * @brief Задание 4: проверяет Deque для int, string и Record.
 */
void taskFour() {
  std::cout << "\n=== ЗАДАНИЕ 4. ШАБЛОННЫЙ КЛАСС Deque ===\n";
  std::cout << "\n--- Дек int ---\n";
  taskDequeInt();
  std::cout << "\n--- Дек string ---\n";
  taskDequeString();
  std::cout << "\n--- Дек Record ---\n";
  taskDequeRecord();

  std::cout << "\nПроверка удаления из пустого дека:\n";
  Deque<int> emptyDeque;
  try {
    emptyDeque.popFront();
  } catch (const std::out_of_range& error) {
    std::cout << "Исключение обработано: " << error.what() << '\n';
  }
}

}  // namespace

/**
 * @brief Главная функция программы.
 * @return Код завершения.
 */
int main() {
  try {
    while (true) {
      std::cout << "\n========================================\n"
                << " ЛАБОРАТОРНАЯ РАБОТА №6 — ВАРИАНТ 6\n"
                << "========================================\n"
                << "1. Задание 1 — Наследование\n"
                << "2. Задание 2 — Полиморфизм\n"
                << "3. Задание 3 — Шаблонная функция lastIndex\n"
                << "4. Задание 4 — Шаблонный класс Deque\n"
                << "5. Выполнить все задания по порядку\n"
                << "0. Выход\n";
      const int choice = readInt("\nВыберите задание: ", 0, 5);
      if (choice == 0) {
        std::cout << "Работа программы завершена.\n";
        break;
      }
      if (choice == 1 || choice == 5) taskOne();
      if (choice == 2 || choice == 5) taskTwo();
      if (choice == 3 || choice == 5) taskThree();
      if (choice == 4 || choice == 5) taskFour();
      if (choice != 5) {
        std::cout << "\nЗадание завершено. Возврат в главное меню.\n";
      } else {
        std::cout << "\nВсе задания выполнены. Возврат в главное меню.\n";
      }
    }
  } catch (const std::exception& error) {
    std::cerr << "\nПрограмма завершена: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
