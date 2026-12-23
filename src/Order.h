#pragma once
#include <vector>
#include "Types.h"
#include "User.h"
#include "OrderItem.h"

class PickupPoint;

/**
 * Класс заказа интернет-магазина.
 * Хранит позиции заказа, покупателя, пункт выдачи, статус и итоговую сумму.
 */
class Order {
private:
    int id_;
    Customer& customer_;
    const PickupPoint* pickupPoint_;
    std::vector<OrderItem> items_;
    OrderStatus status_;
    double totalAmount_;

public:
    /** Создает новый заказ в статусе Created с нулевой суммой. */
    Order(int id, Customer& customer, const PickupPoint* pickupPoint = nullptr);

    /** Возвращает идентификатор заказа. */
    int getId() const { return id_; }
    /** Возвращает ссылку на покупателя, оформившего заказ. */
    Customer& getCustomer() const { return customer_; }
    /** Возвращает указатель на выбранный пункт выдачи (может быть nullptr). */
    const PickupPoint* getPickupPoint() const { return pickupPoint_; }
    /** Возвращает список позиций заказа. */
    const std::vector<OrderItem>& getItems() const { return items_; }
    /** Возвращает текущий статус заказа. */
    OrderStatus getStatus() const { return status_; }
    /** Возвращает итоговую сумму заказа. */
    double getTotalAmount() const { return totalAmount_; }

    /** Добавляет товар в заказ и пересчитывает сумму, если заказ еще в статусе Created. */
    void addItem(const Product& product, int quantity);
    /** Пересчитывает итоговую сумму заказа по всем позициям. */
    void recalculateTotal();
    /** Оплачивает заказ с баланса покупателя и переводит его в статус Paid. */
    bool pay();
    /** Назначает или обновляет пункт выдачи заказа. */
    void setPickupPoint(const PickupPoint* pickupPoint);
    /** Переводит оплаченный заказ в статус InPickupPoint. */
    void markInPickupPoint();
    /** Завершает выдачу заказа и переводит его в статус Completed. */
    bool complete();
    /** Отменяет заказ; при оплаченном заказе возвращает средства на баланс. */
    bool cancel();
    /** Оформляет возврат завершенного заказа и возвращает средства покупателю. */
    bool refund();
};
