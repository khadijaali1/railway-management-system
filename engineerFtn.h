#pragma once
#include "coach.h"
#include "log.h"

// Forward declaration — opLog is defined as a global in Source.cpp
extern OperationLog opLog;

//----------------------------------------------------------------------
// Helper ftn to reallocate the seat-numbers across the train
//----------------------------------------------------------------------
void CoachList::reallocateSeats() {
    int currentSeat = 1;
    CoachNode* temp = head;
    while (temp != nullptr) {
        temp->startSeat = currentSeat;
        temp->endSeat = currentSeat + SEATS_PER_COACH - 1;
        currentSeat = temp->endSeat + 1;
        temp = temp->next;
    }
    cout << "[SYSTEM] Seat numbers successfully reallocated across the train." << endl;
}
//----------------------------------------------------------------------
// Helper ftn to reallocate the seat-numbers across the train
//----------------------------------------------------------------------




//-----------------------------------------------------------------------
// Helper ftn to insert a new coach node after a target node in the DLL
//-----------------------------------------------------------------------
void CoachList::insertAfterNode(CoachNode* target, CoachNode* newNode) {
    if (target == nullptr) {
        head = tail = newNode;
        return;
    }

    newNode->next = target->next;
    newNode->prev = target;

    if (target->next != nullptr) {
        target->next->prev = newNode;
    }
    else {
        tail = newNode;
    }
    target->next = newNode;
}
//-----------------------------------------------------------------------
// Helper ftn to insert a new coach node after a target node in the DLL
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// Engineer function: Add Coach based on designated class
//-----------------------------------------------------------------------
void CoachList::addCoachByType(int id, string cClass) {
    CoachNode* newNode = new CoachNode(id, cClass);
    cout << "Engineer is navigating to the " << cClass << " section..." << endl;

    if (cClass == "VIP") {
        CoachNode* oldVipPointer = vipPointer;
        engineer = vipPointer;
        insertAfterNode(engineer, newNode);
        vipPointer = newNode;

        if (economyPointer == oldVipPointer || normalPointer == oldVipPointer) {
            economyPointer = normalPointer = newNode;
        }
    }
    else if (cClass == "Economy") {
        engineer = economyPointer;
        insertAfterNode(engineer, newNode);
        economyPointer = newNode;
        if (normalPointer == engineer) {
            normalPointer = newNode;
        }
    }
    else if (cClass == "Normal") {
        engineer = normalPointer;
        insertAfterNode(engineer, newNode);
        normalPointer = newNode;
    }
    else {
        delete newNode;
        throw invalid_argument("Invalid coach class type. Valid options are: VIP, Economy, Normal.");
    }

    reallocateSeats();
    opLog.push("COACH_ADDED", "Coach ID: " + to_string(id) + " | Class: " + cClass);
}
//-----------------------------------------------------------------------
// Engineer function: Add Coach based on designated class
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// Engineer function: Delete Coach with safety checks
//-----------------------------------------------------------------------
void CoachList::removeCoach(int id) {
    engineer = head;
    while (engineer != nullptr && engineer->coachID != id) {
        engineer = engineer->next;
    }

    if (engineer == nullptr) {
        throw invalid_argument("Coach with ID " + to_string(id) + " not found in the train.");
    }

    if (engineer->hasPassengers) {
        cout << "[ACCESS DENIED] Cannot detach Coach " << id
            << ". Passengers are currently on board!" << endl;
        return;
    }

    cout << "Engineer is detaching empty Coach " << id << "..." << endl;

    if (engineer == vipPointer)     vipPointer = engineer->prev;
    if (engineer == economyPointer) economyPointer = engineer->prev;
    if (engineer == normalPointer)  normalPointer = engineer->prev;

    if (engineer->prev != nullptr) {
        engineer->prev->next = engineer->next;
    }
    else {
        head = engineer->next;
    }

    if (engineer->next != nullptr) {
        engineer->next->prev = engineer->prev;
    }
    else {
        tail = engineer->prev;
    }

    delete engineer;
    reallocateSeats();
    opLog.push("COACH_REMOVED", "Coach ID: " + to_string(id));
}
//-----------------------------------------------------------------------
// Engineer function: Delete Coach with safety checks
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// Display Train Composition
//-----------------------------------------------------------------------
void CoachList::printTrain() {
    CoachNode* temp = head;
    cout << endl << "=== CURRENT TRAIN COMPOSITION ===" << endl;
    while (temp != nullptr) {
        cout << "[Coach ID: " << temp->coachID
            << " | Class: " << temp->coachClass
            << " | Seats: " << temp->startSeat << "-" << temp->endSeat << "] <-> ";
        temp = temp->next;
    }
    cout << "END" << endl << "============================" << endl << endl;
}
//-----------------------------------------------------------------------
// Display Train Composition
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// Reversal Logic
//-----------------------------------------------------------------------
void CoachList::reverseTrain() {
    if (head == nullptr || head->next == nullptr) {
        throw runtime_error("Train reversal is not possible. The train must have at least two coaches to perform a reversal.");
    }

    cout << "Engineer is initiating the train reversal process..." << endl;
    CoachNode* current = head;
    CoachNode* tempNode = nullptr;

    tail = head;

    while (current != nullptr) {
        tempNode = current->prev;
        current->prev = current->next;
        current->next = tempNode;
        current = current->prev;
    }

    if (tempNode != nullptr) {
        head = tempNode->prev;
    }

    tempNode = vipPointer;
    vipPointer = normalPointer;
    normalPointer = tempNode;

    reallocateSeats();
    opLog.push("TRAIN_REVERSED", "Train orientation has been reversed.");
}
//-----------------------------------------------------------------------
// Reversal Logic
//-----------------------------------------------------------------------