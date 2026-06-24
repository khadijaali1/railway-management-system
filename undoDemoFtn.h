#pragma once
#include "undoRedo.h"
#include "undoRedoFtn.h"

//------------------------------------------------------------------------
// undoRedoDemo
// Self-contained walkthrough of the undo/redo system called from main().
// Shows seat booking undo/redo and coach add/remove undo/redo.
//------------------------------------------------------------------------
void undoRedoDemo(TrainRegistry& registry, SeatingChart& chart, OperationLog& opLog)
{
    cout << "\n";
    cout << "============================================================\n";
    cout << "  UNDO / REDO SYSTEM DEMO\n";
    cout << "============================================================\n";

    UndoRedo ur(registry, chart, opLog);

    // Sync the seating chart with train 101 so we have live seats
    TrainNode* t = registry.findTrain(101);
    if (t == nullptr || t->trainCoaches == nullptr) {
        cout << "[DEMO] Train 101 not found. Skipping undo/redo demo.\n";
        return;
    }
    chart.syncWithTrain(t->trainCoaches->getHead());

    //--------------------------------------------------------------------
    // PART A  Seat booking undo/redo
    //--------------------------------------------------------------------
    cout << "\n[DEMO] Book seat 5 and seat 10\n";
    chart.fastBookSeat(5);   ur.recordSeatBooked(5);
    chart.fastBookSeat(10);  ur.recordSeatBooked(10);
    ur.displayStatus();

    cout << "\n[DEMO] UNDO -- should cancel seat 10 (most recent)\n";
    ur.undo();
    ur.displayStatus();

    cout << "\n[DEMO] UNDO -- should cancel seat 5\n";
    ur.undo();
    ur.displayStatus();

    cout << "\n[DEMO] REDO -- should re-book seat 5\n";
    ur.redo();
    ur.displayStatus();

    cout << "\n[DEMO] UNDO on empty stack -- should print 'nothing to undo'\n";
    ur.undo();

    cout << "\n[DEMO] Cancel seat 5 directly, then undo the cancel\n";
    chart.cancelSeatBooking(5);  ur.recordSeatCancelled(5);
    ur.displayStatus();
    cout << "\n[DEMO] UNDO -- should re-book seat 5\n";
    ur.undo();
    ur.displayStatus();

    //--------------------------------------------------------------------
    // PART B  Coach add/remove undo/redo
    //--------------------------------------------------------------------
    cout << "\n[DEMO] Add coach 6 (VIP) to train 101, then undo it\n";
    t = registry.findTrain(101);
    if (t && t->trainCoaches) {
        t->trainCoaches->addCoachByType(6, "VIP");
        ur.recordCoachAdded(101, 6, "VIP");

        cout << "\n  Coach list after add:\n";
        t->trainCoaches->printTrain();
        ur.displayStatus();

        cout << "\n[DEMO] UNDO -- should remove coach 6\n";
        ur.undo();
        cout << "\n  Coach list after undo:\n";
        t->trainCoaches->printTrain();
        ur.displayStatus();

        cout << "\n[DEMO] REDO -- should re-add coach 6\n";
        ur.redo();
        cout << "\n  Coach list after redo:\n";
        t->trainCoaches->printTrain();
        ur.displayStatus();

        // Clean up: undo the redo so train 101 is back to its demo state
        ur.undo();
    }

    cout << "\n============================================================\n";
    cout << "  UNDO / REDO DEMO COMPLETE\n";
    cout << "============================================================\n\n";
}
