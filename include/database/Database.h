#pragma once

#include <sqlite3.h>
#include <string>
#include <vector>

class Database {

private:

    sqlite3* db;

public:

    struct FlightRecord {
        std::string flightNumber;
        std::string sourceCode;
        std::string destinationCode;
        std::string departureTime;
        std::string arrivalTime;
        std::string aircraftId;
        std::string status;
    };

    struct BookingRecord {
        std::string bookingId;
        int userId;
        std::string flightNumber;
        std::string passengerName;
        int age;
        std::string gender;
        std::string passportNumber;
        std::string seatNumber;
        double amount;
        std::string status;
    };

    Database();
    ~Database();

    bool execute(const std::string& sql);

    sqlite3* getConnection();

    void createTables();

    bool insertUser(
        const std::string& name,
        const std::string& email,
        const std::string& password,
        const std::string& role
    );

    bool findUser(
        const std::string& email,
        std::string& name,
        std::string& password,
        std::string& role,
        int& id
    );

    bool insertFlight(
        const std::string& flightNumber,
        const std::string& sourceCode,
        const std::string& destinationCode,
        const std::string& departureTime,
        const std::string& arrivalTime,
        const std::string& aircraftId,
        const std::string& status
    );

    bool flightExists(
        const std::string& flightNumber
    );

    std::vector<FlightRecord> getAllFlights();

    std::vector<BookingRecord> getAllBookings();

    bool insertBooking(
        const std::string& bookingId,
        int userId,
        const std::string& flightNumber,
        const std::string& passengerName,
        int age,
        const std::string& gender,
        const std::string& passportNumber,
        const std::string& seatNumber,
        double amount,
        const std::string& status
    );

    bool updateBookingStatus(
        const std::string& bookingId,
        const std::string& status
    );

};