#pragma once
#include <string>

/**
 * Класс товара каталога.
 * Хранит идентификатор, название, категорию, цену и доступный остаток на складе.
 */
class Product {
private:
    int id_;
    std::string name_;
    std::string category_;
    double price_;
    int stock_;

public:
    /** Создает товар и нормализует отрицательные цену и остаток в ноль. */
    Product(int id, std::string name, std::string category, double price, int stock);

    /** Возвращает идентификатор товара. */
    int getId() const { return id_; }
    /** Возвращает название товара. */
    const std::string& getName() const { return name_; }
    /** Возвращает категорию товара. */
    const std::string& getCategory() const { return category_; }
    /** Возвращает текущую цену товара. */
    double getPrice() const { return price_; }
    /** Возвращает текущий остаток товара на складе. */
    int getStock() const { return stock_; }

    /** Обновляет цену товара, если новое значение неотрицательно. */
    void setPrice(double newPrice);
    /** Резервирует указанное количество товара при достаточном остатке. */
    bool reserveStock(int quantity);
    /** Возвращает ранее зарезервированный товар обратно на склад. */
    void releaseStock(int quantity);
};
