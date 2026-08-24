# ✈️ Airline Reservation System

A **console-based Airline Reservation System** built in **C++17** with **SQLite** for persistent data storage.

The project follows an object-oriented, service-based architecture and supports user authentication, flight management, flight search, seat selection, booking, cancellation, and persistent storage of users, flights, and bookings.

---

## 🚀 Features

### 👤 User Management
- Customer registration and login
- Persistent user storage using SQLite
- Password hashing using OpenSSL SHA-256
- Role-based users:
  - Customer
  - Admin
  - Employee
- Authentication against persisted database records

### ✈️ Flight Management
- Add flights
- Search flights by source and destination
- Display all available flights
- Update flight status
- Remove flights
- Flight data loaded from SQLite on application startup
- Initial flights created only when the database is empty

### 💺 Seat Management
- Aircraft-specific seat configuration
- Business and Economy seat classes
- Seat availability checking
- Seat occupation during booking
- Seat release after cancellation
- Prevents double booking of an occupied seat

### 🎫 Booking Management
- Create bookings for registered customers
- Generate unique booking IDs
- Store passenger information
- Calculate and store booking fare
- View customer bookings
- Cancel bookings
- Persist booking status in SQLite
- Restore bookings from the database when the application starts

### 🗄️ Database Persistence
SQLite is used to persist application data across program executions.

The database contains:

- `users`
- `flights`
- `bookings`

This means data such as registered users, flights, and bookings is not lost when the application exits.

---

## 🏗️ Architecture

The project is organized into separate layers for better maintainability and separation of responsibilities.

```text
Airline Reservation System
│
├── Models
│   ├── User
│   ├── Customer
│   ├── Admin
│   ├── Employee
│   ├── Passenger
│   ├── Airport
│   ├── Aircraft
│   ├── Seat
│   ├── Flight
│   └── Booking
│
├── Services
│   ├── UserManager
│   ├── FlightManager
│   ├── BookingManager
│   ├── DataInitializer
│   └── AirlineSystem
│
├── Database
│   └── Database
│
└── Utils
    └── PasswordHasher