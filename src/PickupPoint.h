#pragma once
#include <string>
#include <vector>

class Order;

class PickupPoint {
private:
    int id_;
    std::string address_;
    std::string schedule_;
    std::vector<int> orderIds_;

public:
    PickupPoint(int id, std::string address, std::string schedule);

    int getId() const { return id_; }
    const std::string& getAddress() const { return address_; }
    const std::string& getSchedule() const { return schedule_; }
    const std::vector<int>& getOrderIds() const { return orderIds_; }

    void registerOrder(int orderId);
    bool issueOrder(Order& order);
};
