#pragma once
#include "libraries.h"

//------------------------------------------------------------------------
// CommandRecord
// One entry on an undo or redo stack.
// Stores everything needed to reverse (undo) or re-apply (redo) a single
// operation. Seat ops use seatNumber; coach ops use trainID/coachID/coachClass.
//------------------------------------------------------------------------
struct CommandRecord {
    string         actionType;  // "BOOK_SEAT" | "CANCEL_SEAT" | "ADD_COACH" | "REMOVE_COACH"
    int            seatNumber;  // for seat operations (-1 if not a seat op)
    int            trainID;     // for coach operations (-1 if not a coach op)
    int            coachID;     // for coach operations (-1 if not a coach op)
    string         coachClass;  // for coach operations ("" if not a coach op)
    CommandRecord* next;        // next record in the stack (toward the bottom)

    CommandRecord(string type, int seat, int train, int coach, string cls)
        : actionType(type), seatNumber(seat), trainID(train),
          coachID(coach), coachClass(cls), next(nullptr) {}
};
