#include "OrderItem.h"

/** Сохраняет ссылку на товар, нормализует количество и запоминает цену покупки. */
OrderItem::OrderItem(const Product& product, int quantity)
    : product_(product),
      quantity_(quantity > 0 ? quantity : 0),
      priceAtPurchase_(product.getPrice()) {}

/** Перемножает цену покупки на количество единиц товара. */
double OrderItem::getSubtotal() const {
    return priceAtPurchase_ * static_cast<double>(quantity_);
}
