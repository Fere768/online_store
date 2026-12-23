#include "PickupPoint.h"
#include "Order.h"
#include <algorithm>
#include <utility>

/** Инициализирует поля пункта выдачи. */
PickupPoint::PickupPoint(int id, std::string address, std::string schedule)
    : id_(id),
      address_(std::move(address)),
      schedule_(std::move(schedule)) {}

/** Добавляет orderId в список при наличии положительного ID и отсутствии дубля. */
void PickupPoint::registerOrder(int orderId) {
    if (orderId <= 0) {
        return;
    }
    if (std::find(orderIds_.begin(), orderIds_.end(), orderId) == orderIds_.end()) {
        orderIds_.push_back(orderId);
    }
}

/** Проверяет статус и принадлежность заказа ПВЗ, затем завершает выдачу. */
bool PickupPoint::issueOrder(Order& order) {
    if (order.getStatus() != OrderStatus::InPickupPoint) {
        return false;
    }
    if (order.getPickupPoint() != this) {
        return false;
    }
    return order.complete();
}
