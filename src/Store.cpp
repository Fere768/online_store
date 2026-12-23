#include "Store.h"
#include <utility>

/** Создает и возвращает статический экземпляр Store (Meyers Singleton). */
Store& Store::instance() {
    static Store instance;
    return instance;
}

/** Создает объект Customer, сохраняет в users_ и возвращает сырой указатель. */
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

/** Создает объект Admin, сохраняет в users_ и возвращает сырой указатель. */
Admin* Store::registerAdmin(int id, std::string fullName, std::string email,
                          std::string password, int employeeNumber) {
    auto admin = std::make_unique<Admin>(
        id, std::move(fullName), std::move(email), std::move(password), employeeNumber
    );
    Admin* rawPtr = admin.get();
    users_.push_back(std::move(admin));
    return rawPtr;
}

/** Перебирает пользователей и возвращает указатель при успешном входе. */
User* Store::authenticate(const std::string& email, const std::string& password) {
    for (const auto& user : users_) {
        if (user && user->login(email, password)) {
            return user.get();
        }
    }
    return nullptr;
}

/** Копирует товар в вектор products_. */
void Store::addProduct(const Product& product) {
    products_.push_back(product);
}

/** Выполняет линейный поиск товара по ID. */
Product* Store::findProductById(int productId) {
    for (auto& product : products_) {
        if (product.getId() == productId) {
            return &product;
        }
    }
    return nullptr;
}

/** Копирует пункт выдачи в вектор pickupPoints_. */
void Store::addPickupPoint(const PickupPoint& point) {
    pickupPoints_.push_back(point);
}

/** Выполняет линейный поиск пункта выдачи по ID. */
PickupPoint* Store::findPickupPointById(int pointId) {
    for (auto& point : pickupPoints_) {
        if (point.getId() == pointId) {
            return &point;
        }
    }
    return nullptr;
}

/** Конструирует Order в orders_ и регистрирует его в найденном ПВЗ. */
Order* Store::createOrder(int orderId, Customer& customer, int pickupPointId) {
    PickupPoint* point = findPickupPointById(pickupPointId);
    orders_.emplace_back(orderId, customer, point);
    Order* created = &orders_.back();
    if (point) {
        point->registerOrder(orderId);
    }
    return created;
}

/** Выполняет линейный поиск заказа по ID. */
Order* Store::findOrderById(int orderId) {
    for (auto& order : orders_) {
        if (order.getId() == orderId) {
            return &order;
        }
    }
    return nullptr;
}

/** Удаляет все сущности из хранилища. */
void Store::clear() {
    orders_.clear();
    pickupPoints_.clear();
    products_.clear();
    users_.clear();
}
