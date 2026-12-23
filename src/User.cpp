#include "User.h"
#include <utility>

User::User(int id, std::string fullName, std::string email, std::string password)
    : id_(id),
      fullName_(std::move(fullName)),
      email_(std::move(email)),
      password_(std::move(password)) {}

bool User::login(const std::string& email, const std::string& password) const {
    return email_ == email && password_ == password;
}

Customer::Customer(int id, std::string fullName, std::string email, std::string password,
                   std::string address, double balance)
    : User(id, std::move(fullName), std::move(email), std::move(password)),
      address_(std::move(address)),
      balance_(balance) {}

void Customer::topUpBalance(double amount) {
    if (amount > 0.0) {
        balance_ += amount;
    }
}

bool Customer::withdrawBalance(double amount) {
    if (amount <= 0.0 || balance_ < amount) {
        return false;
    }
    balance_ -= amount;
    return true;
}

Admin::Admin(int id, std::string fullName, std::string email, std::string password,
             int employeeNumber)
    : User(id, std::move(fullName), std::move(email), std::move(password)),
      employeeNumber_(employeeNumber) {}
