#include <iostream>

#include "models/Flight.h"

using namespace std;

Flight::Flight(
    string flightNumber,
    const Airport& source,
    const Airport& destination,
    string departureTime,
    string arrivalTime,
    shared_ptr<Aircraft> aircraft
)
    : flightNumber(flightNumber),
      source(source),
      destination(destination),
      departureTime(departureTime),
      arrivalTime(arrivalTime),
      aircraft(aircraft),
      status(FlightStatus::SCHEDULED) {
}

string Flight::getFlightNumber() const {
    return flightNumber;
}

Airport Flight::getSource() const {
    return source;
}

Airport Flight::getDestination() const {
    return destination;
}

string Flight::getDepartureTime() const {
    return departureTime;
}

string Flight::getArrivalTime() const {
    return arrivalTime;
}

shared_ptr<Aircraft> Flight::getAircraft() const {
    return aircraft;
}

FlightStatus Flight::getStatus() const {
    return status;
}

void Flight::setStatus(FlightStatus status) {
    this->status = status;
}

void Flight::displayFlight() const {

    cout << "\n============================\n";

    cout << "Flight: " << flightNumber << endl;

    cout << "From: "
         << source.getAirportCode()
         << " (" << source.getCity() << ")"
         << endl;

    cout << "To: "
         << destination.getAirportCode()
         << " (" << destination.getCity() << ")"
         << endl;

    cout << "Departure: " << departureTime << endl;
    cout << "Arrival: " << arrivalTime << endl;

    if (aircraft != nullptr) {
        cout << "Aircraft: "
             << aircraft->getModel()
             << endl;
    }

    cout << "============================\n";
}