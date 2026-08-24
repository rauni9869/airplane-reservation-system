#pragma once

#include "services/UserManager.h"
#include "services/FlightManager.h"
#include "services/BookingManager.h"
#include "database/Database.h"

class AirlineSystem {
private:
    Database database;
    UserManager userManager;
    FlightManager flightManager;
    BookingManager bookingManager;

    User* currentUser;

public:
    AirlineSystem();

    void run();

private:
    void showMainMenu();

    void registerUser();
    void loginUser();

    void customerMenu();
    void adminMenu();
    void employeeMenu();

    void searchFlights();
    void bookFlight();
    void viewMyBookings();
    void cancelBooking();

    double calculateFare(
        Flight* flight,
        Seat* seat
    );

    void logout();
};