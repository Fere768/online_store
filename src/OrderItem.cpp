#include "OrderItem.h"

OrderItem::OrderItem(const Product& product, int quantity)
    : product_(product),
      quantity_(quantity > 0 ? quantity : 0),
      priceAtPurchase_(product.getPrice()) {}

double OrderItem::getSubtotal() const {
    return priceAtPurchase_ * static_cast<double>(quantity_);
}
