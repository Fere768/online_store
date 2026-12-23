#pragma once
#include <string>
#include <vector>

class Order;

/**
 * Пункт выдачи заказов (ПВЗ).
 * Хранит адрес, график работы, список привязанных заказов и выдает их клиенту.
 */
class PickupPoint {
private:
    int id_;
    std::string address_;
    std::string schedule_;
    std::vector<int> orderIds_;

public:
    /** Создает пункт выдачи с заданными идентификатором, адресом и расписанием. */
    PickupPoint(int id, std::string address, std::string schedule);

    /** Возвращает идентификатор пункта выдачи. */
    int getId() const { return id_; }
    /** Возвращает адрес пункта выдачи. */
    const std::string& getAddress() const { return address_; }
    /** Возвращает график работы пункта выдачи. */
    const std::string& getSchedule() const { return schedule_; }
    /** Возвращает список идентификаторов зарегистрированных заказов. */
    const std::vector<int>& getOrderIds() const { return orderIds_; }

    /** Регистрирует идентификатор заказа в ПВЗ без дубликатов. */
    void registerOrder(int orderId);
    /** Выдает заказ покупателю, если он в статусе InPickupPoint и привязан к этому ПВЗ. */
    bool issueOrder(Order& order);
};
