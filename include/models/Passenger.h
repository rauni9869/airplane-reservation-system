#pragma once

#include <string>

using namespace std;

class Passenger {
private:
    int passengerId;
    string name;
    int age;
    string gender;
    string passportNumber;

public:
    Passenger(int passengerId,
              string name,
              int age,
              string gender,
              string passportNumber);

    int getPassengerId() const;
    string getName() const;
    int getAge() const;
    string getGender() const;
    string getPassportNumber() const;

    void displayPassenger() const;
};