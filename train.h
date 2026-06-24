#pragma once
class FileManager;
class UndoRedo;
#include "libraries.h"
#include "coach.h"
#include "Seats.h"
#include "trainNode.h"


class TrainRegistry {
    friend class FileManager;
    friend class UndoRedo;
private:
    TrainNode* root;

    // Utility functions for AVL Tree (Height, Balance Factor, Max)
    int getHeight(TrainNode* node);
    int max(int a, int b);
    int getBalance(TrainNode* node);

    // Rotation functions for AVL Tree Balancing
    TrainNode* rightRotate(TrainNode* y);
    TrainNode* leftRotate(TrainNode* x);

    // Insertion method for the AVL tree; also handles tree balancing
    TrainNode* insert(TrainNode* node, int id, string name);
    TrainNode* searchTree(TrainNode* node, int id);

    // Helper ftns for deletion of a train from the system
    TrainNode* minValueNode(TrainNode* node);
    TrainNode* removeNode(TrainNode* root, int id);

    // Traversal helpers — private because they need a TrainNode* starting point.
    // External callers use the public printTraversal(string) wrapper below.
    void printInOrder(TrainNode* node);
    void printPreOrder(TrainNode* node);
    void printPostOrder(TrainNode* node);

    // FIX: Moved the TrainNode* overload to private. It was previously public,
    // but callers from main.cpp can never supply a valid TrainNode* because
    // 'root' is private. The public interface is the string-only wrapper below.
    void printTraversal(TrainNode* node, string order);

public:
    TrainRegistry() {
        root = nullptr;
    }

    // Registering a new train into the system
    void registerTrain(int id, string name);

    // Locating a train in the system by ID
    TrainNode* findTrain(int id);

    // Deletion of a train from the system
    void deleteTrain(int id);

    // FIX: Public wrapper — callers simply pass the order string.
    // Internally this calls printTraversal(root, order) so 'root'
    // never needs to be exposed outside the class.
    void printTraversal(string order) {
        printTraversal(root, order);
    }

    // Helper ftn to clear the tree and free memory on shutdown
    void clearTree(TrainNode*& node);

    ~TrainRegistry() {
        clearTree(root);
        root = nullptr;
    }
};