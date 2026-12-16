#ifndef LAB6_VARIANT6_DELIVERY_H_
#define LAB6_VARIANT6_DELIVERY_H_

#include <string>

/**
 * @brief Базовый класс доставки.
 */
class Delivery {
 public:
  /**
   * @brief Создаёт доставку с названием.
   * @param name Название доставки.
   */
  explicit Delivery(const std::string& name);

  /**
   * @brief Виртуальный деструктор.
   */
  virtual ~Delivery() = default;

  /**
   * @brief Возвращает название доставки.
   * @return Название.
   */
  const std::string& getName() const;

  /**
   * @brief Вычисляет стоимость доставки.
   * @return Стоимость.
   */
  virtual double value() const = 0;

  /**
   * @brief Выводит сведения о доставке.
   */
  virtual void print() const = 0;

 protected:
  /**
   * @brief Выводит общее название.
   */
  void printName() const;

 private:
  std::string name_;
};

/**
 * @brief Курьерская доставка: расстояние * тариф + сбор.
 */
class CourierDelivery : public Delivery {
 public:
  /**
   * @brief Создаёт курьерскую доставку.
   */
  CourierDelivery(const std::string& name, double distance, double price,
                  double fee);
  double value() const override;
  void print() const override;

 private:
  double distance_;
  double price_;
  double fee_;
};

/**
 * @brief Почтовая доставка: масса * тариф.
 */
class PostalDelivery : public Delivery {
 public:
  /**
   * @brief Создаёт почтовую доставку.
   */
  PostalDelivery(const std::string& name, double mass, double price);
  double value() const override;
  void print() const override;

 private:
  double mass_;
  double price_;
};

/**
 * @brief Экспресс-доставка: 1.5 * расстояние * тариф + сбор.
 */
class ExpressDelivery : public Delivery {
 public:
  /**
   * @brief Создаёт экспресс-доставку.
   */
  ExpressDelivery(const std::string& name, double distance, double price,
                  double fee);
  double value() const override;
  void print() const override;

 private:
  double distance_;
  double price_;
  double fee_;
};

#endif  // LAB6_VARIANT6_DELIVERY_H_
