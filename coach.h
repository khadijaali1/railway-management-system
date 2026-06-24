#pragma once
class FileManager;
#include "libraries.h"
#include "coachNode.h"

//---------------------------------------------------------------------------
// Coach List Management
//---------------------------------------------------------------------------
class CoachList {
    friend class FileManager;
private:
    CoachNode* head;
    CoachNode* tail;

    // Engineer node that travels freely 
    CoachNode* engineer;

    //  New Coach attachment pointers for quick insertion based on class type
    CoachNode* vipPointer;
    CoachNode* economyPointer;
    CoachNode* normalPointer;

    static const int SEATS_PER_COACH = 20;
    // Core internal function to fix seat numbers after a change
    void reallocateSeats();
    // Helper to physically insert a node after a specific pointer
    void insertAfterNode(CoachNode* target, CoachNode* newNode);

public:
    CoachList() {
        head = tail = engineer = nullptr;
        vipPointer = economyPointer = normalPointer = nullptr;
    }

    ~CoachList() {
        CoachNode* current = head;
        while (current != nullptr) {
            CoachNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
    // Engineer function: Add Coach based on designated class
    void addCoachByType(int id, string cClass);
    void removeCoach(int id);
    void printTrain();
    void reverseTrain();
    CoachNode* getHead() const {
        return head;
    }
};

//---------------------------------------------------------------------------
// Coach List Management
//---------------------------------------------------------------------------





/*
The Implementations of these functions are in the engineerFtn.h..
*/


