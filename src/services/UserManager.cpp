#include <iostream>
#include <utility>

#include "services/UserManager.h"
#include "utils/PasswordHasher.h"

using namespace std;

UserManager::UserManager(Database& database)
    : nextUserId(1),
      database(database) {
}


bool UserManager::emailExists(
    const string& email) {

    // Check users currently loaded in memory
    for (const auto& user : users) {

        if (user->getEmail() == email) {
            return true;
        }
    }

    // Check persistent database
    string name;
    string password;
    string role;
    int id;

    if (database.findUser(
            email,
            name,
            password,
            role,
            id)) {

        return true;
    }

    return false;
}


User* UserManager::findUserByEmail(
    const string& email) {

    for (auto& user : users) {

        if (user->getEmail() == email) {
            return user.get();
        }
    }

    return nullptr;
}


User* UserManager::registerCustomer(
    const string& name,
    const string& email,
    const string& password) {

    if (emailExists(email)) {

        cout << "Email already registered.\n";

        return nullptr;
    }

    string hashedPassword =
        PasswordHasher::hashPassword(password);

    if (!database.insertUser(
            name,
            email,
            hashedPassword,
            "CUSTOMER")) {

        cout << "Failed to save customer.\n";

        return nullptr;
    }

    auto customer =
        make_unique<Customer>(
            nextUserId++,
            name,
            email,
            hashedPassword
        );

    User* user = customer.get();

    users.push_back(std::move(customer));

    cout << "Customer registered successfully.\n";

    return user;
}


User* UserManager::registerAdmin(
    const string& name,
    const string& email,
    const string& password) {

    if (emailExists(email)) {

        cout << "Email already registered.\n";

        return nullptr;
    }

    string hashedPassword =
    PasswordHasher::hashPassword(password);

    if (!database.insertUser(
            name,
            email,
            hashedPassword,
            "ADMIN")) {

        cout << "Failed to save admin.\n";

        return nullptr;
    }

    auto admin =
        make_unique<Admin>(
            nextUserId++,
            name,
            email,
            hashedPassword
        );

    User* user = admin.get();

    users.push_back(std::move(admin));

    cout << "Admin registered successfully.\n";

    return user;
}

User* UserManager::registerEmployee(
    const string& name,
    const string& email,
    const string& password) {

    if (emailExists(email)) {

        cout << "Email already registered.\n";

        return nullptr;
    }

    string hashedPassword =
    PasswordHasher::hashPassword(password);

    if (!database.insertUser(
            name,
            email,
            hashedPassword,
            "EMPLOYEE")) {

        cout << "Failed to save employee.\n";

        return nullptr;
    }

    auto employee =
        make_unique<Employee>(
            nextUserId++,
            name,
            email,
            hashedPassword
        );

    User* user = employee.get();

    users.push_back(std::move(employee));

    cout << "Employee registered successfully.\n";

    return user;
}

User* UserManager::login(
    const string& email,
    const string& password) {

    // --------------------------------
    // STEP 1:
    // Check users already loaded
    // in the current application
    // --------------------------------

    User* user = findUserByEmail(email);

    if (user != nullptr) {

        if (!user->checkPassword(password)) {

            cout << "Incorrect password.\n";

            return nullptr;
        }

        cout << "\nLogin successful!\n";

        return user;
    }


    // --------------------------------
    // STEP 2:
    // User isn't in memory.
    // Check SQLite database.
    // --------------------------------

    string name;
    string storedPassword;
    string role;

    int id;

    bool found =
        database.findUser(
            email,
            name,
            storedPassword,
            role,
            id
        );


    if (!found) {

        cout << "User not found.\n";

        return nullptr;
    }


    // --------------------------------
    // STEP 3:
    // Check password from database
    // --------------------------------

    string hashedPassword =
    PasswordHasher::hashPassword(password);

    if (storedPassword != hashedPassword) {

        cout << "Incorrect password.\n";

        return nullptr;
    }


    // --------------------------------
    // STEP 4:
    // Recreate correct User object
    // --------------------------------

    if (role == "CUSTOMER") {

        auto customer =
            make_unique<Customer>(
                id,
                name,
                email,
                storedPassword
            );

        user = customer.get();

        users.push_back(
            std::move(customer)
        );
    }

    else if (role == "ADMIN") {

        auto admin =
            make_unique<Admin>(
                id,
                name,
                email,
                storedPassword
            );

        user = admin.get();

        users.push_back(
            std::move(admin)
        );
    }

    else if (role == "EMPLOYEE") {

        auto employee =
            make_unique<Employee>(
                id,
                name,
                email,
                storedPassword
            );

        user = employee.get();

        users.push_back(
            std::move(employee)
        );
    }

    else {

        cout << "Invalid user role.\n";

        return nullptr;
    }


    cout << "\nLogin successful!\n";

    return user;
}

User* UserManager::findUserById(int userId) {

    for (auto& user : users) {

        if (user->getUserId() == userId) {

            return user.get();
        }
    }

    return nullptr;
}