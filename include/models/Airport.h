#pragma once

#include <string>

using namespace std;

class Airport {
private:
    string airportCode;
    string name;
    string city;
    string country;

public:
    Airport(string airportCode,
            string name,
            string city,
            string country);

    string getAirportCode() const;
    string getName() const;
    string getCity() const;
    string getCountry() const;

    void displayAirport() const;
};