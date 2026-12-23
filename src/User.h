#pragma once
#include <string>

/**
 * Базовый класс пользователя системы.
 * Хранит учетные данные и проверяет вход по email и паролю.
 */
class User {
protected:
    int id_;
    std::string fullName_;
    std::string email_;
    std::string password_;

public:
    /** Создает пользователя с указанными идентификатором, именем и учетными данными. */
    User(int id, std::string fullName, std::string email, std::string password);
    /** Виртуальный деструктор по умолчанию для корректного удаления наследников. */
    virtual ~User() = default;

    /** Возвращает идентификатор пользователя. */
    int getId() const { return id_; }
    /** Возвращает полное имя пользователя. */
    const std::string& getFullName() const { return fullName_; }
    /** Возвращает email пользователя. */
    const std::string& getEmail() const { return email_; }

    /** Проверяет совпадение email и пароля. */
    bool login(const std::string& email, const std::string& password) const;
    /** Возвращает строковое обозначение роли пользователя. */
    virtual std::string getRole() const { return "User"; }
};

/**
 * Класс покупателя, расширяющий User адресом доставки и балансом.
 */
class Customer : public User {
private:
    std::string address_;
    double balance_;

public:
    /** Создает покупателя с адресом доставки и начальным балансом. */
    Customer(int id, std::string fullName, std::string email, std::string password,
             std::string address, double balance = 0.0);

    /** Возвращает адрес доставки покупателя. */
    const std::string& getAddress() const { return address_; }
    /** Возвращает текущий баланс покупателя. */
    double getBalance() const { return balance_; }

    /** Пополняет баланс на положительную сумму. */
    void topUpBalance(double amount);
    /** Списывает средства с баланса при достаточном остатке. */
    bool withdrawBalance(double amount);
    /** Возвращает роль "Customer". */
    std::string getRole() const override { return "Customer"; }
};

/**
 * Класс администратора, расширяющий User табельным номером сотрудника.
 */
class Admin : public User {
private:
    int employeeNumber_;

public:
    /** Создает администратора и сохраняет его табельный номер. */
    Admin(int id, std::string fullName, std::string email, std::string password,
          int employeeNumber);

    /** Возвращает табельный номер администратора. */
    int getEmployeeNumber() const { return employeeNumber_; }
    /** Возвращает роль "Admin". */
    std::string getRole() const override { return "Admin"; }
};
