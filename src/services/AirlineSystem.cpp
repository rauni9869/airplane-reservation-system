#include <iostream>
#include <limits>
#include <vector>
#include <memory>

#include "services/AirlineSystem.h"
#include "utils/InputUtils.h"
#include "services/DataInitializer.h"

using namespace std;

AirlineSystem::AirlineSystem()
    : database(),
      userManager(database),
      flightManager(database),
      bookingManager(database),
      currentUser(nullptr) {

    // Load flights that are already stored in SQLite
    flightManager.loadFlightsFromDatabase();
    // bookingManager.loadBookingsFromDatabase();

    cout << "\nDEBUG: Flights loaded:\n";

    flightManager.displayAllFlights();
}

void AirlineSystem::showMainMenu() {

    cout << "\n";
    cout << "====================================\n";
    cout << "     AIRLINE RESERVATION SYSTEM     \n";
    cout << "====================================\n";

    cout << "1. Register\n";
    cout << "2. Login\n";
    cout << "3. Exit\n";

    cout << "Enter choice: ";
}

void AirlineSystem::registerUser() {

    string name;
    string email;
    string password;

    cout << "\n===== REGISTER =====\n";

    cout << "Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    cout << "Email: ";
    getline(cin, email);

    cout << "Password: ";
    password = getHiddenPassword();

    userManager.registerCustomer(
        name,
        email,
        password
    );
}

void AirlineSystem::loginUser() {

    string email;
    string password;

    cout << "\n===== LOGIN =====\n";

    cout << "Email: ";
    cin >> email;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Password: ";
    password = getHiddenPassword();

    currentUser =
        userManager.login(
            email,
            password
        );

    if (currentUser == nullptr) {
        return;
    }

    UserRole role =
        currentUser->getRole();

    if (role == UserRole::CUSTOMER) {
        customerMenu();
    }
    else if (role == UserRole::ADMIN) {
        adminMenu();
    }
    else if (role == UserRole::EMPLOYEE) {
        employeeMenu();
    }
}

void AirlineSystem::run() {

    bool running = true;

    while (running) {

        showMainMenu();

        int choice;
        cin >> choice;

        switch (choice) {

            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                running = false;
                break;

            default:
                cout << "Invalid choice.\n";
        }
    }

    cout << "\nThank you for using the system!\n";
}

void AirlineSystem::customerMenu() {

    bool loggedIn = true;

    while (loggedIn && currentUser != nullptr) {

        currentUser->displayMenu();

        int choice;
        cin >> choice;

        switch (choice) {

            case 1:
                searchFlights();
                break;

            case 2:
                bookFlight();
                break;

            case 3:
                viewMyBookings();
                break;

            case 4:
                cancelBooking();
                break;

            case 5:
                logout();
                loggedIn = false;
                break;

            default:
                cout << "Invalid choice.\n";
        }
    }
}

void AirlineSystem::adminMenu() {

    bool loggedIn = true;

    while (loggedIn && currentUser != nullptr) {

        currentUser->displayMenu();

        int choice;
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Add flight coming soon...\n";
                break;

            case 2:
                cout << "Remove flight coming soon...\n";
                break;

            case 3:
                cout << "Update flight coming soon...\n";
                break;

            case 4:
                cout << "Add aircraft coming soon...\n";
                break;

            case 5:
                bookingManager.displayAllBookings();
                break;

            case 6:
                logout();
                loggedIn = false;
                break;

            default:
                cout << "Invalid choice.\n";
        }
    }
}

void AirlineSystem::employeeMenu() {

    bool loggedIn = true;

    while (loggedIn && currentUser != nullptr) {

        currentUser->displayMenu();

        int choice;
        cin >> choice;

        switch (choice) {

            case 1:
                flightManager.displayAllFlights();
                break;

            case 2:
                cout << "Passenger management coming soon...\n";
                break;

            case 3:
                bookingManager.displayAllBookings();
                break;

            case 4:
                cout << "Check-in coming soon...\n";
                break;

            case 5:
                logout();
                loggedIn = false;
                break;

            default:
                cout << "Invalid choice.\n";
        }
    }
}

void AirlineSystem::logout() {

    currentUser = nullptr;

    cout << "\nLogged out successfully.\n";
}

void AirlineSystem::searchFlights() {

    string source;
    string destination;

    cout << "\n===== SEARCH FLIGHTS =====\n";

    cout << "Source airport code: ";
    cin >> source;

    cout << "Destination airport code: ";
    cin >> destination;

    vector<Flight*> flights =
        flightManager.searchFlights(
            source,
            destination
        );

    if (flights.empty()) {

        cout << "\nNo flights found.\n";

        return;
    }

    cout << "\n===== AVAILABLE FLIGHTS =====\n";

    for (Flight* flight : flights) {

        flight->displayFlight();

        cout << endl;
    }
}

void AirlineSystem::bookFlight() {

    // --------------------------------
    // Select Flight
    // --------------------------------

    string flightNumber;

    cout << "\n===== BOOK FLIGHT =====\n";

    cout << "Enter flight number: ";
    cin >> flightNumber;

    Flight* flight =
        flightManager.getFlight(flightNumber);

    if (flight == nullptr) {

        cout << "Flight not found.\n";
        return;
    }


    // --------------------------------
    // Display Selected Flight
    // --------------------------------

    cout << "\n===== SELECTED FLIGHT =====\n";

    flight->displayFlight();


    // --------------------------------
    // Get Aircraft
    // --------------------------------

    Aircraft* aircraft =
        flight->getAircraft().get();

    if (aircraft == nullptr) {

        cout << "Aircraft information unavailable.\n";
        return;
    }


    // --------------------------------
    // Display Seats
    // --------------------------------

    cout << "\n===== AVAILABLE SEATS =====\n";

    aircraft->displayAircraft();


    // --------------------------------
    // Select Seat
    // --------------------------------

    string seatNumber;

    cout << "\nEnter seat number: ";
    cin >> seatNumber;

    Seat* seat =
        aircraft->getSeat(seatNumber);

    if (seat == nullptr) {

        cout << "Seat does not exist.\n";
        return;
    }

    if (seat->isOccupied()) {

        cout << "Seat is already occupied.\n";
        return;
    }

    cout << "Seat " << seatNumber
         << " is available.\n";


    // --------------------------------
    // Passenger Details
    // --------------------------------

    string passengerName;
    int age;
    string gender;
    string passportNumber;

    cout << "\n===== PASSENGER DETAILS =====\n";

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );

    cout << "Passenger name: ";
    getline(cin, passengerName);

    cout << "Age: ";
    cin >> age;

    cout << "Gender: ";
    cin >> gender;

    cout << "Passport number: ";
    cin >> passportNumber;


    // --------------------------------
    // Create Passenger
    // --------------------------------

    // Temporary ID for now.
    // We will introduce a proper
    // PassengerManager later.

    static int nextPassengerId = 1001;

    Passenger passenger(
        nextPassengerId++,
        passengerName,
        age,
        gender,
        passportNumber
    );


    // --------------------------------
    // Calculate Fare
    // --------------------------------

    double fare =
        calculateFare(
            flight,
            seat
        );

    cout << "\nTotal fare: ₹"
         << fare
         << endl;


    // --------------------------------
    // Confirm Booking
    // --------------------------------

    char confirm;

    cout << "Confirm booking? (Y/N): ";
    cin >> confirm;

    if (confirm != 'Y' &&
        confirm != 'y') {

        cout << "Booking cancelled.\n";
        return;
    }


    // --------------------------------
    // Make Sure Current User
    // Is a Customer
    // --------------------------------

    Customer* customer =
        dynamic_cast<Customer*>(currentUser);

    if (customer == nullptr) {

        cout << "Only customers can book flights.\n";
        return;
    }


    // --------------------------------
    // Create Booking
    // --------------------------------

    Booking* booking =
        bookingManager.createBooking(
            customer,
            flight,
            passenger,
            seatNumber,
            fare
        );


    // --------------------------------
    // Display Confirmation
    // --------------------------------

    if (booking != nullptr) {

        cout << "\n====================================\n";
        cout << "       BOOKING CONFIRMED\n";
        cout << "====================================\n";

        booking->displayBooking();
    }
}

double AirlineSystem::calculateFare(
    Flight* flight,
    Seat* seat) {

    if (flight == nullptr ||
        seat == nullptr) {

        return 0;
    }

    if (seat->getSeatClass()
        == SeatClass::BUSINESS) {

        return 10000;
    }

    return 5000;
}

void AirlineSystem::viewMyBookings() {

    if (currentUser == nullptr) {
        cout << "No user is logged in.\n";
        return;
    }

    Customer* customer =
        dynamic_cast<Customer*>(currentUser);

    if (customer == nullptr) {
        cout << "Only customers can view their bookings.\n";
        return;
    }

    vector<Booking*> bookings =
        bookingManager.getCustomerBookings(
            customer->getUserId()
        );

    if (bookings.empty()) {

        cout << "\nYou have no bookings.\n";
        return;
    }

    cout << "\n====================================\n";
    cout << "          MY BOOKINGS\n";
    cout << "====================================\n";

    for (Booking* booking : bookings) {

        if (booking != nullptr) {
            booking->displayBooking();
        }
    }
}

void AirlineSystem::cancelBooking() {

    if (currentUser == nullptr) {
        cout << "No user is logged in.\n";
        return;
    }

    Customer* customer =
        dynamic_cast<Customer*>(currentUser);

    if (customer == nullptr) {
        cout << "Only customers can cancel bookings.\n";
        return;
    }

    vector<Booking*> bookings =
        bookingManager.getCustomerBookings(
            customer->getUserId()
        );

    if (bookings.empty()) {

        cout << "\nYou have no bookings to cancel.\n";
        return;
    }

    cout << "\n===== YOUR BOOKINGS =====\n";

    for (Booking* booking : bookings) {

        if (booking != nullptr) {

            cout << "Booking ID: "
                 << booking->getBookingId();

            cout << " | Passenger: "
                 << booking->getPassenger().getName();

            cout << " | Status: ";

            if (booking->getStatus()
                == BookingStatus::CONFIRMED) {

                cout << "CONFIRMED";
            }
            else {

                cout << "CANCELLED";
            }

            cout << endl;
        }
    }

    string bookingId;

    cout << "\nEnter Booking ID to cancel: ";
    cin >> bookingId;

    // Make sure booking belongs to this customer

    Booking* selectedBooking =
        bookingManager.getBooking(bookingId);

    if (selectedBooking == nullptr) {

        cout << "Booking not found.\n";
        return;
    }

    if (selectedBooking->getCustomer()
        != customer) {

        cout << "You cannot cancel another customer's booking.\n";
        return;
    }

    if (selectedBooking->getStatus()
        == BookingStatus::CANCELLED) {

        cout << "Booking is already cancelled.\n";
        return;
    }

    char confirm;

    cout << "Are you sure you want to cancel "
         << bookingId
         << "? (Y/N): ";

    cin >> confirm;

    if (confirm != 'Y' &&
        confirm != 'y') {

        cout << "Cancellation aborted.\n";
        return;
    }

    bool success =
        bookingManager.cancelBooking(
            bookingId
        );

    if (success) {

        cout << "\nBooking cancelled successfully.\n";
        cout << "Your seat has been released.\n";
    }
}