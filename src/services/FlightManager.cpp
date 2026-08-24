#include <iostream>

#include "services/FlightManager.h"

using namespace std;


FlightManager::FlightManager(
    Database& database
)
    : database(database) {
}


// ============================================================
// ADD FLIGHT
// ============================================================

void FlightManager::addFlight(
    const Flight& flight
) {

    if (database.flightExists(
            flight.getFlightNumber())) {

        cout << "Flight "
             << flight.getFlightNumber()
             << " already exists in database.\n";

        return;
    }


    string status;

    switch (flight.getStatus()) {

        case FlightStatus::SCHEDULED:
            status = "SCHEDULED";
            break;

        case FlightStatus::DELAYED:
            status = "DELAYED";
            break;

        case FlightStatus::CANCELLED:
            status = "CANCELLED";
            break;

        case FlightStatus::COMPLETED:
            status = "COMPLETED";
            break;
    }


    bool saved =
        database.insertFlight(
            flight.getFlightNumber(),

            flight.getSource()
                .getAirportCode(),

            flight.getDestination()
                .getAirportCode(),

            flight.getDepartureTime(),

            flight.getArrivalTime(),

            flight.getAircraft()
                ->getAircraftId(),

            status
        );


    if (!saved) {

        cout << "Failed to save flight "
             << flight.getFlightNumber()
             << ".\n";

        return;
    }


    flights.push_back(flight);


    cout << "Flight "
         << flight.getFlightNumber()
         << " added successfully.\n";
}


// ============================================================
// REMOVE FLIGHT
// ============================================================

bool FlightManager::removeFlight(
    const string& flightNumber
) {

    for (auto it = flights.begin();
         it != flights.end();
         ++it) {

        if (it->getFlightNumber()
            == flightNumber) {

            flights.erase(it);

            cout << "Flight "
                 << flightNumber
                 << " removed successfully.\n";

            return true;
        }
    }


    cout << "Flight "
         << flightNumber
         << " not found.\n";

    return false;
}


// ============================================================
// GET FLIGHT
// ============================================================

Flight* FlightManager::getFlight(
    const string& flightNumber
) {

    for (auto& flight : flights) {

        if (flight.getFlightNumber()
            == flightNumber) {

            return &flight;
        }
    }

    return nullptr;
}


// ============================================================
// SEARCH FLIGHTS
// ============================================================

vector<Flight*> FlightManager::searchFlights(
    const string& sourceCode,
    const string& destinationCode
) {

    vector<Flight*> result;


    for (auto& flight : flights) {

        if (
            flight.getSource()
                .getAirportCode()
                == sourceCode

            &&

            flight.getDestination()
                .getAirportCode()
                == destinationCode
        ) {

            result.push_back(&flight);
        }
    }


    return result;
}


// ============================================================
// DISPLAY ALL FLIGHTS
// ============================================================

void FlightManager::displayAllFlights() const {

    if (flights.empty()) {

        cout << "No flights available.\n";

        return;
    }


    cout << "\n===== ALL FLIGHTS =====\n";


    for (const auto& flight : flights) {

        flight.displayFlight();
    }
}


// ============================================================
// UPDATE FLIGHT STATUS
// ============================================================

bool FlightManager::updateFlightStatus(
    const string& flightNumber,
    FlightStatus status
) {

    Flight* flight =
        getFlight(flightNumber);


    if (flight == nullptr) {

        cout << "Flight "
             << flightNumber
             << " not found.\n";

        return false;
    }


    flight->setStatus(status);


    cout << "Flight status updated successfully.\n";

    return true;
}


// ============================================================
// LOAD FLIGHTS FROM DATABASE
// ============================================================

void FlightManager::loadFlightsFromDatabase() {

    flights.clear();

    vector<Database::FlightRecord> records =
        database.getAllFlights();

    for (const auto& record : records) {

        Airport source(
            record.sourceCode,
            "",
            "",
            "India"
        );

        if (record.sourceCode == "DEL") {

            source = Airport(
                "DEL",
                "Indira Gandhi International Airport",
                "Delhi",
                "India"
            );

        } else if (record.sourceCode == "BOM") {

            source = Airport(
                "BOM",
                "Chhatrapati Shivaji Maharaj International Airport",
                "Mumbai",
                "India"
            );

        } else if (record.sourceCode == "BLR") {

            source = Airport(
                "BLR",
                "Kempegowda International Airport",
                "Bangalore",
                "India"
            );
        }


        Airport destination(
            record.destinationCode,
            "",
            "",
            "India"
        );

        if (record.destinationCode == "DEL") {

            destination = Airport(
                "DEL",
                "Indira Gandhi International Airport",
                "Delhi",
                "India"
            );

        } else if (record.destinationCode == "BOM") {

            destination = Airport(
                "BOM",
                "Chhatrapati Shivaji Maharaj International Airport",
                "Mumbai",
                "India"
            );

        } else if (record.destinationCode == "BLR") {

            destination = Airport(
                "BLR",
                "Kempegowda International Airport",
                "Bangalore",
                "India"
            );
        }


        auto aircraft =
            make_shared<Aircraft>(
                record.aircraftId,
                "Airbus A320"
            );


        aircraft->addSeat(
            Seat("1A", SeatClass::BUSINESS)
        );

        aircraft->addSeat(
            Seat("1B", SeatClass::BUSINESS)
        );

        aircraft->addSeat(
            Seat("2A", SeatClass::ECONOMY)
        );

        aircraft->addSeat(
            Seat("2B", SeatClass::ECONOMY)
        );


        Flight flight(
            record.flightNumber,
            source,
            destination,
            record.departureTime,
            record.arrivalTime,
            aircraft
        );


        if (record.status == "DELAYED") {

            flight.setStatus(
                FlightStatus::DELAYED
            );

        } else if (record.status == "CANCELLED") {

            flight.setStatus(
                FlightStatus::CANCELLED
            );

        } else if (record.status == "COMPLETED") {

            flight.setStatus(
                FlightStatus::COMPLETED
            );

        } else {

            flight.setStatus(
                FlightStatus::SCHEDULED
            );
        }


        flights.push_back(flight);
    }

    cout << "Loaded "
         << flights.size()
         << " flights from database.\n";
}