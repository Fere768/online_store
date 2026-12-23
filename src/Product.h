#pragma once
#include <string>

class Product {
private:
    int id_;
    std::string name_;
    std::string category_;
    double price_;
    int stock_;

public:
    Product(int id, std::string name, std::string category, double price, int stock);

    int getId() const { return id_; }
    const std::string& getName() const { return name_; }
    const std::string& getCategory() const { return category_; }
    double getPrice() const { return price_; }
    int getStock() const { return stock_; }

    void setPrice(double newPrice);
    bool reserveStock(int quantity);
    void releaseStock(int quantity);
};
