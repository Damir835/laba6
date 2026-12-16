#include "delivery.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

Delivery::Delivery(const std::string& name) : name_(name) {
  if (name.empty()) {
    throw std::invalid_argument("Название не может быть пустым.");
  }
}

const std::string& Delivery::getName() const { return name_; }

void Delivery::printName() const { std::cout << "Название: " << name_ << '\n'; }

CourierDelivery::CourierDelivery(const std::string& name, double distance,
                                 double price, double fee)
    : Delivery(name), distance_(distance), price_(price), fee_(fee) {}

double CourierDelivery::value() const { return distance_ * price_ + fee_; }

void CourierDelivery::print() const {
  std::cout << "\nТип: курьерская доставка\n";
  printName();
  std::cout << "Расстояние: " << distance_ << " км\n"
            << "Тариф: " << price_ << " руб./км\n"
            << "Сбор: " << fee_ << " руб.\n"
            << "Стоимость: " << std::fixed << std::setprecision(2) << value()
            << " руб.\n";
}

PostalDelivery::PostalDelivery(const std::string& name, double mass,
                               double price)
    : Delivery(name), mass_(mass), price_(price) {}

double PostalDelivery::value() const { return mass_ * price_; }

void PostalDelivery::print() const {
  std::cout << "\nТип: почтовая доставка\n";
  printName();
  std::cout << "Масса: " << mass_ << " кг\n"
            << "Тариф: " << price_ << " руб./кг\n"
            << "Стоимость: " << std::fixed << std::setprecision(2) << value()
            << " руб.\n";
}

ExpressDelivery::ExpressDelivery(const std::string& name, double distance,
                                 double price, double fee)
    : Delivery(name), distance_(distance), price_(price), fee_(fee) {}

double ExpressDelivery::value() const {
  return 1.5 * distance_ * price_ + fee_;
}

void ExpressDelivery::print() const {
  std::cout << "\nТип: экспресс-доставка\n";
  printName();
  std::cout << "Расстояние: " << distance_ << " км\n"
            << "Тариф: " << price_ << " руб./км\n"
            << "Сбор: " << fee_ << " руб.\n"
            << "Стоимость: " << std::fixed << std::setprecision(2) << value()
            << " руб.\n";
}
