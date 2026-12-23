#pragma once
#include <vector>
#include "Types.h"
#include "User.h"
#include "OrderItem.h"

class PickupPoint;

class Order {
private:
    int id_;
    Customer& customer_;
    const PickupPoint* pickupPoint_;
    std::vector<OrderItem> items_;
    OrderStatus status_;
    double totalAmount_;

public:
    Order(int id, Customer& customer, const PickupPoint* pickupPoint = nullptr);

    int getId() const { return id_; }
    Customer& getCustomer() const { return customer_; }
    const PickupPoint* getPickupPoint() const { return pickupPoint_; }
    const std::vector<OrderItem>& getItems() const { return items_; }
    OrderStatus getStatus() const { return status_; }
    double getTotalAmount() const { return totalAmount_; }

    void addItem(const Product& product, int quantity);
    void recalculateTotal();
    bool pay();
    void setPickupPoint(const PickupPoint* pickupPoint);
    void markInPickupPoint();
    bool complete();
    bool cancel();
    bool refund();
};
