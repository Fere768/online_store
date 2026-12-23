#pragma once
#include "Product.h"

/**
 * Позиция заказа, связывающая товар, количество и цену на момент покупки.
 */
class OrderItem {
private:
    const Product& product_;
    int quantity_;
    double priceAtPurchase_;

public:
    /** Создает позицию заказа и фиксирует текущую цену товара. */
    OrderItem(const Product& product, int quantity);

    /** Возвращает ссылку на товар. */
    const Product& getProduct() const { return product_; }
    /** Возвращает количество единиц товара в позиции. */
    int getQuantity() const { return quantity_; }
    /** Возвращает цену товара, зафиксированную при оформлении. */
    double getPriceAtPurchase() const { return priceAtPurchase_; }

    /** Вычисляет стоимость позиции с учетом количества. */
    double getSubtotal() const;
};
