#pragma once
#include "commandNode.h"
#include "train.h"
#include "Seats.h"
#include "log.h"

//------------------------------------------------------------------------
// UndoRedo
// Implements single-step (or multi-step) undo and redo for:
//   - Seat bookings  (BOOK_SEAT  / CANCEL_SEAT)
//   - Coach changes  (ADD_COACH  / REMOVE_COACH)
//
// How to use:
//   1. After a successful operation, call the matching record*() method.
//   2. Call undo() to reverse the most recent recorded action.
//   3. Call redo() to re-apply the most recently undone action.
//   4. Any new record*() call clears the redo stack (standard behaviour).
//
// The undo/redo stacks are plain linked lists -- no STL.
// TrainRegistry is a friend so UndoRedo can call the private searchTree()
// without triggering a "TRAIN_SEARCHED" log entry during undo/redo.
//------------------------------------------------------------------------
class UndoRedo {
private:
    CommandRecord* undoStack;   // top = most recently performed action
    CommandRecord* redoStack;   // top = most recently undone action

    TrainRegistry& registry;
    SeatingChart&  chart;
    OperationLog&  opLog;

    //-------------------------------------------------------------------
    // Internal stack helpers
    //-------------------------------------------------------------------
    void           pushTo(CommandRecord*& stack, CommandRecord* cmd);
    CommandRecord* popFrom(CommandRecord*& stack);
    void           clearStack(CommandRecord*& stack);

    //-------------------------------------------------------------------
    // Execute the action described by a CommandRecord.
    // Used by both undo() (to run the inverse) and redo() (to re-run
    // the original). Returns true on success.
    //-------------------------------------------------------------------
    bool execute(CommandRecord* cmd);

public:
    UndoRedo(TrainRegistry& reg, SeatingChart& ch, OperationLog& log)
        : undoStack(nullptr), redoStack(nullptr),
          registry(reg), chart(ch), opLog(log) {}

    ~UndoRedo() {
        clearStack(undoStack);
        clearStack(redoStack);
    }

    //-------------------------------------------------------------------
    // Record functions -- call immediately after a successful operation.
    // Each one pushes a CommandRecord to undoStack and clears redoStack.
    //-------------------------------------------------------------------
    void recordTrainAdded(int trainID, string trainName);
    void recordTrainRemoved(int trainID, string trainName);
    void recordSeatBooked   (int seatNum);
    void recordSeatCancelled(int seatNum);
    void recordCoachAdded   (int trainID, int coachID, string coachClass);
    void recordCoachRemoved (int trainID, int coachID, string coachClass);

    //-------------------------------------------------------------------
    // Undo / Redo
    //-------------------------------------------------------------------
    bool undo();   // reverses last recorded action; returns false if empty
    bool redo();   // re-applies last undone action; returns false if empty

    bool canUndo() const { return undoStack != nullptr; }
    bool canRedo() const { return redoStack != nullptr; }

    // Print the contents of both stacks for inspection
    void displayStatus() const;
};
