#pragma once

#include <vector>
#include <string>

#include "models/Flight.h"
#include "database/Database.h"

using namespace std;

class FlightManager {
private:
    vector<Flight> flights;
    Database& database;

public:

    FlightManager(Database& database);

    void addFlight(const Flight& flight);

    void loadFlightsFromDatabase();

    bool removeFlight(const string& flightNumber);

    Flight* getFlight(const string& flightNumber);

    vector<Flight*> searchFlights(
        const string& sourceCode,
        const string& destinationCode
    );

    void displayAllFlights() const;

    bool updateFlightStatus(
        const string& flightNumber,
        FlightStatus status
    );

};