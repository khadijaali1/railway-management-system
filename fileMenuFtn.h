#pragma once
#include "fileManager.h"
#include "fileManagerFtn.h"

//------------------------------------------------------------------------
// fileHandlingMenu
// Interactive CLI menu for saving and loading each module individually,
// or all modules at once. Call this at the end of main() after all
// module objects are constructed and populated.
//
// Parameters match the globals already present in Source.cpp:
//   registry  - Module 1 TrainRegistry
//   net       - Module 3 TrackNetwork
//   chart     - Module 4 SeatingChart
//   opLog     - Module 5 OperationLog (global)
//------------------------------------------------------------------------
void fileHandlingMenu(TrainRegistry& registry, TrackNetwork& net,
                      SeatingChart& chart, OperationLog& opLog)
{
    FileManager fm(registry, net, chart, opLog);
    int choice = -1;

    while (choice != 0) {
        cout << "\n";
        cout << "============================================================\n";
        cout << "  IRON NEXUS - File Handling\n";
        cout << "============================================================\n";
        cout << "  SAVE\n";
        cout << "  1.  Save Train Registry        -> trains.txt\n";
        cout << "  2.  Save Coach Data            -> coaches.txt\n";
        cout << "  3.  Save Track Network         -> network.txt\n";
        cout << "  4.  Save Seating Chart         -> seats.txt\n";
        cout << "  5.  Save Operation Log         -> log.txt\n";
        cout << "  6.  Save All Modules\n";
        cout << "\n";
        cout << "  LOAD\n";
        cout << "  7.  Load Train Registry        <- trains.txt\n";
        cout << "  8.  Load Coach Data            <- coaches.txt\n";
        cout << "  9.  Load Track Network         <- network.txt\n";
        cout << "  10. Load Seating Chart         <- seats.txt\n";
        cout << "  11. Load Operation Log         <- log.txt\n";
        cout << "  12. Load All Modules\n";
        cout << "\n";
        cout << "  0.  Exit\n";
        cout << "============================================================\n";
        cout << "  Choice: ";
        cin  >> choice;

        switch (choice) {

            case 1:
                fm.saveTrains();
                fm.saveTrainsStructural();      // BONUS: also writes trains_tree.txt
                break;

            case 2:
                fm.saveCoaches();
                break;

            case 3:
                fm.saveNetwork();
                fm.saveNetworkMatrix();         // BONUS: also writes network_matrix.txt
                break;

            case 4: {
                int tid;
                cout << "  Enter the Train ID the seating chart is synced with"
                     << " (-1 if not synced): ";
                cin  >> tid;
                fm.setSeatingTrainID(tid);
                fm.saveSeats();
                break;
            }

            case 5:
                fm.saveLog();
                break;

            case 6: {
                int tid;
                cout << "  Enter the Train ID the seating chart is synced with"
                     << " (-1 if not synced): ";
                cin  >> tid;
                fm.setSeatingTrainID(tid);
                fm.saveAll();
                break;
            }

            case 7:
                fm.loadTrains();
                break;

            case 8:
                fm.loadCoaches();
                break;

            case 9:
                fm.loadNetwork();
                break;

            case 10:
                fm.loadSeats();
                break;

            case 11:
                fm.loadLog();
                break;

            case 12:
                fm.loadAll();
                break;

            case 0:
                cout << "[FILE MANAGER] Exiting file menu.\n";
                break;

            default:
                cout << "[ERROR] Invalid choice. Please enter 0-12.\n";
                break;
        }
    }
}
