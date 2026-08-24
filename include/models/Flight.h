#pragma once

#include <string>
#include <memory>

#include "models/Airport.h"
#include "models/Aircraft.h"

using namespace std;

enum class FlightStatus {
    SCHEDULED,
    DELAYED,
    CANCELLED,
    COMPLETED
};

class Flight {

private:

    string flightNumber;

    Airport source;
    Airport destination;

    string departureTime;
    string arrivalTime;

    shared_ptr<Aircraft> aircraft;

    FlightStatus status;

public:

    Flight(
        string flightNumber,
        const Airport& source,
        const Airport& destination,
        string departureTime,
        string arrivalTime,
        shared_ptr<Aircraft> aircraft
    );

    string getFlightNumber() const;

    Airport getSource() const;
    Airport getDestination() const;

    string getDepartureTime() const;
    string getArrivalTime() const;

    shared_ptr<Aircraft> getAircraft() const;

    FlightStatus getStatus() const;

    void setStatus(FlightStatus status);

    void displayFlight() const;
};