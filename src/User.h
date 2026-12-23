#pragma once
#include <string>

class User {
protected:
    int id_;
    std::string fullName_;
    std::string email_;
    std::string password_;

public:
    User(int id, std::string fullName, std::string email, std::string password);
    virtual ~User() = default;

    int getId() const { return id_; }
    const std::string& getFullName() const { return fullName_; }
    const std::string& getEmail() const { return email_; }

    bool login(const std::string& email, const std::string& password) const;
    virtual std::string getRole() const { return "User"; }
};

class Customer : public User {
private:
    std::string address_;
    double balance_;

public:
    Customer(int id, std::string fullName, std::string email, std::string password,
             std::string address, double balance = 0.0);

    const std::string& getAddress() const { return address_; }
    double getBalance() const { return balance_; }

    void topUpBalance(double amount);
    bool withdrawBalance(double amount);
    std::string getRole() const override { return "Customer"; }
};

class Admin : public User {
private:
    int employeeNumber_;

public:
    Admin(int id, std::string fullName, std::string email, std::string password,
          int employeeNumber);

    int getEmployeeNumber() const { return employeeNumber_; }
    std::string getRole() const override { return "Admin"; }
};
