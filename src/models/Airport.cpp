#include <iostream>

#include "models/Airport.h"

using namespace std;

Airport::Airport(string airportCode,
                 string name,
                 string city,
                 string country)
    : airportCode(airportCode),
      name(name),
      city(city),
      country(country) {}

string Airport::getAirportCode() const {
    return airportCode;
}

string Airport::getName() const {
    return name;
}

string Airport::getCity() const {
    return city;
}

string Airport::getCountry() const {
    return country;
}

void Airport::displayAirport() const {
    cout << airportCode << " - "
         << name << ", "
         << city << ", "
         << country << endl;
}