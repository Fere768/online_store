#include "Store.h"
#include <utility>

Store& Store::instance() {
    static Store instance;
    return instance;
}

Customer* Store::registerCustomer(int id, std::string fullName, std::string email,
                                    std::string password, std::string address, double balance) {
    auto customer = std::make_unique<Customer>(
        id, std::move(fullName), std::move(email), std::move(password),
        std::move(address), balance
    );
    Customer* rawPtr = customer.get();
    users_.push_back(std::move(customer));
    return rawPtr;
}

Admin* Store::registerAdmin(int id, std::string fullName, std::string email,
                          std::string password, int employeeNumber) {
    auto admin = std::make_unique<Admin>(
        id, std::move(fullName), std::move(email), std::move(password), employeeNumber
    );
    Admin* rawPtr = admin.get();
    users_.push_back(std::move(admin));
    return rawPtr;
}

User* Store::authenticate(const std::string& email, const std::string& password) {
    for (const auto& user : users_) {
        if (user && user->login(email, password)) {
            return user.get();
        }
    }
    return nullptr;
}

void Store::addProduct(const Product& product) {
    products_.push_back(product);
}

Product* Store::findProductById(int productId) {
    for (auto& product : products_) {
        if (product.getId() == productId) {
            return &product;
        }
    }
    return nullptr;
}

void Store::addPickupPoint(const PickupPoint& point) {
    pickupPoints_.push_back(point);
}

PickupPoint* Store::findPickupPointById(int pointId) {
    for (auto& point : pickupPoints_) {
        if (point.getId() == pointId) {
            return &point;
        }
    }
    return nullptr;
}

Order* Store::createOrder(int orderId, Customer& customer, int pickupPointId) {
    PickupPoint* point = findPickupPointById(pickupPointId);
    orders_.emplace_back(orderId, customer, point);
    Order* created = &orders_.back();
    if (point) {
        point->registerOrder(orderId);
    }
    return created;
}

Order* Store::findOrderById(int orderId) {
    for (auto& order : orders_) {
        if (order.getId() == orderId) {
            return &order;
        }
    }
    return nullptr;
}

void Store::clear() {
    orders_.clear();
    pickupPoints_.clear();
    products_.clear();
    users_.clear();
}
