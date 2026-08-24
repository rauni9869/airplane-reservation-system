#pragma once

#include "models/user.h"

class Admin : public User {
public:
    Admin(int userId,
          string name,
          string email,
          string password);

    void displayMenu() override;

    UserRole getRole() const override;
};