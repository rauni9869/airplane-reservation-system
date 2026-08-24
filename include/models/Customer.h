#pragma once

#include "models/user.h"

class Customer : public User {
public:
    Customer(int userId,
             string name,
             string email,
             string password);

    void displayMenu() override;

    UserRole getRole() const override;
};