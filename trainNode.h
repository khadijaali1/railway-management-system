#pragma once
#include "libraries.h"

// Stores all the data for the trains.
// We will use self-balancing AVL trees for this.
// At every insertion of a new train into the system,
// the tree will automatically balance itself.
// This ensures time complexity goes from O(n) -> O(log n) for train lookups,
// effectively reducing the time taken for searching a train in the system.


// FIX: Forward-declare CoachList (not CoachNode) since that is the actual
// type used for the trainCoaches field below. The previous declaration of
// 'class CoachNode' was unused and misleading — CoachNode is a DLL node
// inside CoachList, not what TrainNode holds directly.
class CoachList;

// This struct stores the train data and acts as a node in the AVL tree.
struct TrainNode {
    int trainID;
    string trainName;

    CoachList* trainCoaches;

    TrainNode* left;
    TrainNode* right;

    int height;

    // Constructor to initialize the train data
    TrainNode(int id, string name) {
        trainID = id;
        trainName = name;
        trainCoaches = nullptr;
        left = nullptr;
        right = nullptr;
        height = 1;
    }

    ~TrainNode() {
        delete trainCoaches;
    }
};