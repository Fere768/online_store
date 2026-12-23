#include "User.h"
#include <utility>

/** Инициализирует базовые данные пользователя. */
User::User(int id, std::string fullName, std::string email, std::string password)
    : id_(id),
      fullName_(std::move(fullName)),
      email_(std::move(email)),
      password_(std::move(password)) {}

/** Проверяет совпадение пары email и пароль. */
bool User::login(const std::string& email, const std::string& password) const {
    return email_ == email && password_ == password;
}

/** Инициализирует покупателя с адресом доставки и начальным балансом. */
Customer::Customer(int id, std::string fullName, std::string email, std::string password,
                   std::string address, double balance)
    : User(id, std::move(fullName), std::move(email), std::move(password)),
      address_(std::move(address)),
      balance_(balance) {}

/** Пополняет баланс покупателя на положительную сумму. */
void Customer::topUpBalance(double amount) {
    if (amount > 0.0) {
        balance_ += amount;
    }
}

/** Списывает средства с баланса при достаточном остатке. */
bool Customer::withdrawBalance(double amount) {
    if (amount <= 0.0 || balance_ < amount) {
        return false;
    }
    balance_ -= amount;
    return true;
}

/** Инициализирует администратора и его табельный номер. */
Admin::Admin(int id, std::string fullName, std::string email, std::string password,
             int employeeNumber)
    : User(id, std::move(fullName), std::move(email), std::move(password)),
      employeeNumber_(employeeNumber) {}
