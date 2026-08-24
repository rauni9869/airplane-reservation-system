#include <iostream>

#include "models/Admin.h"

using namespace std;

Admin::Admin(int userId,
             string name,
             string email,
             string password)
    : User(userId, name, email, password) {}

void Admin::displayMenu() {
    cout << "\n===== ADMIN MENU =====\n";
    cout << "1. Add Flight\n";
    cout << "2. Remove Flight\n";
    cout << "3. Update Flight\n";
    cout << "4. Add Aircraft\n";
    cout << "5. View Bookings\n";
    cout << "6. Logout\n";
}

UserRole Admin::getRole() const {
    return UserRole::ADMIN;
}