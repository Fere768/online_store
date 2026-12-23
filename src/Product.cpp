#include "Product.h"
#include <utility>

/** Инициализирует поля товара и защищает цену и остаток от отрицательных значений. */
Product::Product(int id, std::string name, std::string category, double price, int stock)
    : id_(id),
      name_(std::move(name)),
      category_(std::move(category)),
      price_(price >= 0.0 ? price : 0.0),
      stock_(stock >= 0 ? stock : 0) {}

/** Проверяет корректность цены и перезаписывает price_. */
void Product::setPrice(double newPrice) {
    if (newPrice >= 0.0) {
        price_ = newPrice;
    }
}

/** Списывает количество со склада при валидном запросе и достаточном остатке. */
bool Product::reserveStock(int quantity) {
    if (quantity <= 0 || stock_ < quantity) {
        return false;
    }
    stock_ -= quantity;
    return true;
}

/** Увеличивает остаток на складе при положительном значении quantity. */
void Product::releaseStock(int quantity) {
    if (quantity > 0) {
        stock_ += quantity;
    }
}
