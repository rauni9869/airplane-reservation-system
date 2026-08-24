#include "models/user.h"
#include "utils/PasswordHasher.h"

User::User(
    int userId,
    string name,
    string email,
    string password
)
    : userId(userId),
      name(name),
      email(email),
      password(password) {
}

int User::getUserId() const {
    return userId;
}

string User::getName() const {
    return name;
}

string User::getEmail() const {
    return email;
}

bool User::checkPassword(
    const string& inputPassword
) const {

    string hashedPassword =
        PasswordHasher::hashPassword(inputPassword);

    return hashedPassword == password;
}