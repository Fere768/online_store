#include <iostream>
#include "Store.h"
#include "Types.h"

int main() {
    Store& store = Store::instance();

    Customer* customer = store.registerCustomer(
        1, "Ivan Petrov", "ivan@example.com", "secret123",
        "Lenina 10", 5000.0
    );
    store.registerAdmin(2, "Anna Smirnova", "admin@example.com", "admin123", 101);

    store.addProduct(Product(10, "Keyboard", "Peripherals", 1500.0, 10));
    store.addProduct(Product(11, "Mouse", "Peripherals", 900.0, 20));
    store.addPickupPoint(PickupPoint(1, "Pushkina 5", "09:00-21:00"));

    User* loggedIn = store.authenticate("ivan@example.com", "secret123");
    if (!loggedIn) {
        std::cerr << "Auth failed\n";
        return 1;
    }
    std::cout << "Logged in: " << loggedIn->getFullName()
              << " (" << loggedIn->getRole() << ")\n";

    Product* keyboard = store.findProductById(10);
    Product* mouse = store.findProductById(11);
    if (!keyboard || !mouse || !keyboard->reserveStock(1) || !mouse->reserveStock(2)) {
        std::cerr << "Stock reservation failed\n";
        return 1;
    }

    Order* order = store.createOrder(100, *customer, 1);
    order->addItem(*keyboard, 1);
    order->addItem(*mouse, 2);

    std::cout << "Order #" << order->getId()
              << " total: " << order->getTotalAmount()
              << ", status: " << toString(order->getStatus()) << "\n";

    if (!order->pay()) {
        std::cerr << "Payment failed\n";
        return 1;
    }
    std::cout << "Paid. Status: " << toString(order->getStatus())
              << ", balance: " << customer->getBalance() << "\n";

    order->markInPickupPoint();
    std::cout << "Status: " << toString(order->getStatus()) << "\n";

    PickupPoint* point = store.findPickupPointById(1);
    if (point && point->issueOrder(*order)) {
        std::cout << "Issued. Status: " << toString(order->getStatus()) << "\n";
    }

    // Edge-case checks: refund completed order and verify insufficient balance guard
    if (order->refund()) {
        std::cout << "Refunded. Status: " << toString(order->getStatus())
                  << ", balance: " << customer->getBalance() << "\n";
    }

    Order* expensiveOrder = store.createOrder(101, *customer, 1);
    expensiveOrder->addItem(*keyboard, 10); // 15000 > 5000
    std::cout << "Expensive order pay result: "
              << (expensiveOrder->pay() ? "OK" : "REJECTED") << "\n";

    return 0;
}
