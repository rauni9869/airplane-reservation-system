#include <iostream>

#include "models/Booking.h"

using namespace std;

Booking::Booking(string bookingId,
                 Customer* customer,
                 Flight* flight,
                 const Passenger& passenger,
                 Seat* seat,
                 double amount)
    : bookingId(bookingId),
      customer(customer),
      flight(flight),
      passenger(passenger),
      seat(seat),
      amount(amount),
      status(BookingStatus::CONFIRMED) {}

string Booking::getBookingId() const {
    return bookingId;
}

Customer* Booking::getCustomer() const {
    return customer;
}

Flight* Booking::getFlight() const {
    return flight;
}

Passenger Booking::getPassenger() const {
    return passenger;
}

Seat* Booking::getSeat() const {
    return seat;
}

double Booking::getAmount() const {
    return amount;
}

BookingStatus Booking::getStatus() const {
    return status;
}

void Booking::cancel() {

    if (status == BookingStatus::CANCELLED) {
        return;
    }

    status = BookingStatus::CANCELLED;

    if (seat != nullptr) {
        seat->release();
    }
}

void Booking::displayBooking() const {

    cout << "\n================================\n";
    cout << "          BOOKING DETAILS\n";
    cout << "================================\n";

    cout << "Booking ID: "
         << bookingId << endl;

    cout << "Passenger: "
         << passenger.getName() << endl;

    if (flight != nullptr) {

        cout << "Flight: "
             << flight->getFlightNumber()
             << endl;

        cout << "Route: "
             << flight->getSource().getAirportCode()
             << " -> "
             << flight->getDestination().getAirportCode()
             << endl;

        cout << "Departure: "
             << flight->getDepartureTime()
             << endl;
    }

    if (seat != nullptr) {

        cout << "Seat: "
             << seat->getSeatNumber()
             << endl;
    }

    cout << "Amount: ₹"
         << amount << endl;

    cout << "Status: ";

    if (status == BookingStatus::CONFIRMED) {
        cout << "CONFIRMED";
    }
    else {
        cout << "CANCELLED";
    }

    cout << endl;

    cout << "================================\n";
}