#include <iostream>

#include "models/Customer.h"

using namespace std;

Customer::Customer(
    int userId,
    string name,
    string email,
    string password
)
    : User(
        userId,
        name,
        email,
        password
    ) {
}

void Customer::displayMenu() {

    cout << "\n===== CUSTOMER MENU =====\n";

    cout << "1. Search Flights\n";
    cout << "2. Book Flight\n";
    cout << "3. View Bookings\n";
    cout << "4. Cancel Booking\n";
    cout << "5. Logout\n";
}

UserRole Customer::getRole() const {

    return UserRole::CUSTOMER;
}