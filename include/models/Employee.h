#pragma once

#include "models/user.h"

class Employee : public User {
public:
    Employee(int userId,
             string name,
             string email,
             string password);

    void displayMenu() override;

    UserRole getRole() const override;
};