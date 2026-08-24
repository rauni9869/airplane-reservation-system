#pragma once

#include <string>

using namespace std;

enum class SeatClass {
    ECONOMY,
    BUSINESS,
    FIRST_CLASS
};

class Seat {
private:
    string seatNumber;
    SeatClass seatClass;
    bool occupied;

public:
    Seat(string seatNumber, SeatClass seatClass);

    string getSeatNumber() const;
    SeatClass getSeatClass() const;

    bool isOccupied() const;

    void occupy();
    void release();

    void displaySeat() const;
};