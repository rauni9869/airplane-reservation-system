#pragma once

#include <string>

#include "models/Passenger.h"
#include "models/Flight.h"
#include "models/Seat.h"
#include "models/Customer.h"

using namespace std;

enum class BookingStatus {
    CONFIRMED,
    CANCELLED
};

class Booking {
private:
    string bookingId;

    Customer* customer;
    Flight* flight;
    Passenger passenger;
    Seat* seat;

    double amount;

    BookingStatus status;

public:
    Booking(string bookingId,
            Customer* customer,
            Flight* flight,
            const Passenger& passenger,
            Seat* seat,
            double amount);

    string getBookingId() const;

    Customer* getCustomer() const;
    Flight* getFlight() const;
    Passenger getPassenger() const;
    Seat* getSeat() const;

    double getAmount() const;

    BookingStatus getStatus() const;

    void cancel();

    void displayBooking() const;
};