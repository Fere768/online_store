#include "Order.h"
#include "PickupPoint.h"

/** Инициализирует поля заказа и задает начальный статус Created. */
Order::Order(int id, Customer& customer, const PickupPoint* pickupPoint)
    : id_(id),
      customer_(customer),
      pickupPoint_(pickupPoint),
      status_(OrderStatus::Created),
      totalAmount_(0.0) {}

/** Проверяет статус и количество, добавляет позицию и вызывает пересчет. */
void Order::addItem(const Product& product, int quantity) {
    if (status_ != OrderStatus::Created || quantity <= 0) {
        return;
    }
    items_.emplace_back(product, quantity);
    recalculateTotal();
}

/** Суммирует стоимость всех позиций в items_ и обновляет totalAmount_. */
void Order::recalculateTotal() {
    double sum = 0.0;
    for (const auto& item : items_) {
        sum += item.getSubtotal();
    }
    totalAmount_ = sum;
}

/** Проверяет пустоту заказа, списывает баланс покупателя и меняет статус на Paid. */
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

/** Сохраняет новый указатель на пункт выдачи. */
void Order::setPickupPoint(const PickupPoint* pickupPoint) {
    pickupPoint_ = pickupPoint;
}

/** Меняет статус на InPickupPoint только для уже оплаченного заказа. */
void Order::markInPickupPoint() {
    if (status_ == OrderStatus::Paid) {
        status_ = OrderStatus::InPickupPoint;
    }
}

/** Подтверждает выдачу заказа из статуса Paid или InPickupPoint. */
bool Order::complete() {
    if (status_ != OrderStatus::InPickupPoint && status_ != OrderStatus::Paid) {
        return false;
    }
    status_ = OrderStatus::Completed;
    return true;
}

/** Отменяет заказ в статусе Created или Paid, при необходимости возвращая деньги. */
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

/** Возвращает средства за завершенный заказ и переводит его в Returned. */
bool Order::refund() {
    if (status_ != OrderStatus::Completed) {
        return false;
    }
    customer_.topUpBalance(totalAmount_);
    status_ = OrderStatus::Returned;
    return true;
}
