# Airline Reservation System

A console-based **Airline Reservation System** written in **C++**, with **SQLite** persistence and **OpenSSL SHA-256** password hashing.

The system models a small airline’s operations: customers register and book seats, employees and admins work from role-specific menus, flights and bookings survive process restarts, and seat inventory is protected against double booking.

---

## Table of Contents

- [Overview](#overview)
- [What This Project Demonstrates](#what-this-project-demonstrates)
- [Features](#features)
- [Architecture](#architecture)
- [Object-Oriented Design](#object-oriented-design)
- [Domain Model](#domain-model)
- [Database Schema](#database-schema)
- [Application Flows](#application-flows)
- [Project Structure](#project-structure)
- [Tech Stack](#tech-stack)
- [Build and Run](#build-and-run)
- [Sample Data](#sample-data)
- [Security Notes](#security-notes)
- [Current Status and Roadmap](#current-status-and-roadmap)
- [Resume Highlights](#resume-highlights)

---

## Overview

`main.cpp` constructs a single `AirlineSystem` and calls `run()`. That class is the application facade: it owns the SQLite connection, the managers for users / flights / bookings, and the current session.

On startup the system:

1. Opens `airline.db` (created if missing).
2. Ensures `users`, `flights`, and `bookings` tables exist.
3. Loads flights from SQLite into memory and reconstructs airports, aircraft, and seat maps.

From there the console loop presents **Register**, **Login**, and **Exit**. Login reconstructs the correct subclass (`Customer`, `Admin`, or `Employee`) from the stored role and dispatches to a polymorphic menu.

---

## What This Project Demonstrates

| Area | How it appears in the code |
| --- | --- |
| OOP | Abstract `User` base, derived roles, enums, composition (`Flight` has `Airport` + `Aircraft`) |
| Polymorphism | Pure virtual `displayMenu()` / `getRole()`; session code talks to `User*` |
| Encapsulation | Private fields, getters, seat occupy/release, hashed passwords never printed |
| Persistence | SQLite with prepared statements (bound parameters, not string-concatenated SQL) |
| Memory | `unique_ptr<User>` ownership in `UserManager`; `shared_ptr<Aircraft>` shared by flights |
| Auth | SHA-256 hashing, email uniqueness, hidden password input (`termios`) |
| Domain logic | Search by airport code, class-based fare, booking IDs, cancel + seat release |

---

## Features

### User management

- Customer self-registration (name, email, password).
- Duplicate-email checks against both in-memory users and SQLite.
- Passwords hashed with **OpenSSL SHA-256** before insert; login hashes the typed password and compares.
- Console password entry hides characters (`getHiddenPassword()`).
- Role-based accounts: **Customer**, **Admin**, **Employee**.
- Login loads a user from SQLite if they are not already in memory, then instantiates the matching subclass.

### Flight search and inventory

- Flights loaded from SQLite on startup.
- Search by source and destination **airport codes** (for example `DEL` → `BOM`).
- Each flight is bound to an `Aircraft` with a seat map (Business / Economy).
- Flight status enum: `SCHEDULED`, `DELAYED`, `CANCELLED`, `COMPLETED`.
- `FlightManager` can add, look up, search, list, update status, and remove flights in memory (and persist new flights when `addFlight` is used).

### Booking

- Customer picks a flight number, sees the aircraft seat map, and chooses a seat.
- Occupied seats are rejected so the same seat cannot be sold twice in the same session.
- Collects passenger details: name, age, gender, passport number.
- Fare is computed from seat class (Business ₹10,000, Economy ₹5,000).
- Confirmation prompt before write.
- Unique booking IDs (`BOOK1000`, `BOOK1001`, …).
- Booking is written to SQLite, then the seat is marked occupied.
- Customers can list **their** bookings and cancel with ownership checks (cannot cancel another customer’s booking).
- Cancellation updates SQLite status and **releases the seat**.

### Staff views

- **Admin** menu: view all bookings (add / remove / update flight and add aircraft are stubbed in the UI).
- **Employee** menu: view all flights, view all bookings (passenger management and check-in are stubbed in the UI).

---

## Architecture

The codebase is split into four layers so UI, domain, and storage stay separate.

```text
main.cpp
    └── AirlineSystem          (session, menus, fare, orchestration)
            ├── UserManager
            ├── FlightManager
            ├── BookingManager
            └── Database       (SQLite)
                    └── airline.db

utils/
    ├── PasswordHasher         (SHA-256)
    └── InputUtils             (hidden password)
```

### Layer responsibilities

| Layer | Classes | Responsibility |
| --- | --- | --- |
| **Models** | `User`, `Customer`, `Admin`, `Employee`, `Passenger`, `Airport`, `Aircraft`, `Seat`, `Flight`, `Booking` | Domain entities and enums. No SQL. |
| **Services** | `AirlineSystem`, `UserManager`, `FlightManager`, `BookingManager`, `DataInitializer` | Use cases: register, login, search, book, cancel, seed flights. |
| **Database** | `Database` | Connection, schema, parameterized CRUD, record structs for hydration. |
| **Utils** | `PasswordHasher`, `InputUtils` | Hashing and terminal input. |

`AirlineSystem` is the only place that talks to all three managers. Managers receive a `Database&` so persistence is shared without global state.

---

## Object-Oriented Design

### Inheritance and polymorphism

```text
User  (abstract)
  ├── displayMenu() = 0
  ├── getRole() = 0
  └── checkPassword()
        ├── Customer   → search / book / view / cancel
        ├── Admin      → operations + view bookings
        └── Employee   → flights / bookings / check-in (partial)
```

Session handling uses a `User* currentUser`. After login, `getRole()` selects the loop; each subclass still owns its printed menu via `displayMenu()`. Booking actions use `dynamic_cast<Customer*>` so only customer accounts can create or cancel tickets.

### Encapsulation and abstraction

- Seat occupancy is not a public flag clients toggle freely; they call `occupy()` / `release()`.
- `Booking::cancel()` updates status and releases the linked seat in one place.
- Password storage is hashed; `checkPassword` hashes the candidate rather than comparing plaintext.
- `Database` hides `sqlite3*` details behind insert / find / update methods.

### Composition and ownership

- `Flight` **has** source/destination `Airport` values and a `shared_ptr<Aircraft>` (seat map is on the aircraft, not duplicated per flight copy).
- `Booking` **has** a `Passenger` value and **points at** `Customer*`, `Flight*`, and `Seat*` owned by managers / aircraft.
- `UserManager` owns users with `vector<unique_ptr<User>>` so polymorphic objects are destroyed safely.

### Design patterns in practice

- **Facade**: `AirlineSystem` is the single entry for the console app.
- **Manager / service layer**: one class per aggregate (users, flights, bookings).
- **Repository-style persistence**: `Database` maps tables to C++ structs (`FlightRecord`, `BookingRecord`).
- **Factory-like reconstruction**: login chooses `Customer` / `Admin` / `Employee` from the `role` column.

---

## Domain Model

| Entity | Meaning |
| --- | --- |
| **User** | Authenticated account: id, name, email, hashed password, role. |
| **Customer** | Can search, book, view, and cancel own reservations. |
| **Admin** | Operations menu; currently views all bookings from the console. |
| **Employee** | Operational view of flights and bookings. |
| **Airport** | Code, name, city, country (DEL, BOM, BLR in seed/load logic). |
| **Aircraft** | Id, model, vector of `Seat`. |
| **Seat** | Number, class (`ECONOMY`, `BUSINESS`, `FIRST_CLASS`), occupied flag. |
| **Flight** | Number, route, times, aircraft, status. |
| **Passenger** | Traveler on a ticket (may differ from the account holder). |
| **Booking** | Id, customer, flight, passenger, seat, amount, `CONFIRMED` / `CANCELLED`. |

Fare rule in `AirlineSystem::calculateFare`:

- Business → ₹10,000  
- Otherwise (Economy) → ₹5,000  

---

## Database Schema

File: `airline.db` (gitignored).

**users**

| Column | Type | Notes |
| --- | --- | --- |
| id | INTEGER PK AUTOINCREMENT | Login reconstructs this as `userId` |
| name | TEXT NOT NULL | |
| email | TEXT NOT NULL UNIQUE | Used as login key |
| password | TEXT NOT NULL | SHA-256 hex digest |
| role | TEXT NOT NULL | `CUSTOMER`, `ADMIN`, `EMPLOYEE` |

**flights**

| Column | Type | Notes |
| --- | --- | --- |
| id | INTEGER PK | |
| flight_number | TEXT UNIQUE | e.g. `AI203` |
| source_code / destination_code | TEXT | Airport IATA-style codes |
| departure_time / arrival_time | TEXT | Display times |
| aircraft_id | TEXT | Used when hydrating `Aircraft` |
| status | TEXT | `SCHEDULED`, `DELAYED`, `CANCELLED`, `COMPLETED` |

**bookings**

| Column | Type | Notes |
| --- | --- | --- |
| booking_id | TEXT UNIQUE | `BOOK` + incrementing number |
| user_id | INTEGER | Customer who paid / booked |
| flight_number | TEXT | |
| passenger_name, age, gender, passport_number | | Traveler snapshot |
| seat_number | TEXT | |
| amount | REAL | Fare stored at booking time |
| status | TEXT | `CONFIRMED` or `CANCELLED` |

All inserts and lookups use **prepared statements** (`sqlite3_prepare_v2` + `sqlite3_bind_*`) to avoid SQL injection from names, emails, and passport numbers.

---

## Application Flows

### Register

1. User enters name, email, hidden password.  
2. `UserManager` rejects duplicate emails (memory + DB).  
3. Password is hashed; row inserted as `CUSTOMER`.  
4. A `Customer` object is kept in the in-memory vector.

### Login

1. If the email is already loaded, compare hashed password in memory.  
2. Otherwise query SQLite, hash the typed password, compare to the stored digest.  
3. Reconstruct `Customer`, `Admin`, or `Employee` from `role`.  
4. Enter the matching menu loop.

### Book a flight

1. Resolve flight by number.  
2. Show aircraft and seats.  
3. Reject missing or occupied seats.  
4. Collect passenger data.  
5. Show fare; require Y/N confirm.  
6. Persist booking, occupy seat, print confirmation.

### Cancel

1. List the logged-in customer’s bookings.  
2. Verify booking exists, belongs to this customer, and is not already cancelled.  
3. Confirm, then `BookingManager::cancelBooking` updates SQLite and releases the seat.

---

## Project Structure

```text
.
├── main.cpp
├── CMakeLists.txt          # placeholder
├── include/
│   ├── models/             # domain headers
│   ├── services/           # application services
│   ├── database/           # SQLite wrapper
│   └── utils/
├── src/
│   ├── models/
│   ├── services/
│   ├── database/
│   └── utils/
└── Readme.md
```

Headers live under `include/`; implementations under `src/` with matching names. Includes are written as `"services/AirlineSystem.h"`, so the compiler include path should be `include/`.

---

## Tech Stack

| Piece | Choice |
| --- | --- |
| Language | C++ (C++17-friendly: `enum class`, `make_unique`, `shared_ptr`, raw string literals) |
| Storage | SQLite 3 (`sqlite3.h`) |
| Crypto | OpenSSL `SHA256` |
| UI | Interactive console menus |
| Password UI | POSIX `termios` (Linux / macOS terminals) |

---

## Build and Run

Dependencies (Debian/Ubuntu):

```bash
sudo apt-get update
sudo apt-get install -y g++ libsqlite3-dev libssl-dev
```

Compile from the repository root:

```bash
g++ -std=c++17 \
    main.cpp \
    src/models/*.cpp \
    src/services/*.cpp \
    src/database/*.cpp \
    src/utils/*.cpp \
    -I include \
    -lsqlite3 -lssl -lcrypto \
    -o airline
```

Run:

```bash
./airline
```

The first run creates `airline.db` in the working directory. Tables are created automatically. Flights appear after they have been inserted (via `FlightManager::addFlight` / `DataInitializer`, or any other writer). Subsequent runs reload flights from the database.

---

## Sample Data

`DataInitializer` can seed four domestic routes with Airbus A320 seat maps (2 business + 2 economy seats each):

| Flight | Route | Times |
| --- | --- | --- |
| AI203 | DEL → BOM | 10:30 – 12:45 |
| AI204 | BOM → DEL | 14:00 – 16:15 |
| AI305 | DEL → BLR | 08:00 – 10:45 |
| AI306 | BLR → DEL | 18:00 – 20:45 |

Airports reconstructed on load: Delhi (DEL), Mumbai (BOM), Bangalore (BLR).

---

## Security Notes

- Passwords are not stored in plaintext.
- SQL uses bound parameters, not interpolated user strings.
- Hidden input reduces shoulder-surfing during registration and login.
- Booking cancel checks **account ownership**, not only booking-id knowledge in the happy path.

This is a learning / portfolio system, not a production airline platform: hashing has no salt/pepper, there is no TLS (local console), and admin/employee provisioning is programmatic (`registerAdmin` / `registerEmployee`) rather than a hardened onboarding flow.

---

## Current Status and Roadmap

Implemented end-to-end for customers: register, login, search, book with seat selection, fare, persist, view, cancel with seat release.

Already in the codebase but not fully wired in the console:

- `DataInitializer::initializeFlights` is implemented but not called from `AirlineSystem` yet.
- `BookingManager::loadBookingsFromDatabase` can restore bookings and occupy confirmed seats; the call in the constructor is currently commented out.
- Admin UI items (add / remove / update flight, add aircraft) print “coming soon” even though `FlightManager` already has add / remove / status helpers.
- Employee passenger list and check-in are placeholders.

Natural next steps: seed on empty DB, restore bookings on startup, wire admin flight CRUD, persist seat occupancy independently of in-memory maps, and add a real `CMakeLists.txt`.

---

## Resume Highlights

Copy and trim as needed:

- Designed and implemented a console **Airline Reservation System in C++**, using a layered architecture (domain models, service managers, SQLite persistence, and utilities) instead of a single monolithic file.
- Modeled airline domain entities—**flights, aircraft, seats, airports, passengers, and bookings**—with composition, `enum class` statuses, and clear ownership (`unique_ptr` for users, `shared_ptr` for aircraft).
- Built an abstract **`User` hierarchy** (`Customer`, `Admin`, `Employee`) with polymorphic menus and role-based session dispatch, including `dynamic_cast` guards so only customers can book or cancel tickets.
- Implemented **registration and authentication** with unique emails, **OpenSSL SHA-256** password hashing, hashed comparison on login, and hidden password input via POSIX terminal attributes.
- Persisted users, flights, and bookings in **SQLite**, creating schema on startup and using **prepared statements** for inserts, lookups, and booking-status updates.
- Delivered a full customer booking pipeline: airport-code search, seat-map display, **double-booking prevention**, class-based fare (Business vs Economy), unique booking IDs, confirmation, and **cancellation with seat release**.
- Separated UI orchestration (`AirlineSystem`) from business logic (`UserManager`, `FlightManager`, `BookingManager`) to keep the system modular and easier to extend with admin/employee operations.

---

## License

Personal / academic project. Use and adapt as you like unless you add a specific license later.
