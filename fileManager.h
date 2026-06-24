#pragma once
#include "libraries.h"
#include "train.h"
#include "network.h"
#include "Seats.h"
#include "log.h"

//------------------------------------------------------------------------
// FileManager
// Handles save and load operations for all five Iron Nexus modules.
// Declared as a friend inside each class so it can access private members
// needed for traversal and state reconstruction without polluting the
// public interface of any module.
//
// File naming convention (defaults):
//   trains.txt          - Module 1: flat train list (in-order)
//   trains_tree.txt     - Module 1: AVL tree visual structure  [BONUS]
//   coaches.txt         - Module 2: coach list per train
//   network.txt         - Module 3: stations and routes
//   network_matrix.txt  - Module 3: weighted adjacency matrix  [BONUS]
//   seats.txt           - Module 4: booked seat numbers
//   log.txt             - Module 5: operation log entries
//------------------------------------------------------------------------
class FileManager {
private:
    TrainRegistry& registry;
    TrackNetwork&  network;
    SeatingChart&  chart;
    OperationLog&  opLog;

    // Tracks which train the seating chart is currently synced with.
    // Set via setSeatingTrainID() before calling saveSeats() / loadSeats().
    int seatingTrainID;

    //-------------------------------------------------------------------
    // Private recursive helpers (require friend access to traverse
    // internal tree/list pointers that are not exposed publicly)
    //-------------------------------------------------------------------

    // MODULE 1 helpers
    void saveTrainsInOrder(TrainNode* node, ofstream& out) const;
    void treeStructureHelper(TrainNode* node, ofstream& out, int depth) const;

    // MODULE 2 helper - traverses the AVL tree and saves each train's DLL
    void coachesHelper(TrainNode* node, ofstream& out) const;
    void clearCoachesHelper(TrainNode* node);

    // MODULE 4 helper - in-order BST traversal, saves booked seats only
    void seatsHelper(SeatNode* node, ofstream& out) const;

    // MODULE 5 helper - recurses to bottom of stack, writes oldest-first
    // so that loading via push() restores the correct LIFO order
    void logHelper(LogEntry* entry, ofstream& out) const;

public:
    FileManager(TrainRegistry& reg, TrackNetwork& net,
                SeatingChart& ch, OperationLog& log)
        : registry(reg), network(net), chart(ch), opLog(log), seatingTrainID(-1) {}

    // Tell the file manager which train the seating chart belongs to
    void setSeatingTrainID(int id) { seatingTrainID = id; }
    int  getSeatingTrainID()  const { return seatingTrainID; }

    //-------------------------------------------------------------------
    // Module 1: Train Registry (AVL Tree)
    //-------------------------------------------------------------------
    void saveTrains(const string& filename = "trains.txt") const;
    void loadTrains(const string& filename = "trains.txt");
    void saveTrainsStructural(const string& filename = "trains_tree.txt") const; // BONUS

    //-------------------------------------------------------------------
    // Module 2: Coach Management (Doubly Linked List)
    //-------------------------------------------------------------------
    void saveCoaches(const string& filename = "coaches.txt") const;
    void loadCoaches(const string& filename = "coaches.txt");

    //-------------------------------------------------------------------
    // Module 3: Track Network (Weighted Graph + Dijkstra)
    //-------------------------------------------------------------------
    void saveNetwork(const string& filename = "network.txt") const;
    void loadNetwork(const string& filename = "network.txt");
    void saveNetworkMatrix(const string& filename = "network_matrix.txt") const; // BONUS

    //-------------------------------------------------------------------
    // Module 4: Seating Chart (Hash Table + BST)
    //-------------------------------------------------------------------
    void saveSeats(const string& filename = "seats.txt") const;
    void loadSeats(const string& filename = "seats.txt");

    //-------------------------------------------------------------------
    // Module 5: Operation Log (Stack)
    //-------------------------------------------------------------------
    void saveLog(const string& filename = "log.txt") const;
    void loadLog(const string& filename = "log.txt");

    //-------------------------------------------------------------------
    // Combined: Save / Load All Modules at Once
    //-------------------------------------------------------------------
    void saveAll() const;
    void loadAll();
};
