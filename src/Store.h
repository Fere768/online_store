#pragma once
#include <memory>
#include <string>
#include <vector>
#include "User.h"
#include "Product.h"
#include "Order.h"
#include "PickupPoint.h"

/**
 * Центральное хранилище магазина (реализация паттерна Singleton).
 * Управляет пользователями, товарами, пунктами выдачи и заказами.
 */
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

    /** Возвращает единственный экземпляр магазина. */
    static Store& instance();

    /** Регистрирует покупателя и возвращает указатель на него. */
    Customer* registerCustomer(int id, std::string fullName, std::string email,
                               std::string password, std::string address, double balance = 0.0);
    /** Регистрирует администратора и возвращает указатель на него. */
    Admin* registerAdmin(int id, std::string fullName, std::string email,
                         std::string password, int employeeNumber);
    /** Выполняет аутентификацию пользователя по email и паролю. */
    User* authenticate(const std::string& email, const std::string& password);

    /** Добавляет товар в каталог магазина. */
    void addProduct(const Product& product);
    /** Ищет товар по идентификатору; возвращает nullptr, если не найден. */
    Product* findProductById(int productId);
    /** Возвращает список всех товаров магазина. */
    const std::vector<Product>& getProducts() const { return products_; }

    /** Добавляет пункт выдачи в магазин. */
    void addPickupPoint(const PickupPoint& point);
    /** Ищет пункт выдачи по идентификатору; возвращает nullptr, если не найден. */
    PickupPoint* findPickupPointById(int pointId);
    /** Возвращает список всех пунктов выдачи. */
    const std::vector<PickupPoint>& getPickupPoints() const { return pickupPoints_; }

    /** Создает заказ, привязывает к ПВЗ при наличии и возвращает указатель на него. */
    Order* createOrder(int orderId, Customer& customer, int pickupPointId);
    /** Ищет заказ по идентификатору; возвращает nullptr, если не найден. */
    Order* findOrderById(int orderId);
    /** Возвращает список всех заказов магазина. */
    const std::vector<Order>& getOrders() const { return orders_; }

    /** Очищает все коллекции заказов, ПВЗ, товаров и пользователей. */
    void clear();
};
