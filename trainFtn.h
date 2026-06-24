#pragma once
#include "train.h"
#include "libraries.h"
#include "log.h"

// Forward declaration — opLog is defined as a global in Source.cpp
extern OperationLog opLog;

//-----------------------------------------------------
// Clearing the tree and freeing memory
//-----------------------------------------------------
void TrainRegistry::clearTree(TrainNode*& node) {
    if (node != nullptr) {
        clearTree(node->left);
        clearTree(node->right);
        delete node;
        node = nullptr;
    }
}
//-----------------------------------------------------
// Clearing the tree and freeing memory
//-----------------------------------------------------




// ---------------------------------------------------------------
//  Utility functions for AVL Tree (Height, Balance Factor, Max)
// ---------------------------------------------------------------
int TrainRegistry::getHeight(TrainNode* node) {
    if (node == nullptr) return 0;
    return node->height;
}

int TrainRegistry::max(int a, int b) {
    return (a > b) ? a : b;
}

int TrainRegistry::getBalance(TrainNode* node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}
// ---------------------------------------------------------------
//  Utility functions for AVL Tree (Height, Balance Factor, Max)
// ---------------------------------------------------------------




// ---------------------------------------------------------------
//  Train Registration and Search
// ---------------------------------------------------------------
void TrainRegistry::registerTrain(int id, string name) {
    TrainNode* existingTrain = searchTree(root, id);
    if (existingTrain != nullptr) {
        throw runtime_error("Train Registration Failed: Train with ID " + to_string(id) + " already exists in the system.");
    }
    root = insert(root, id, name);
    cout << "[SUCCESS] Train Registration has been completed. Train ID: " << id << " (" << name << ")" << endl;
    opLog.push("TRAIN_REGISTERED", "Train ID: " + to_string(id) + " | Name: " + name);
}

TrainNode* TrainRegistry::findTrain(int id) {
    TrainNode* result = searchTree(root, id);
    if (result != nullptr) {
        cout << "The Train has been Found: " << result->trainName << " (ID: " << result->trainID << ")" << endl;
        opLog.push("TRAIN_SEARCHED", "Train ID: " + to_string(id) + " | Name: " + result->trainName);
    }
    else {
        throw runtime_error("Train Search Failed: Train with ID " + to_string(id) + " does not exist in the system.");
    }
    return result;
}
// ---------------------------------------------------------------
//  Train Registration and Search
// ---------------------------------------------------------------




// -----------------------------------------------------------------------
// Insertion — AVL insert with balancing
// -----------------------------------------------------------------------
TrainNode* TrainRegistry::insert(TrainNode* node, int id, string name) {
    if (node == nullptr) {
        return new TrainNode(id, name);
    }

    if (id < node->trainID) {
        node->left = insert(node->left, id, name);
    }
    else if (id > node->trainID) {
        node->right = insert(node->right, id, name);
    }
    else {
        cout << " Train Insertion has failed !!" << endl;
        cout << "Train with ID " << id << " already exists" << endl;
        return node;
    }

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    if (balance > 1 && id < node->left->trainID)  return rightRotate(node);
    if (balance < -1 && id > node->right->trainID) return leftRotate(node);
    if (balance > 1 && id > node->left->trainID) { node->left = leftRotate(node->left);  return rightRotate(node); }
    if (balance < -1 && id < node->right->trainID) { node->right = rightRotate(node->right); return leftRotate(node); }

    return node;
}

TrainNode* TrainRegistry::searchTree(TrainNode* node, int id) {
    if (node == nullptr || node->trainID == id) return node;
    if (node->trainID < id) return searchTree(node->right, id);
    return searchTree(node->left, id);
}
// -----------------------------------------------------------------------
// Insertion — AVL insert with balancing
// -----------------------------------------------------------------------




// -----------------------------------------------------------------------
//  Deletion — AVL delete with balancing
// -----------------------------------------------------------------------
TrainNode* TrainRegistry::minValueNode(TrainNode* node) {
    TrainNode* current = node;
    while (current->left != nullptr) current = current->left;
    return current;
}

TrainNode* TrainRegistry::removeNode(TrainNode* root, int id) {
    if (root == nullptr) return root;

    if (id < root->trainID) root->left = removeNode(root->left, id);
    else if (id > root->trainID) root->right = removeNode(root->right, id);
    else {
        if ((root->left == nullptr) || (root->right == nullptr)) {
            TrainNode* temp = root->left ? root->left : root->right;
            if (temp == nullptr) { temp = root; root = nullptr; }
            else { TrainNode* del = root; root = temp; temp = del; }
            delete temp;
        }
        else {
            TrainNode* temp = minValueNode(root->right);
            root->trainID = temp->trainID;
            root->trainName = temp->trainName;
            CoachList* tc = root->trainCoaches;
            root->trainCoaches = temp->trainCoaches;
            temp->trainCoaches = tc;
            root->right = removeNode(root->right, temp->trainID);
        }
    }

    if (root == nullptr) return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) { root->left = leftRotate(root->left);  return rightRotate(root); }
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (balance < -1 && getBalance(root->right) >  0) { root->right = rightRotate(root->right); return leftRotate(root); }

    return root;
}

void TrainRegistry::deleteTrain(int id) {
    if (root == nullptr) {
        throw runtime_error("Train Deletion Failed: The Train Registry is currently empty. No trains to delete.");
    }
    if (searchTree(root, id) == nullptr) {
        throw runtime_error("Train Deletion Failed: Train with ID " + to_string(id) + " does not exist in the system.");
    }
    root = removeNode(root, id);
    cout << "[SUCCESS] The Train ID " << id << " has been scrapped and removed from the registry." << endl;
    opLog.push("TRAIN_DELETED", "Train ID: " + to_string(id));
}
// -----------------------------------------------------------------------
//  Deletion — AVL delete with balancing
// -----------------------------------------------------------------------




// -----------------------------------------------------------------------
//   Rotation functions for AVL Tree Balancing
// -----------------------------------------------------------------------
TrainNode* TrainRegistry::rightRotate(TrainNode* y) {
    TrainNode* x = y->left;
    TrainNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    return x;
}

TrainNode* TrainRegistry::leftRotate(TrainNode* x) {
    TrainNode* y = x->right;
    TrainNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}
// -----------------------------------------------------------------------
//   Rotation functions for AVL Tree Balancing
// -----------------------------------------------------------------------




// -----------------------------------------------------------------------
//   Traversal functions (Inorder, Preorder, Postorder)
// -----------------------------------------------------------------------
void TrainRegistry::printTraversal(TrainNode* node, string order) {
    if (order == "inorder")   printInOrder(node);
    else if (order == "preorder")  printPreOrder(node);
    else if (order == "postorder") printPostOrder(node);
    else throw runtime_error("Invalid traversal order. Choose 'inorder', 'preorder', or 'postorder'.");
}

void TrainRegistry::printInOrder(TrainNode* node) {
    if (node != nullptr) {
        printInOrder(node->left);
        cout << node->trainID << " (" << node->trainName << ") ";
        printInOrder(node->right);
    }
}

void TrainRegistry::printPreOrder(TrainNode* node) {
    if (node != nullptr) {
        cout << node->trainID << " (" << node->trainName << ") ";
        printPreOrder(node->left);
        printPreOrder(node->right);
    }
}

void TrainRegistry::printPostOrder(TrainNode* node) {
    if (node != nullptr) {
        printPostOrder(node->left);
        printPostOrder(node->right);
        cout << node->trainID << " (" << node->trainName << ") ";
    }
}
// -----------------------------------------------------------------------
//   Traversal functions
// -----------------------------------------------------------------------