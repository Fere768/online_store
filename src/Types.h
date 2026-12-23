#pragma once
#include <string>

enum class OrderStatus {
    Created,
    Paid,
    InPickupPoint,
    Completed,
    Cancelled,
    Returned
};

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
