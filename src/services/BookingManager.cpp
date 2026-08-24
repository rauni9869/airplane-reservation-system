#include <iostream>

#include "services/BookingManager.h"
#include "services/UserManager.h"
#include "services/FlightManager.h"

using namespace std;

BookingManager::BookingManager(
    Database& database
)
    : nextBookingNumber(1000),
      database(database) {
}


Booking* BookingManager::createBooking(
    Customer* customer,
    Flight* flight,
    const Passenger& passenger,
    const string& seatNumber,
    double amount
) {

    if (customer == nullptr ||
        flight == nullptr) {

        cout << "Invalid customer or flight.\n";

        return nullptr;
    }


    // =========================================
    // Get aircraft
    // =========================================

    shared_ptr<Aircraft> aircraft =
        flight->getAircraft();

    if (aircraft == nullptr) {

        cout << "Flight has no aircraft.\n";

        return nullptr;
    }


    // =========================================
    // Get seat
    // =========================================

    Seat* seat =
        aircraft->getSeat(seatNumber);

    if (seat == nullptr) {

        cout << "Seat "
             << seatNumber
             << " does not exist.\n";

        return nullptr;
    }


    // =========================================
    // Check seat availability
    // =========================================

    if (seat->isOccupied()) {

        cout << "Seat "
             << seatNumber
             << " is already occupied.\n";

        return nullptr;
    }


    // =========================================
    // Generate booking ID
    // =========================================

    string bookingId =
        "BOOK" +
        to_string(nextBookingNumber++);


    // =========================================
    // Save booking to database
    // =========================================

    bool saved =
        database.insertBooking(
            bookingId,

            customer->getUserId(),

            flight->getFlightNumber(),

            passenger.getName(),

            passenger.getAge(),

            passenger.getGender(),

            passenger.getPassportNumber(),

            seatNumber,

            amount,

            "CONFIRMED"
        );


    if (!saved) {

        cout << "Failed to save booking to database.\n";

        return nullptr;
    }


    // =========================================
    // Occupy seat
    // =========================================

    seat->occupy();


    // =========================================
    // Create in-memory Booking object
    // =========================================

    Booking booking(
        bookingId,
        customer,
        flight,
        passenger,
        seat,
        amount
    );


    bookings.push_back(booking);


    cout << "\nBooking created successfully!\n";

    cout << "Booking ID: "
         << bookingId
         << endl;


    return &bookings.back();
}


Booking* BookingManager::getBooking(
    const string& bookingId
) {

    for (auto& booking : bookings) {

        if (booking.getBookingId()
            == bookingId) {

            return &booking;
        }
    }

    return nullptr;
}


bool BookingManager::cancelBooking(
    const string& bookingId
) {

    Booking* booking =
        getBooking(bookingId);


    if (booking == nullptr) {

        cout << "Booking not found.\n";

        return false;
    }


    if (booking->getStatus()
        == BookingStatus::CANCELLED) {

        cout << "Booking is already cancelled.\n";

        return false;
    }


    // =========================================
    // Update database first
    // =========================================

    bool updated =
        database.updateBookingStatus(
            bookingId,
            "CANCELLED"
        );


    if (!updated) {

        cout << "Failed to update booking in database.\n";

        return false;
    }


    // =========================================
    // Update in-memory booking
    // =========================================

    booking->cancel();


    cout << "Booking "
         << bookingId
         << " cancelled successfully.\n";


    return true;
}


vector<Booking*> BookingManager::getCustomerBookings(
    int customerId
) {

    vector<Booking*> result;


    for (auto& booking : bookings) {

        Customer* customer =
            booking.getCustomer();


        if (customer != nullptr &&
            customer->getUserId()
                == customerId) {

            result.push_back(&booking);
        }
    }


    return result;
}


void BookingManager::displayAllBookings() const {

    if (bookings.empty()) {

        cout << "No bookings found.\n";

        return;
    }


    cout << "\n===== ALL BOOKINGS =====\n";


    for (const auto& booking : bookings) {

        booking.displayBooking();
    }
}

void BookingManager::loadBookingsFromDatabase(
    UserManager& userManager,
    FlightManager& flightManager
) {

    bookings.clear();

    vector<Database::BookingRecord> records =
        database.getAllBookings();

    for (const auto& record : records) {

        // =========================================
        // Find Customer
        // =========================================

        User* user =
            userManager.findUserById(record.userId);

        if (user == nullptr) {

            cout << "Could not find user for booking "
                 << record.bookingId << ".\n";

            continue;
        }

        Customer* customer =
            dynamic_cast<Customer*>(user);

        if (customer == nullptr) {

            cout << "User for booking "
                 << record.bookingId
                 << " is not a customer.\n";

            continue;
        }


        // =========================================
        // Find Flight
        // =========================================

        Flight* flight =
            flightManager.getFlight(
                record.flightNumber
            );

        if (flight == nullptr) {

            cout << "Could not find flight "
                 << record.flightNumber
                 << " for booking "
                 << record.bookingId
                 << ".\n";

            continue;
        }


        // =========================================
        // Get Aircraft
        // =========================================

        shared_ptr<Aircraft> aircraft =
            flight->getAircraft();

        if (aircraft == nullptr) {

            cout << "Flight "
                 << record.flightNumber
                 << " has no aircraft.\n";

            continue;
        }


        // =========================================
        // Find Seat
        // =========================================

        Seat* seat =
            aircraft->getSeat(
                record.seatNumber
            );

        if (seat == nullptr) {

            cout << "Could not find seat "
                 << record.seatNumber
                 << " for booking "
                 << record.bookingId
                 << ".\n";

            continue;
        }


        // =========================================
        // Occupy seat if booking is confirmed
        // =========================================

        if (record.status == "CONFIRMED") {

            seat->occupy();
        }


        // =========================================
        // Create Passenger
        // =========================================

        Passenger passenger(
            0,
            record.passengerName,
            record.age,
            record.gender,
            record.passportNumber
        );


        // =========================================
        // Create Booking
        // =========================================

        Booking booking(
            record.bookingId,
            customer,
            flight,
            passenger,
            seat,
            record.amount
        );


        // =========================================
        // Restore cancelled status
        // =========================================

        if (record.status == "CANCELLED") {

            booking.cancel();
        }


        bookings.push_back(booking);


        // =========================================
        // Update booking number
        // =========================================

        if (record.bookingId.rfind("BOOK", 0) == 0) {

            try {

                int number =
                    stoi(
                        record.bookingId.substr(4)
                    );

                if (number >= nextBookingNumber) {

                    nextBookingNumber =
                        number + 1;
                }

            }
            catch (...) {
                // Ignore malformed booking IDs
            }
        }
    }


    cout << "Loaded "
         << bookings.size()
         << " bookings from database.\n";
}