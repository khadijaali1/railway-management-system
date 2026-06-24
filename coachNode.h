#pragma once
#include "libraries.h" 

//---------------------------------------------------------------------------
// Coach Node Structure
//---------------------------------------------------------------------------
struct CoachNode {
    int coachID;
    string coachClass; // "VIP", "Economy", "Normal"

    // Seat boundaries for dynamic reallocation
    int startSeat;
    int endSeat;

    // Safety flag for deletion
    bool hasPassengers;

    // DLL Pointers
    CoachNode* next;
    CoachNode* prev;

    CoachNode(int id, string cClass, bool occupied = false) {
        coachID = id;
        coachClass = cClass;
        hasPassengers = occupied;
        startSeat = 0;
        endSeat = 0;
        next = nullptr;
        prev = nullptr;
    }
};