#pragma once

#include <string>
#include <vector>

#include "models/Seat.h"

using namespace std;

class Aircraft {
private:
    string aircraftId;
    string model;

    vector<Seat> seats;

public:
    Aircraft(string aircraftId,
             string model);

    string getAircraftId() const;
    string getModel() const;

    void addSeat(const Seat& seat);

    vector<Seat>& getSeats();

    Seat* getSeat(const string& seatNumber);

    void displayAircraft() const;
};