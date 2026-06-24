#pragma once
#include "Seats.h"
#include "coach.h"
#include "log.h"

// Forward declaration — opLog is defined as a global in Source.cpp
extern OperationLog opLog;

//-----------------------------------------------------------------------
// Hash function
//-----------------------------------------------------------------------
int SeatingChart::hashFunction(int seatNum) {
    return seatNum % TABLE_SIZE;
}
//-----------------------------------------------------------------------
// Hash function
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// BST helpers
//-----------------------------------------------------------------------
SeatNode* SeatingChart::insertBST(SeatNode* root, SeatNode* newNode) {
    if (root == nullptr) return newNode;
    if (newNode->seatNumber < root->seatNumber)
        root->left = insertBST(root->left, newNode);
    else if (newNode->seatNumber > root->seatNumber)
        root->right = insertBST(root->right, newNode);
    return root;
}

void SeatingChart::printInOrder(SeatNode* node) {
    if (node != nullptr) {
        printInOrder(node->left);
        node->printSeat();
        printInOrder(node->right);
    }
}

void SeatingChart::clearTree(SeatNode* node) {
    if (node != nullptr) {
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }
}
//-----------------------------------------------------------------------
// BST helpers
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// resetChart — wipes both layers clean
//-----------------------------------------------------------------------
void SeatingChart::resetChart() {
    clearTree(bstRoot);
    bstRoot = nullptr;
    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = nullptr;
    }
}
//-----------------------------------------------------------------------
// resetChart
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// syncWithTrain
// Rebuilds both layers from the current coach DLL state.
//-----------------------------------------------------------------------
void SeatingChart::syncWithTrain(CoachNode* trainHead) {
    resetChart();

    if (trainHead == nullptr) {
        cout << "[SYSTEM] Train is empty. Seating chart cleared." << endl;
        return;
    }

    CoachNode* currentCoach = trainHead;
    int        totalSeatsProcessed = 0;

    while (currentCoach != nullptr) {
        for (int i = currentCoach->startSeat; i <= currentCoach->endSeat; i++) {
            SeatNode* newSeat = nullptr;

            if (currentCoach->coachClass == "VIP") {
                newSeat = new PremiumSeat(i);
            }
            else if (currentCoach->coachClass == "Normal") {
                newSeat = new SleeperSeat(i);
            }
            else {
                newSeat = new EconomySeat(i);
            }

            // Layer 1 — Hash Table (chaining)
            int index = hashFunction(i);
            newSeat->nextInHash = hashTable[index];
            hashTable[index] = newSeat;

            // Layer 2 — BST
            bstRoot = insertBST(bstRoot, newSeat);
            totalSeatsProcessed++;
        }
        currentCoach = currentCoach->next;
    }

    cout << "[SYSTEM] Seating Chart Successfully Synchronized. Total Active Seats: "
        << totalSeatsProcessed << endl;
}
//-----------------------------------------------------------------------
// syncWithTrain
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// fastBookSeat — Layer 1: O(1) average booking via hash table
//-----------------------------------------------------------------------
void SeatingChart::fastBookSeat(int seatNum) {
    int      index = hashFunction(seatNum);
    SeatNode* current = hashTable[index];

    while (current != nullptr) {
        if (current->seatNumber == seatNum) {
            if (current->isBooked) {
                cout << "Sorry!! Seat " << seatNum
                    << " is already booked. Try looking out for another seat." << endl;
            }
            else {
                current->isBooked = true;
                cout << "[SUCCESS] Seat " << seatNum << " has been booked!" << endl;
                opLog.push("SEAT_BOOKED", "Seat: " + to_string(seatNum));
            }
            return;
        }
        current = current->nextInHash;
    }
    cout << "[ERROR] Seat " << seatNum << " does not exist on this train." << endl;
}
//-----------------------------------------------------------------------
// fastBookSeat
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// displayAllSeats — Layer 2: ordered display via BST inorder traversal
//-----------------------------------------------------------------------
void SeatingChart::displayAllSeats() {
    if (bstRoot == nullptr) {
        cout << "No seats are currently available." << endl;
        return;
    }
    cout << endl << "=== FULL SEAT MANIFEST ===" << endl;
    printInOrder(bstRoot);
    cout << "==========================" << endl;
}
//-----------------------------------------------------------------------
// displayAllSeats
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
// cancelSeatBooking  cancels a booking using the hash table (Layer 1)
// Mirror of fastBookSeat: same chain traversal, sets isBooked to false.
//-----------------------------------------------------------------------
void SeatingChart::cancelSeatBooking(int seatNum) {
    int       index = hashFunction(seatNum);
    SeatNode* current = hashTable[index];

    while (current != nullptr) {
        if (current->seatNumber == seatNum) {
            if (!current->isBooked) {
                cout << "[WARN] Seat " << seatNum << " is already available." << endl;
            }
            else {
                current->isBooked = false;
                cout << "[SUCCESS] Booking for Seat " << seatNum << " has been cancelled." << endl;
                opLog.push("SEAT_CANCELLED", "Seat: " + to_string(seatNum));
            }
            return;
        }
        current = current->nextInHash;
    }
    cout << "[ERROR] Seat " << seatNum << " does not exist on this train." << endl;
}
//-----------------------------------------------------------------------
// cancelSeatBooking
//-----------------------------------------------------------------------






//-----------------------------------------------------------------------
// displaySeatingGrid — visual grid using hash table for O(1) lookups
//-----------------------------------------------------------------------
void SeatingChart::displaySeatingGrid(CoachNode* trainHead) {
    if (trainHead == nullptr) {
        cout << "No train coaches available to display." << endl;
        return;
    }

    cout << "=== VISUAL SEATING CHART ===" << endl;
    CoachNode* currentCoach = trainHead;

    while (currentCoach != nullptr) {
        cout << "[ Coach ID: " << currentCoach->coachID
            << " | Class: " << currentCoach->coachClass << " ]" << endl;

        int seatsPrintedOnRow = 0;

        for (int i = currentCoach->startSeat; i <= currentCoach->endSeat; i++) {
            int       index = hashFunction(i);
            SeatNode* seat = hashTable[index];
            bool      isBooked = false;

            while (seat != nullptr) {
                if (seat->seatNumber == i) { isBooked = seat->isBooked; break; }
                seat = seat->nextInHash;
            }

            if (isBooked) cout << "'" << i << "'\t";
            else          cout << i << "\t";

            seatsPrintedOnRow++;
            if (seatsPrintedOnRow % 10 == 0) cout << endl;
        }

        cout << endl;
        currentCoach = currentCoach->next;
    }
    cout << "============================" << endl;
}
//-----------------------------------------------------------------------
// displaySeatingGrid
//-----------------------------------------------------------------------