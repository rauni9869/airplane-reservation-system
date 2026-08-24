#include <iostream>

#include "database/Database.h"

using namespace std;

Database::Database()
    : db(nullptr) {

    int result = sqlite3_open(
        "airline.db",
        &db
    );

    if (result != SQLITE_OK) {

        std::cerr << "Failed to open database: "
                  << sqlite3_errmsg(db)
                  << std::endl;

        sqlite3_close(db);

        db = nullptr;

        return;
    }

    std::cout << "Database connected successfully.\n";

    createTables();
}


Database::~Database() {

    if (db != nullptr) {

        sqlite3_close(db);

        db = nullptr;
    }
}


bool Database::execute(
    const string& sql
) {

    if (db == nullptr) {

        return false;
    }

    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db,
        sql.c_str(),
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK) {

        cerr << "Database error: "
             << errorMessage
             << endl;

        sqlite3_free(errorMessage);

        return false;
    }

    return true;
}


sqlite3* Database::getConnection() {

    return db;
}

void Database::createTables() {

    const std::string usersTable = R"(
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            email TEXT NOT NULL UNIQUE,
            password TEXT NOT NULL,
            role TEXT NOT NULL
        );
    )";


    if (!execute(usersTable)) {

        std::cerr << "Failed to create users table.\n";

        return;
    }

    std::cout << "Users table ready.\n";

    const char* flightsTable = R"(
        CREATE TABLE IF NOT EXISTS flights (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            flight_number TEXT UNIQUE NOT NULL,
            source_code TEXT NOT NULL,
            destination_code TEXT NOT NULL,
            departure_time TEXT NOT NULL,
            arrival_time TEXT NOT NULL,
            aircraft_id TEXT NOT NULL,
            status TEXT NOT NULL
        );
    )";

    if (!execute(flightsTable)) {
        std::cerr << "Failed to create flights table.\n";
    }
    else {
        std::cout << "Flights table ready.\n";
    }

    const char* bookingsTable = R"(
        CREATE TABLE IF NOT EXISTS bookings (
            id INTEGER PRIMARY KEY AUTOINCREMENT,

            booking_id TEXT UNIQUE NOT NULL,

            user_id INTEGER NOT NULL,

            flight_number TEXT NOT NULL,

            passenger_name TEXT NOT NULL,
            age INTEGER NOT NULL,
            gender TEXT NOT NULL,
            passport_number TEXT NOT NULL,

            seat_number TEXT NOT NULL,

            amount REAL NOT NULL,

            status TEXT NOT NULL
        );
    )";

    if (!execute(bookingsTable)) {

        std::cerr
            << "Failed to create bookings table.\n";

    }
    else {

        std::cout
            << "Bookings table ready.\n";
    }
    
}

bool Database::insertUser(
    const std::string& name,
    const std::string& email,
    const std::string& password,
    const std::string& role
) {

    const char* sql =
        "INSERT INTO users "
        "(name, email, password, role) "
        "VALUES (?, ?, ?, ?);";

    sqlite3_stmt* statement = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to prepare user insert: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    sqlite3_bind_text(
        statement,
        1,
        name.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        2,
        email.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        3,
        password.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        4,
        role.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    result = sqlite3_step(statement);

    sqlite3_finalize(statement);

    if (result != SQLITE_DONE) {

        std::cerr
            << "Failed to insert user: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    return true;
}

bool Database::findUser(
    const std::string& email,
    std::string& name,
    std::string& password,
    std::string& role,
    int& id
) {

    const char* sql =
        "SELECT id, name, password, role "
        "FROM users "
        "WHERE email = ?;";

    sqlite3_stmt* statement = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to prepare user search: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    result = sqlite3_bind_text(
        statement,
        1,
        email.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to bind email: "
            << sqlite3_errmsg(db)
            << std::endl;

        sqlite3_finalize(statement);

        return false;
    }

    result = sqlite3_step(statement);

    if (result == SQLITE_ROW) {

        id = sqlite3_column_int(
            statement,
            0
        );

        const unsigned char* nameText =
            sqlite3_column_text(
                statement,
                1
            );

        const unsigned char* passwordText =
            sqlite3_column_text(
                statement,
                2
            );

        const unsigned char* roleText =
            sqlite3_column_text(
                statement,
                3
            );

        if (nameText != nullptr) {
            name = reinterpret_cast<const char*>(
                nameText
            );
        }

        if (passwordText != nullptr) {
            password = reinterpret_cast<const char*>(
                passwordText
            );
        }

        if (roleText != nullptr) {
            role = reinterpret_cast<const char*>(
                roleText
            );
        }

        sqlite3_finalize(statement);

        return true;
    }

    if (result != SQLITE_DONE) {

        std::cerr
            << "Database error while finding user: "
            << sqlite3_errmsg(db)
            << std::endl;
    }

    sqlite3_finalize(statement);

    return false;
}

bool Database::flightExists(
    const std::string& flightNumber
) {

    const char* sql =
        "SELECT id "
        "FROM flights "
        "WHERE flight_number = ?;";

    sqlite3_stmt* statement = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to prepare flight lookup: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    sqlite3_bind_text(
        statement,
        1,
        flightNumber.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    result = sqlite3_step(statement);

    bool exists = (result == SQLITE_ROW);

    sqlite3_finalize(statement);

    return exists;
}

bool Database::insertFlight(
    const std::string& flightNumber,
    const std::string& sourceCode,
    const std::string& destinationCode,
    const std::string& departureTime,
    const std::string& arrivalTime,
    const std::string& aircraftId,
    const std::string& status
) {

    const char* sql =
        "INSERT INTO flights "
        "(flight_number, source_code, destination_code, "
        "departure_time, arrival_time, aircraft_id, status) "
        "VALUES (?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* statement = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to prepare flight insert: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    sqlite3_bind_text(
        statement,
        1,
        flightNumber.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        2,
        sourceCode.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        3,
        destinationCode.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        4,
        departureTime.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        5,
        arrivalTime.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        6,
        aircraftId.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        7,
        status.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    result = sqlite3_step(statement);

    sqlite3_finalize(statement);

    if (result != SQLITE_DONE) {

        std::cerr
            << "Failed to insert flight: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    return true;
}

std::vector<Database::FlightRecord>
Database::getAllFlights() {

    std::vector<FlightRecord> flights;

    const char* sql =
        "SELECT flight_number, "
        "source_code, "
        "destination_code, "
        "departure_time, "
        "arrival_time, "
        "aircraft_id, "
        "status "
        "FROM flights "
        "ORDER BY id;";

    sqlite3_stmt* statement = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to prepare flight query: "
            << sqlite3_errmsg(db)
            << std::endl;

        return flights;
    }

    while ((result = sqlite3_step(statement))
           == SQLITE_ROW) {

        FlightRecord flight;

        const unsigned char* value;

        value = sqlite3_column_text(statement, 0);
        if (value != nullptr)
            flight.flightNumber =
                reinterpret_cast<const char*>(value);

        value = sqlite3_column_text(statement, 1);
        if (value != nullptr)
            flight.sourceCode =
                reinterpret_cast<const char*>(value);

        value = sqlite3_column_text(statement, 2);
        if (value != nullptr)
            flight.destinationCode =
                reinterpret_cast<const char*>(value);

        value = sqlite3_column_text(statement, 3);
        if (value != nullptr)
            flight.departureTime =
                reinterpret_cast<const char*>(value);

        value = sqlite3_column_text(statement, 4);
        if (value != nullptr)
            flight.arrivalTime =
                reinterpret_cast<const char*>(value);

        value = sqlite3_column_text(statement, 5);
        if (value != nullptr)
            flight.aircraftId =
                reinterpret_cast<const char*>(value);

        value = sqlite3_column_text(statement, 6);
        if (value != nullptr)
            flight.status =
                reinterpret_cast<const char*>(value);

        flights.push_back(flight);
    }

    if (result != SQLITE_DONE) {

        std::cerr
            << "Error while loading flights: "
            << sqlite3_errmsg(db)
            << std::endl;
    }

    sqlite3_finalize(statement);

    return flights;
}


bool Database::insertBooking(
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
) {

    const char* sql =
        "INSERT INTO bookings "
        "(booking_id, user_id, flight_number, "
        "passenger_name, age, gender, passport_number, "
        "seat_number, amount, status) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* statement = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to prepare booking insert: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    sqlite3_bind_text(
        statement,
        1,
        bookingId.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_int(
        statement,
        2,
        userId
    );

    sqlite3_bind_text(
        statement,
        3,
        flightNumber.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        4,
        passengerName.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_int(
        statement,
        5,
        age
    );

    sqlite3_bind_text(
        statement,
        6,
        gender.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        7,
        passportNumber.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        8,
        seatNumber.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_double(
        statement,
        9,
        amount
    );

    sqlite3_bind_text(
        statement,
        10,
        status.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    result = sqlite3_step(statement);

    sqlite3_finalize(statement);

    if (result != SQLITE_DONE) {

        std::cerr
            << "Failed to insert booking: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    return true;
}


bool Database::updateBookingStatus(
    const std::string& bookingId,
    const std::string& status
) {

    const char* sql =
        "UPDATE bookings "
        "SET status = ? "
        "WHERE booking_id = ?;";

    sqlite3_stmt* statement = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to prepare booking update: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    sqlite3_bind_text(
        statement,
        1,
        status.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        statement,
        2,
        bookingId.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    result = sqlite3_step(statement);

    sqlite3_finalize(statement);

    if (result != SQLITE_DONE) {

        std::cerr
            << "Failed to update booking: "
            << sqlite3_errmsg(db)
            << std::endl;

        return false;
    }

    return true;
}

std::vector<Database::BookingRecord>
Database::getAllBookings() {

    std::vector<BookingRecord> bookings;

    const char* sql =
        "SELECT booking_id, "
        "user_id, "
        "flight_number, "
        "passenger_name, "
        "age, "
        "gender, "
        "passport_number, "
        "seat_number, "
        "amount, "
        "status "
        "FROM bookings "
        "ORDER BY id;";

    sqlite3_stmt* statement = nullptr;

    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK) {

        std::cerr
            << "Failed to prepare booking query: "
            << sqlite3_errmsg(db)
            << std::endl;

        return bookings;
    }

    while ((result = sqlite3_step(statement))
           == SQLITE_ROW) {

        BookingRecord booking;

        const unsigned char* value;

        value = sqlite3_column_text(statement, 0);
        if (value != nullptr) {
            booking.bookingId =
                reinterpret_cast<const char*>(value);
        }

        booking.userId =
            sqlite3_column_int(statement, 1);

        value = sqlite3_column_text(statement, 2);
        if (value != nullptr) {
            booking.flightNumber =
                reinterpret_cast<const char*>(value);
        }

        value = sqlite3_column_text(statement, 3);
        if (value != nullptr) {
            booking.passengerName =
                reinterpret_cast<const char*>(value);
        }

        booking.age =
            sqlite3_column_int(statement, 4);

        value = sqlite3_column_text(statement, 5);
        if (value != nullptr) {
            booking.gender =
                reinterpret_cast<const char*>(value);
        }

        value = sqlite3_column_text(statement, 6);
        if (value != nullptr) {
            booking.passportNumber =
                reinterpret_cast<const char*>(value);
        }

        value = sqlite3_column_text(statement, 7);
        if (value != nullptr) {
            booking.seatNumber =
                reinterpret_cast<const char*>(value);
        }

        booking.amount =
            sqlite3_column_double(statement, 8);

        value = sqlite3_column_text(statement, 9);
        if (value != nullptr) {
            booking.status =
                reinterpret_cast<const char*>(value);
        }

        bookings.push_back(booking);
    }

    if (result != SQLITE_DONE) {

        std::cerr
            << "Error while loading bookings: "
            << sqlite3_errmsg(db)
            << std::endl;
    }

    sqlite3_finalize(statement);

    return bookings;
}