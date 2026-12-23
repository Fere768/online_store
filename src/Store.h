#pragma once
#include <memory>
#include <string>
#include <vector>
#include "User.h"
#include "Product.h"
#include "Order.h"
#include "PickupPoint.h"

class Store {
private:
    std::vector<std::unique_ptr<User>> users_;
    std::vector<Product> products_;
    std::vector<PickupPoint> pickupPoints_;
    std::vector<Order> orders_;

    Store() = default;

public:
    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;

    static Store& instance();

    Customer* registerCustomer(int id, std::string fullName, std::string email,
                               std::string password, std::string address, double balance = 0.0);
    Admin* registerAdmin(int id, std::string fullName, std::string email,
                         std::string password, int employeeNumber);
    User* authenticate(const std::string& email, const std::string& password);

    void addProduct(const Product& product);
    Product* findProductById(int productId);
    const std::vector<Product>& getProducts() const { return products_; }

    void addPickupPoint(const PickupPoint& point);
    PickupPoint* findPickupPointById(int pointId);
    const std::vector<PickupPoint>& getPickupPoints() const { return pickupPoints_; }

    Order* createOrder(int orderId, Customer& customer, int pickupPointId);
    Order* findOrderById(int orderId);
    const std::vector<Order>& getOrders() const { return orders_; }

    void clear();
};
