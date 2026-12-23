#include <cassert>
#include <cmath>
#include <iostream>
#include "Store.h"
#include "Product.h"
#include "Order.h"

namespace {
bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) <= eps;
}
} // namespace

int main() {
    Store& store = Store::instance();
    store.clear();

    Customer* customer = store.registerCustomer(
        1, "Ivan Petrov", "ivan@example.com", "secret", "Main St 1", 5000.0
    );
    assert(customer != nullptr);

    // Тест 1: резервирование и возврат остатков товара
    Product laptop(10, "Laptop", "Electronics", 1500.0, 5);
    assert(laptop.reserveStock(2));
    assert(laptop.getStock() == 3);
    assert(!laptop.reserveStock(10));
    laptop.releaseStock(1);
    assert(laptop.getStock() == 4);

    // Тест 2: оплата заказа и списание баланса
    store.addPickupPoint(PickupPoint(1, "Point A", "09:00-21:00"));
    Order* order = store.createOrder(100, *customer, 1);
    assert(order != nullptr);
    order->addItem(laptop, 2);
    assert(approxEqual(order->getTotalAmount(), 3000.0));
    assert(order->pay());
    assert(order->getStatus() == OrderStatus::Paid);
    assert(approxEqual(customer->getBalance(), 2000.0));

    // Тест 3: выдача и возврат средств
    order->markInPickupPoint();
    assert(order->complete());
    assert(order->refund());
    assert(order->getStatus() == OrderStatus::Returned);
    assert(approxEqual(customer->getBalance(), 5000.0));

    // Тест 4: отказ в оплате при нехватке баланса
    Order* expensive = store.createOrder(101, *customer, 1);
    Product server(20, "Server", "IT", 9000.0, 1);
    expensive->addItem(server, 1);
    assert(!expensive->pay());
    assert(expensive->getStatus() == OrderStatus::Created);

    store.clear();
    std::cout << "All unit tests passed." << std::endl;
    return 0;
}
