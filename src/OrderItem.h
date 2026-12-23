#pragma once
#include "Product.h"

class OrderItem {
private:
    const Product& product_;
    int quantity_;
    double priceAtPurchase_;

public:
    OrderItem(const Product& product, int quantity);

    const Product& getProduct() const { return product_; }
    int getQuantity() const { return quantity_; }
    double getPriceAtPurchase() const { return priceAtPurchase_; }

    double getSubtotal() const;
};
