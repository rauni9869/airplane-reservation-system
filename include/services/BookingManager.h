#pragma once

#include <vector>
#include <string>

#include "models/Booking.h"
#include "database/Database.h"

using namespace std;

class UserManager;
class FlightManager;

class BookingManager {
private:
    vector<Booking> bookings;

    int nextBookingNumber;

    Database& database;

public:
    BookingManager(Database& database);

    Booking* createBooking(
        Customer* customer,
        Flight* flight,
        const Passenger& passenger,
        const string& seatNumber,
        double amount
    );

    bool cancelBooking(
        const string& bookingId
    );

    Booking* getBooking(
        const string& bookingId
    );

    vector<Booking*> getCustomerBookings(
        int customerId
    );

    void displayAllBookings() const;

    void loadBookingsFromDatabase(
        UserManager& userManager,
        FlightManager& flightManager
    );
};