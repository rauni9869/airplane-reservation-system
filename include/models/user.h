#pragma once

#include <string>

using namespace std;

enum class UserRole {
    CUSTOMER,
    ADMIN,
    EMPLOYEE
};

class User {
protected:
    int userId;
    string name;
    string email;
    string password;

public:
    User(int userId,
         string name,
         string email,
         string password);

    virtual void displayMenu() = 0;

    virtual UserRole getRole() const = 0;

    int getUserId() const;
    string getName() const;
    string getEmail() const;

    bool checkPassword(const string& password) const;

    virtual ~User() = default;
};