#include "Order.h"
#include "PickupPoint.h"

Order::Order(int id, Customer& customer, const PickupPoint* pickupPoint)
    : id_(id),
      customer_(customer),
      pickupPoint_(pickupPoint),
      status_(OrderStatus::Created),
      totalAmount_(0.0) {}

void Order::addItem(const Product& product, int quantity) {
    if (status_ != OrderStatus::Created || quantity <= 0) {
        return;
    }
    items_.emplace_back(product, quantity);
    recalculateTotal();
}

void Order::recalculateTotal() {
    double sum = 0.0;
    for (const auto& item : items_) {
        sum += item.getSubtotal();
    }
    totalAmount_ = sum;
}

bool Order::pay() {
    if (status_ != OrderStatus::Created || items_.empty()) {
        return false;
    }
    recalculateTotal();
    if (!customer_.withdrawBalance(totalAmount_)) {
        return false;
    }
    status_ = OrderStatus::Paid;
    return true;
}

void Order::setPickupPoint(const PickupPoint* pickupPoint) {
    pickupPoint_ = pickupPoint;
}

void Order::markInPickupPoint() {
    if (status_ == OrderStatus::Paid) {
        status_ = OrderStatus::InPickupPoint;
    }
}

bool Order::complete() {
    if (status_ != OrderStatus::InPickupPoint && status_ != OrderStatus::Paid) {
        return false;
    }
    status_ = OrderStatus::Completed;
    return true;
}

bool Order::cancel() {
    if (status_ != OrderStatus::Created && status_ != OrderStatus::Paid) {
        return false;
    }
    if (status_ == OrderStatus::Paid) {
        customer_.topUpBalance(totalAmount_);
    }
    status_ = OrderStatus::Cancelled;
    return true;
}

bool Order::refund() {
    if (status_ != OrderStatus::Completed) {
        return false;
    }
    customer_.topUpBalance(totalAmount_);
    status_ = OrderStatus::Returned;
    return true;
}
