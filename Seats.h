#pragma once
class FileManager;
class UndoRedo;
#include "libraries.h"
#include "SeatNode.h"

// FIX: CoachNode is used in the public interface (displaySeatingGrid and
// syncWithTrain both take a CoachNode*). Previously there was no include or
// forward declaration for it, making Seats.h depend on a specific include
// order in other files to compile. A forward declaration makes this header
// self-contained regardless of include order.
struct CoachNode;

//---------------------------------------------------------------------------
// The Dual-Layer Seating Chart Manager
//---------------------------------------------------------------------------
class SeatingChart {
    friend class FileManager;
    friend class UndoRedo;
private:
    static const int TABLE_SIZE = 500;
    SeatNode* hashTable[TABLE_SIZE];
    SeatNode* bstRoot;

    // Helper ftn for hashing seat numbers to indices in the hash table
    int hashFunction(int seatNum);
    SeatNode* insertBST(SeatNode* root, SeatNode* newNode);
    void printInOrder(SeatNode* node);
    void clearTree(SeatNode* node);
    void resetChart();

public:
    SeatingChart() {
        bstRoot = nullptr;
        for (int i = 0; i < TABLE_SIZE; i++) {
            hashTable[i] = nullptr;
        }
    }

    ~SeatingChart() {
        resetChart();
    }

    void displaySeatingGrid(CoachNode* trainHead);
    void syncWithTrain(CoachNode* trainHead);
    void fastBookSeat(int seatNum);
    void cancelSeatBooking(int seatNum);
    void displayAllSeats();
};

//---------------------------------------------------------------------------
// The Dual-Layer Seating Chart Manager
//---------------------------------------------------------------------------