#pragma once
#include <string>

/**
 * Перечисление возможных статусов заказа в жизненном цикле магазина.
 */
enum class OrderStatus {
    Created,
    Paid,
    InPickupPoint,
    Completed,
    Cancelled,
    Returned
};

/**
 * Преобразует значение OrderStatus в строковое представление для вывода.
 */
inline std::string toString(OrderStatus status) {
    switch (status) {
        case OrderStatus::Created:       return "Created";
        case OrderStatus::Paid:          return "Paid";
        case OrderStatus::InPickupPoint: return "InPickupPoint";
        case OrderStatus::Completed:     return "Completed";
        case OrderStatus::Cancelled:     return "Cancelled";
        case OrderStatus::Returned:      return "Returned";
    }
    return "Unknown";
}
