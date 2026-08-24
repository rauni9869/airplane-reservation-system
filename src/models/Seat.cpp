#include <iostream>

#include "models/Seat.h"

using namespace std;

Seat::Seat(string seatNumber, SeatClass seatClass)
    : seatNumber(seatNumber),
      seatClass(seatClass),
      occupied(false) {}

string Seat::getSeatNumber() const {
    return seatNumber;
}

SeatClass Seat::getSeatClass() const {
    return seatClass;
}

bool Seat::isOccupied() const {
    return occupied;
}

void Seat::occupy() {
    occupied = true;
}

void Seat::release() {
    occupied = false;
}

void Seat::displaySeat() const {

    cout << seatNumber << " - ";

    if (seatClass == SeatClass::ECONOMY) {
        cout << "Economy";
    }
    else if (seatClass == SeatClass::BUSINESS) {
        cout << "Business";
    }
    else {
        cout << "First Class";
    }

    cout << " - ";

    if (occupied) {
        cout << "Occupied";
    }
    else {
        cout << "Available";
    }

    cout << endl;
}