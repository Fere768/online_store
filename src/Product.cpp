#include "Product.h"
#include <utility>

Product::Product(int id, std::string name, std::string category, double price, int stock)
    : id_(id),
      name_(std::move(name)),
      category_(std::move(category)),
      price_(price >= 0.0 ? price : 0.0),
      stock_(stock >= 0 ? stock : 0) {}

void Product::setPrice(double newPrice) {
    if (newPrice >= 0.0) {
        price_ = newPrice;
    }
}

bool Product::reserveStock(int quantity) {
    if (quantity <= 0 || stock_ < quantity) {
        return false;
    }
    stock_ -= quantity;
    return true;
}

void Product::releaseStock(int quantity) {
    if (quantity > 0) {
        stock_ += quantity;
    }
}
