#pragma once
#include "libraries.h"


//---------------------------------------------------------------------------
// Base Node & Inheritance for Seats
//---------------------------------------------------------------------------
struct SeatNode {
    int seatNumber;
    bool isBooked;
    string seatType;

    // HashTable linking
    SeatNode* nextInHash;

    // BST Traversal pointers..
    SeatNode* left;
    SeatNode* right;

    SeatNode(int num, string type) {
        seatNumber = num;
        seatType = type;
        isBooked = false;
        nextInHash = nullptr;
        left = nullptr;
        right = nullptr;
    }

    virtual ~SeatNode() {} // Virtual Destructor for proper cleanup of the derived structs..
	virtual void printSeat() = 0; 
    // Pure virtual function --> applied in derived structs for specific printing...
    
};
//---------------------------------------------------------------------------
// Base Node & Inheritance for Seats
//---------------------------------------------------------------------------





//--------------------------------------------------------
// Seat classes with specific printing formats..
//--------------------------------------------------------
struct EconomySeat : public SeatNode {
    EconomySeat(int num) : SeatNode(num, "Economy") {}
    void printSeat() override {
        cout << "[Economy] Seat " << seatNumber << " | Status: "
            << (isBooked ? "BOOKED" : "AVAILABLE") << endl;
    }
};

struct PremiumSeat : public SeatNode {
    PremiumSeat(int num) : SeatNode(num, "Premium") {}
    void printSeat() override {
        cout << "[Premium] Seat " << seatNumber << " | Status: "
            << (isBooked ? "BOOKED" : "AVAILABLE") << endl;
    }
};

struct SleeperSeat : public SeatNode {
    SleeperSeat(int num) : SeatNode(num, "Sleeper") {}
    void printSeat() override {
        cout << "[Sleeper] Seat " << seatNumber << " | Status: "
            << (isBooked ? "BOOKED" : "AVAILABLE") << endl;
    }
};
//--------------------------------------------------------
// Seat classes with specific printing formats..
//--------------------------------------------------------

