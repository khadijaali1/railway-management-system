#pragma once
#include "undoRedo.h"

//=======================================================================
// STACK HELPERS
//=======================================================================

//-----------------------------------------------------------------------
// pushTo: push a CommandRecord onto a stack (linked-list push)
//-----------------------------------------------------------------------
void UndoRedo::pushTo(CommandRecord*& stack, CommandRecord* cmd) {
    cmd->next = stack;
    stack     = cmd;
}

//-----------------------------------------------------------------------
// popFrom: remove and return the top CommandRecord from a stack.
// The caller owns the returned pointer and must delete it when done.
//-----------------------------------------------------------------------
CommandRecord* UndoRedo::popFrom(CommandRecord*& stack) {
    if (stack == nullptr) return nullptr;
    CommandRecord* top = stack;
    stack     = stack->next;
    top->next = nullptr;
    return top;
}

//-----------------------------------------------------------------------
// clearStack: delete every CommandRecord in a stack
//-----------------------------------------------------------------------
void UndoRedo::clearStack(CommandRecord*& stack) {
    while (stack != nullptr) {
        CommandRecord* next = stack->next;
        delete stack;
        stack = next;
    }
}

//=======================================================================
// EXECUTE
// Carries out the action described by a CommandRecord.
// Called internally by undo() (with the inverse command) and redo() (with
// the original command). The underlying methods log themselves to opLog,
// so no extra logging is needed here.
//=======================================================================
bool UndoRedo::execute(CommandRecord* cmd) {
    // ---- Train operations ----
    if (cmd->actionType == "ADD_TRAIN") {
        registry.registerTrain(cmd->trainID,cmd->coachClass);
        
        return true;
    }
    if (cmd->actionType == "REMOVE_TRAIN") {
        registry.deleteTrain(cmd->trainID);

        return true;
    }

    // ---- Seat operations ----
    if (cmd->actionType == "BOOK_SEAT") {
        
        chart.fastBookSeat(cmd->seatNumber);
        return true;
    }

    if (cmd->actionType == "CANCEL_SEAT") {
        chart.cancelSeatBooking(cmd->seatNumber);
        return true;
    }

    // ---- Coach operations ----
    // Use searchTree directly (friend access) so we don't add a
    // spurious "TRAIN_SEARCHED" log entry during every undo/redo.
    if (cmd->actionType == "ADD_COACH") {
        TrainNode* t = registry.searchTree(registry.root, cmd->trainID);
        if (t == nullptr) {
            cout << "[UNDO/REDO] Train " << cmd->trainID << " not found.\n";
            return false;
        }
        if (t->trainCoaches == nullptr) {
            t->trainCoaches = new CoachList();
        }
        t->trainCoaches->addCoachByType(cmd->coachID, cmd->coachClass);
        cout << "[NOTE] Seating chart is now out of sync. Re-sync if needed.\n";
        return true;
    }

    if (cmd->actionType == "REMOVE_COACH") {
        TrainNode* t = registry.searchTree(registry.root, cmd->trainID);
        if (t == nullptr || t->trainCoaches == nullptr) {
            cout << "[UNDO/REDO] Train " << cmd->trainID << " not found or has no coaches.\n";
            return false;
        }
        t->trainCoaches->removeCoach(cmd->coachID);
        cout << "[NOTE] Seating chart is now out of sync. Re-sync if needed.\n";
        return true;
    }

    cout << "[UNDO/REDO] Unknown action type: " << cmd->actionType << "\n";
    return false;
}

//=======================================================================
// RECORD FUNCTIONS
// Call these immediately after a successful operation.
// Each call clears the redo stack because a new action invalidates any
// previously undone history (standard undo/redo behaviour).
//=======================================================================
void UndoRedo::recordTrainAdded(int trainID, string trainName) {
    clearStack(redoStack);
    pushTo(undoStack, new CommandRecord("ADD_TRAIN", -1, trainID, -1, trainName));
}
void UndoRedo::recordTrainRemoved(int trainID, string trainName) {
    clearStack(redoStack);
    pushTo(undoStack, new CommandRecord("REMOVE_TRAIN", -1, trainID, -1, trainName));
}
void UndoRedo::recordSeatBooked(int seatNum) {
    clearStack(redoStack);
    pushTo(undoStack, new CommandRecord("BOOK_SEAT", seatNum, -1, -1, ""));
}

void UndoRedo::recordSeatCancelled(int seatNum) {
    clearStack(redoStack);
    pushTo(undoStack, new CommandRecord("CANCEL_SEAT", seatNum, -1, -1, ""));
}

void UndoRedo::recordCoachAdded(int trainID, int coachID, string coachClass) {
    clearStack(redoStack);
    pushTo(undoStack, new CommandRecord("ADD_COACH", -1, trainID, coachID, coachClass));
}

void UndoRedo::recordCoachRemoved(int trainID, int coachID, string coachClass) {
    clearStack(redoStack);
    pushTo(undoStack, new CommandRecord("REMOVE_COACH", -1, trainID, coachID, coachClass));
}

//=======================================================================
// UNDO
// Pops the top of undoStack, builds its inverse, executes the inverse,
// then pushes the original command to redoStack so it can be re-applied.
//=======================================================================
bool UndoRedo::undo() {
    if (undoStack == nullptr) {
        cout << "[UNDO] Nothing to undo.\n";
        return false;
    }

    CommandRecord* original = popFrom(undoStack);
    cout << "[UNDO] Reversing: " << original->actionType;
    if (original->seatNumber != -1) cout << " (Seat " << original->seatNumber << ")";
    if (original->coachID    != -1) cout << " (Coach " << original->coachID
                                         << " on Train " << original->trainID << ")";
    if (original->trainID != -1) cout << "(Train " << original->trainID << ")";
    cout << "\n";

    // Build the inverse command
    CommandRecord* inverse = nullptr;
    if (original->actionType == "BOOK_SEAT")
        inverse = new CommandRecord("CANCEL_SEAT", original->seatNumber, -1, -1, "");
    else if (original->actionType == "CANCEL_SEAT")
        inverse = new CommandRecord("BOOK_SEAT", original->seatNumber, -1, -1, "");
    else if (original->actionType == "ADD_COACH")
        inverse = new CommandRecord("REMOVE_COACH", -1,
            original->trainID, original->coachID, original->coachClass);
    else if (original->actionType == "REMOVE_COACH")
        inverse = new CommandRecord("ADD_COACH", -1,
            original->trainID, original->coachID, original->coachClass);
    else if (original->actionType == "ADD_TRAIN")
        inverse = new CommandRecord("REMOVE_TRAIN", -1, original->trainID, -1, "");
    else if (original->actionType == "REMOVE_TRAIN")
        inverse = new CommandRecord("ADD_TRAIN", -1, original->trainID, -1, original->coachClass);

    bool success = false;
    if (inverse != nullptr) {
        success = execute(inverse);
        delete inverse;
    }

    if (success) {
        opLog.push("UNDO", "Reversed: " + original->actionType);
        pushTo(redoStack, original);   // save so the user can redo
    } else {
        delete original;
    }
    return success;
}

//=======================================================================
// REDO
// Pops the top of redoStack, re-executes the original action,
// then pushes it back to undoStack.
//=======================================================================
bool UndoRedo::redo() {
    if (redoStack == nullptr) {
        cout << "[REDO] Nothing to redo.\n";
        return false;
    }

    CommandRecord* original = popFrom(redoStack);
    cout << "[REDO] Re-applying: " << original->actionType;
    if (original->seatNumber != -1) cout << " (Seat " << original->seatNumber << ")";
    if (original->coachID    != -1) cout << " (Coach " << original->coachID
                                         << " on Train " << original->trainID << ")";
    if (original->trainID != -1) cout << " (Train " << original->trainID << ")";
    cout << "\n";

    bool success = execute(original);

    if (success) {
        opLog.push("REDO", "Re-applied: " + original->actionType);
        pushTo(undoStack, original);   // can be undone again
    } else {
        delete original;
    }
    return success;
}

//=======================================================================
// DISPLAY STATUS
// Prints both stacks top-to-bottom for debugging or user inspection.
//=======================================================================
void UndoRedo::displayStatus() const {
    cout << "\n--- Undo Stack (top = most recent) ---\n";
    if (undoStack == nullptr) {
        cout << "  (empty)\n";
    } else {
        CommandRecord* curr = undoStack;
        int i = 1;
        while (curr != nullptr) {
            cout << "  " << i++ << ". " << curr->actionType;
            if (curr->seatNumber != -1) cout << " | Seat " << curr->seatNumber;
            if (curr->coachID    != -1) cout << " | Coach " << curr->coachID
                                             << " (Train " << curr->trainID << ")";
            if (curr->trainID != -1) cout << " | Train " << curr->trainID;
            cout << "\n";
            curr = curr->next;
        }
    }
    cout << "--- Redo Stack (top = most recently undone) ---\n";
    if (redoStack == nullptr) {
        cout << "  (empty)\n";
    } else {
        CommandRecord* curr = redoStack;
        int i = 1;
        while (curr != nullptr) {
            cout << "  " << i++ << ". " << curr->actionType;
            if (curr->seatNumber != -1) cout << " | Seat " << curr->seatNumber;
            if (curr->coachID    != -1) cout << " | Coach " << curr->coachID
                                             << " (Train " << curr->trainID << ")";
            if (curr->trainID != -1) cout << " | Train " << curr->trainID;
            cout << "\n";
            curr = curr->next;
        }
    }
    cout << "-----------------------------------------------\n";
}
