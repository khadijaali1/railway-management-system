#pragma once
#include "log.h"

//-----------------------------------------------------------------------
// push
// Creates a new LogEntry and places it on top of the stack.
// The new node's next pointer points to the old top, making it LIFO.
//-----------------------------------------------------------------------
void OperationLog::push(string operationType, string details) {
    LogEntry* newEntry  = new LogEntry(operationType, details);
    newEntry->next      = top;
    top                 = newEntry;
    size++;
}
//-----------------------------------------------------------------------
// push
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// peek
// Shows the single most recent log entry without removing it.
// Used by operators to quickly check what the last action was.
//-----------------------------------------------------------------------
void OperationLog::peek() const {
    if (top == nullptr) {
        cout << "[LOG] No entries in the log yet." << endl;
        return;
    }
    cout << "=== MOST RECENT OPERATION ===" << endl;
    cout << "  Type    : " << top->operationType << endl;
    cout << "  Details : " << top->details       << endl;
    cout << "=============================" << endl;
}
//-----------------------------------------------------------------------
// peek
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// display
// Traverses the stack from top to bottom and prints every entry.
// Top = most recent, bottom = oldest — operators see newest first.
//-----------------------------------------------------------------------
void OperationLog::display() const {
    if (top == nullptr) {
        cout << "[LOG] The operation log is empty." << endl;
        return;
    }

    cout << endl << "=== OPERATION LOG (Most Recent First) ===" << endl;

    LogEntry* current = top;
    int       count   = 1;

    while (current != nullptr) {
        cout << "  [" << count << "] "
             << current->operationType
             << " | "
             << current->details
             << endl;
        current = current->next;
        count++;
    }

    cout << "-----------------------------------------" << endl;
    cout << "  Total operations logged: " << size        << endl;
    cout << "=========================================" << endl << endl;
}
//-----------------------------------------------------------------------
// display
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// isEmpty / getSize — simple state queries
//-----------------------------------------------------------------------
bool OperationLog::isEmpty() const {
    return top == nullptr;
}

int OperationLog::getSize() const {
    return size;
}
//-----------------------------------------------------------------------
// isEmpty / getSize
//-----------------------------------------------------------------------
