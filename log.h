#pragma once
#include "libraries.h"
#include "logNode.h"
class FileManager;
//---------------------------------------------------------------------------
// Operation Log — Stack (LIFO)
//
// Records every successful system action for accountability and traceability.
// Implemented as a linked-list stack so the most recent operation is always
// at the top and displayed first — exactly what operators need when
// diagnosing issues or verifying recent activity.
//
// Only successful operations are pushed. Failures throw exceptions before
// reaching the push call, so logical consistency is automatically maintained:
// a coach cannot appear in the log as "added" if the train was never created.
//---------------------------------------------------------------------------
class OperationLog {
private:
    LogEntry* top;  // top of the stack = most recent entry
    int       size; // total number of logged operations

public:

    friend class FileManager;

    OperationLog() {
        top  = nullptr;
        size = 0;
    }

    ~OperationLog() {
        // Free every node from top to bottom
        LogEntry* current = top;
        while (current != nullptr) {
            LogEntry* next = current->next;
            delete current;
            current = next;
        }
    }

    // Push a new log entry onto the top of the stack
    void push(string operationType, string details);

    // Print the single most recent entry without removing it
    void peek() const;

    // Print all entries from top (most recent) to bottom (oldest)
    void display() const;

    bool isEmpty()  const;
    int  getSize()  const;
};
//---------------------------------------------------------------------------
// Operation Log
//---------------------------------------------------------------------------
