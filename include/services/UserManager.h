#pragma once

#include <vector>
#include <string>
#include <memory>

#include "models/user.h"
#include "models/Customer.h"
#include "models/Admin.h"
#include "models/Employee.h"
#include "database/Database.h"

using namespace std;

class UserManager {

private:

    vector<unique_ptr<User>> users;

    int nextUserId;

    Database& database;

public:

    UserManager(Database& database);

    User* registerCustomer(
        const string& name,
        const string& email,
        const string& password
    );

    User* registerAdmin(
        const string& name,
        const string& email,
        const string& password
    );

    User* registerEmployee(
        const string& name,
        const string& email,
        const string& password
    );

    User* login(
        const string& email,
        const string& password
    );

    bool emailExists(const string& email);

    User* findUserByEmail(
        const string& email
    );

    User* findUserById(int userId);
};