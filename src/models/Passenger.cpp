#include <iostream>

#include "models/Passenger.h"

using namespace std;

Passenger::Passenger(int passengerId,
                     string name,
                     int age,
                     string gender,
                     string passportNumber)
    : passengerId(passengerId),
      name(name),
      age(age),
      gender(gender),
      passportNumber(passportNumber) {}

int Passenger::getPassengerId() const {
    return passengerId;
}

string Passenger::getName() const {
    return name;
}

int Passenger::getAge() const {
    return age;
}

string Passenger::getGender() const {
    return gender;
}

string Passenger::getPassportNumber() const {
    return passportNumber;
}

void Passenger::displayPassenger() const {

    cout << "\n===== PASSENGER =====\n";

    cout << "ID: " << passengerId << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Gender: " << gender << endl;
    cout << "Passport: " << passportNumber << endl;
}