#pragma once
#include "libraries.h"

//---------------------------------------------------------------------------
// Log Entry Node Structure
// Each node represents one recorded operation in the system.
// Nodes are linked in a stack (LIFO): top = most recent operation.
//---------------------------------------------------------------------------
struct LogEntry {
    string operationType; // e.g. "TRAIN_REGISTERED", "SEAT_BOOKED"
    string details;       // human-readable description of the operation

    LogEntry* next;       // pointer to the entry below this one in the stack

    LogEntry(string opType, string det) {
        operationType = opType;
        details       = det;
        next          = nullptr;
    }
};
//---------------------------------------------------------------------------
// Log Entry Node Structure
//---------------------------------------------------------------------------
