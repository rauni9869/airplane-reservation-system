#include <iostream>

#include "models/Aircraft.h"

using namespace std;

Aircraft::Aircraft(string aircraftId,
                   string model)
    : aircraftId(aircraftId),
      model(model) {}

string Aircraft::getAircraftId() const {
    return aircraftId;
}

string Aircraft::getModel() const {
    return model;
}

void Aircraft::addSeat(const Seat& seat) {
    seats.push_back(seat);
}

vector<Seat>& Aircraft::getSeats() {
    return seats;
}

Seat* Aircraft::getSeat(const string& seatNumber) {

    for (auto& seat : seats) {

        if (seat.getSeatNumber() == seatNumber) {
            return &seat;
        }
    }

    return nullptr;
}

void Aircraft::displayAircraft() const {

    cout << "\n===== AIRCRAFT =====\n";

    cout << "Aircraft ID: " << aircraftId << endl;
    cout << "Model: " << model << endl;

    cout << "\nSeats:\n";

    for (const auto& seat : seats) {
        seat.displaySeat();
    }
}