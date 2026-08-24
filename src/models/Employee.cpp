#include <iostream>

#include "models/Employee.h"

using namespace std;

Employee::Employee(int userId,
                   string name,
                   string email,
                   string password)
    : User(userId, name, email, password) {}

void Employee::displayMenu() {
    cout << "\n===== EMPLOYEE MENU =====\n";
    cout << "1. View Flights\n";
    cout << "2. View Passengers\n";
    cout << "3. View Bookings\n";
    cout << "4. Check-in Passenger\n";
    cout << "5. Logout\n";
}

UserRole Employee::getRole() const {
    return UserRole::EMPLOYEE;
}