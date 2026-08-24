#include "services/DataInitializer.h"

#include "models/Airport.h"
#include "models/Aircraft.h"
#include "models/Seat.h"
#include "models/Flight.h"

#include <memory>

using namespace std;

void DataInitializer::initializeFlights(
    FlightManager& flightManager
) {

    // =========================================
    // Airports
    // =========================================

    Airport delhi(
        "DEL",
        "Indira Gandhi International Airport",
        "Delhi",
        "India"
    );

    Airport mumbai(
        "BOM",
        "Chhatrapati Shivaji Maharaj International Airport",
        "Mumbai",
        "India"
    );

    Airport bangalore(
        "BLR",
        "Kempegowda International Airport",
        "Bangalore",
        "India"
    );


    // =========================================
    // Aircraft 1
    // =========================================

    auto aircraft1 =
        make_shared<Aircraft>(
            "AI-A320-01",
            "Airbus A320"
        );

    aircraft1->addSeat(
        Seat("1A", SeatClass::BUSINESS)
    );

    aircraft1->addSeat(
        Seat("1B", SeatClass::BUSINESS)
    );

    aircraft1->addSeat(
        Seat("2A", SeatClass::ECONOMY)
    );

    aircraft1->addSeat(
        Seat("2B", SeatClass::ECONOMY)
    );


    Flight flight1(
        "AI203",
        delhi,
        mumbai,
        "10:30",
        "12:45",
        aircraft1
    );

    flightManager.addFlight(flight1);


    // =========================================
    // Aircraft 2
    // =========================================

    auto aircraft2 =
        make_shared<Aircraft>(
            "AI-A320-02",
            "Airbus A320"
        );

    aircraft2->addSeat(
        Seat("1A", SeatClass::BUSINESS)
    );

    aircraft2->addSeat(
        Seat("1B", SeatClass::BUSINESS)
    );

    aircraft2->addSeat(
        Seat("2A", SeatClass::ECONOMY)
    );

    aircraft2->addSeat(
        Seat("2B", SeatClass::ECONOMY)
    );


    Flight flight2(
        "AI204",
        mumbai,
        delhi,
        "14:00",
        "16:15",
        aircraft2
    );

    flightManager.addFlight(flight2);


    // =========================================
    // Aircraft 3
    // =========================================

    auto aircraft3 =
        make_shared<Aircraft>(
            "AI-A320-03",
            "Airbus A320"
        );

    aircraft3->addSeat(
        Seat("1A", SeatClass::BUSINESS)
    );

    aircraft3->addSeat(
        Seat("1B", SeatClass::BUSINESS)
    );

    aircraft3->addSeat(
        Seat("2A", SeatClass::ECONOMY)
    );

    aircraft3->addSeat(
        Seat("2B", SeatClass::ECONOMY)
    );


    Flight flight3(
        "AI305",
        delhi,
        bangalore,
        "08:00",
        "10:45",
        aircraft3
    );

    flightManager.addFlight(flight3);


    // =========================================
    // Aircraft 4
    // =========================================

    auto aircraft4 =
        make_shared<Aircraft>(
            "AI-A320-04",
            "Airbus A320"
        );

    aircraft4->addSeat(
        Seat("1A", SeatClass::BUSINESS)
    );

    aircraft4->addSeat(
        Seat("1B", SeatClass::BUSINESS)
    );

    aircraft4->addSeat(
        Seat("2A", SeatClass::ECONOMY)
    );

    aircraft4->addSeat(
        Seat("2B", SeatClass::ECONOMY)
    );


    Flight flight4(
        "AI306",
        bangalore,
        delhi,
        "18:00",
        "20:45",
        aircraft4
    );

    flightManager.addFlight(flight4);
}