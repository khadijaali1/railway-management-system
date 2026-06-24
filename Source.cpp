// ============================================================
//  THE IRON NEXUS  -  Interactive Menu Driver
//  Modules:
//    1. Train Registry     (AVL Tree)
//    2. Coach Management   (Doubly Linked List)
//    3. Track Network      (Weighted Graph + Dijkstra)
//    4. Seating Chart      (Hash Table + BST)
//    5. Operation Log      (Stack)
//    6. File Manager       (Save / Load)
//    7. Undo / Redo        (Command Pattern)
// ============================================================

#include "fileMenuFtn.h"
#include "undoRedoFtn.h"
#include "undoDemoFtn.h"
#include "libraries.h"

// --- Node / struct headers ---
#include "coachNode.h"
#include "SeatNode.h"
#include "networkNode.h"
#include "logNode.h"

// --- Class declaration headers ---
#include "coach.h"
#include "Seats.h"
#include "network.h"
#include "log.h"
#include "trainNode.h"
#include "train.h"

// --- Implementation headers ---
#include "logFtn.h"
#include "engineerFtn.h"
#include "SeatFtn.h"
#include "networkFtn.h"
#include "trainFtn.h"

using namespace std;


// =======================================================================
// Defining the COLOR MACROS instead of memorizing the color pallete code 
// =======================================================================


// ============================================================
//  GLOBALS
// ============================================================

OperationLog opLog;


// ============================================================
//  UI HELPERS
// ============================================================

void printLine(char c = '-', int width = 62)
{
    cout << COL_BLUE << "  ";
    for (int i = 0; i < width; i++)
        cout << c;
    cout << COL_RESET << "\n";
}

void printHeader(const string& title)
{
    cout << "\n";
    printLine('=');
    cout << COL_GOLD << "  " << title << "\n" << COL_RESET;
    printLine('=');
    cout << "\n";
}

void printSubHeader(const string& title)
{
    cout << "\n";
    printLine('-');
    cout << COL_CYAN << "  " << title << "\n" << COL_RESET;
    printLine('-');
    cout << "\n";
}

int getChoice(int min, int max)
{
    int choice;
    while (true)
    {
        cout << COL_BLUE << "  > " << COL_RESET;
        if (cin >> choice && choice >= min && choice <= max)
        {
            return choice;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << COL_RED << "  [!] Invalid input. Enter a number between "
            << min << " and " << max << ".\n" << COL_RESET;
        cout << COL_BLUE << "  > " << COL_RESET;
    }
}

string getStringInput(const string& prompt)
{
    string val;
    cout << COL_SILVER << "  " << prompt << COL_RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, val);
    return val;
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause()
{
    cout << "\n" << COL_DIM << "  Press ENTER to continue..." << COL_RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string getStringInputNoFlush(const string& prompt)
{
    string val;
    cout << COL_SILVER << "  " << prompt << COL_RESET;
    getline(cin, val);
    return val;
}

int getIntInput(const string& prompt)
{
    int val;
    cout << COL_SILVER << "  " << prompt << COL_RESET;
    while (!(cin >> val))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << COL_RED << "  [!] Enter a valid integer.\n" << COL_RESET;
        cout << COL_SILVER << "  " << prompt << COL_RESET;
    }
    return val;
}


// ============================================================
//  INITIAL SAMPLE SETUP
// ============================================================

void setupInitialSample(TrainRegistry& registry,
    TrackNetwork& net,
    SeatingChart& chart,
    UndoRedo& ur)
{
    clearScreen();
    printHeader("SETTING UP INITIAL SAMPLE DATA");
    cout << COL_SILVER << "  Initializing sample trains, coaches, stations, and routes...\n\n" << COL_RESET;

    try
    {
        // -------- TRAINS --------
        cout << COL_CYAN << "  [*] Adding sample trains...\n" << COL_RESET;
        registry.registerTrain(101, "Muzaffarabad Express");
        registry.registerTrain(102, "Islamabad Premium");
        registry.registerTrain(103, "Local Commuter");
        registry.registerTrain(104, "Twin City Carrier");
        opLog.push("SAMPLE_SETUP", "Trains initialized: 4 trains added");

        // -------- COACHES --------
        cout << COL_CYAN << "  [*] Adding sample coaches...\n" << COL_RESET;

        TrainNode* t1 = registry.findTrain(101);
        if (!t1->trainCoaches)
            t1->trainCoaches = new CoachList();
        t1->trainCoaches->addCoachByType(1001, "VIP");
        t1->trainCoaches->addCoachByType(1002, "VIP");
        t1->trainCoaches->addCoachByType(1003, "Economy");
        t1->trainCoaches->addCoachByType(1004, "Normal");

        TrainNode* t2 = registry.findTrain(102);
        if (!t2->trainCoaches)
            t2->trainCoaches = new CoachList();
        t2->trainCoaches->addCoachByType(2001, "VIP");
        t2->trainCoaches->addCoachByType(2002, "Economy");
        t2->trainCoaches->addCoachByType(2003, "Economy");

        TrainNode* t3 = registry.findTrain(103);
        if (!t3->trainCoaches)
            t3->trainCoaches = new CoachList();
        t3->trainCoaches->addCoachByType(3001, "Normal");
        t3->trainCoaches->addCoachByType(3002, "Normal");
        t3->trainCoaches->addCoachByType(3003, "Economy");

        TrainNode* t4 = registry.findTrain(104);
        if (!t4->trainCoaches)
            t4->trainCoaches = new CoachList();
        t4->trainCoaches->addCoachByType(4001, "Normal");

        opLog.push("SAMPLE_SETUP", "Coaches initialized: 11 coaches across 4 trains");

        // -------- STATIONS --------
        cout << COL_CYAN << "  [*] Adding sample stations...\n" << COL_RESET;
        net.addStation(1, "Chatter Chowk");
        net.addStation(2, "T chowk");
        net.addStation(3, "26 Number");
        net.addStation(4, "faizabad");
        net.addStation(5, "metro station saddar");
        net.addStation(6, "gojra pass");
        net.addStation(7, "Isalamabad Airport");
        opLog.push("SAMPLE_SETUP", "Stations initialized: 7 major stations");

        // -------- ROUTES --------
        cout << COL_CYAN << "  [*] Adding sample routes (distances in km)...\n" << COL_RESET;
        net.addRoute(1, 2, 210);
        net.addRoute(2, 3, 250);
        net.addRoute(3, 4, 380);
        net.addRoute(4, 5, 250);
        net.addRoute(1, 4, 780);
        net.addRoute(3, 6, 1200);
        net.addRoute(6, 7, 160);
        net.addRoute(2, 6, 1400);
        opLog.push("SAMPLE_SETUP", "Routes initialized: 8 routes with distances");

        // -------- SEATING CHART --------
        cout << COL_CYAN << "  [*] Setting up seating chart for Train 101...\n" << COL_RESET;
        chart.syncWithTrain(t1->trainCoaches->getHead());

        cout << "\n";
        printLine('=');
        cout << COL_GREEN << "  [OK] SAMPLE DATA SETUP COMPLETE!\n" << COL_RESET;
        cout << COL_SILVER;
        cout << "  \n";
        cout << "  Summary:\n";
        cout << "    " << COL_GOLD << "•" << COL_SILVER << " 4 Trains registered\n";
        cout << "    " << COL_GOLD << "•" << COL_SILVER << " 11 Coaches across trains\n";
        cout << "    " << COL_GOLD << "•" << COL_SILVER << " 7 Railway Stations\n";
        cout << "    " << COL_GOLD << "•" << COL_SILVER << " 8 Routes with distances\n";
        cout << "    " << COL_GOLD << "•" << COL_SILVER << " Seating chart configured with 5 bookings\n";
        cout << "\n" << COL_DIM << "  You can now explore all modules with pre-loaded data.\n" << COL_RESET;
        printLine('=');
        cout << "\n";
    }
    catch (const exception& e)
    {
        cout << COL_RED << "\n  [ERROR] Setup failed: " << e.what() << "\n" << COL_RESET;
    }

    pause();
}


// ============================================================
//  WELCOME SCREEN
// ============================================================

void showWelcome()
{
    clearScreen();
    cout << "\n\n";

    cout << COL_BLUE;
    printLine('=');
    cout << "\n";
    cout << "        _______ _   _ ______    _____  _____   ____  _    _    \n";
    cout << "       |__   __| | | |  ____|  |_   _||  __ \\\\/ __ \\| \\\\ | |   \n";
    cout << "          | |  | |_| | |__       | |  | |__) | |  | |  \\\\| |   \n";
    cout << "          | |  |  _  |  __|      | |  |  _  /| |  | | .  ` |   \n";
    cout << "          | |  | | | | |____    _| |_ | |\\\\\\\\| |__| | |\\\\  |   \n";
    cout << "          |_|  |_| |_|______|  |_____||_| \\\\\\\\\\____/|_| \\\\_|   \n";
    cout << "\n";
    cout << COL_GOLD;
    cout << "              N  E  X  U  S      v1.0\n";
    cout << COL_DIM;
    cout << "          Railway Management & Routing System\n";
    cout << "\n";
    cout << COL_BLUE;
    printLine('=');
    cout << COL_SILVER;
    cout << "\n";
    cout << "  Welcome! This system manages train registries, coach\n";
    cout << "  configurations, track networks, seating charts, and more.\n";
    cout << COL_RESET;
    cout << "\n";
    pause();
}


// ============================================================
//  MODULE 1 - TRAIN REGISTRY (AVL Tree)
// ============================================================

void menuTrainRegistry(TrainRegistry& registry, UndoRedo& ur)
{
    int choice;
    do
    {
        clearScreen();
        printHeader("MODULE 1  |  TRAIN REGISTRY  (AVL Tree)");
        cout << COL_BLUE << "   [1] " << COL_SILVER << " Register a new train\n";
        cout << COL_BLUE << "   [2] " << COL_SILVER << " Search train by ID\n";
        cout << COL_BLUE << "   [3] " << COL_SILVER << " Delete a train\n";
        cout << COL_BLUE << "   [4] " << COL_SILVER << " Print traversal (Inorder / Preorder / Postorder)\n";
        cout << COL_DIM << "   [0]  Back to Main Menu\n" << COL_RESET;
        printLine();
        choice = getChoice(0, 4);

        if (choice == 1)
        {
            printSubHeader("Register New Train");
            int id = getIntInput("Enter Train ID   : ");
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string name = getStringInputNoFlush("Enter Train Name : ");
            try
            {
                registry.registerTrain(id, name);
                ur.recordTrainAdded(id, name);
                opLog.push("TRAIN_REGISTERED", "ID=" + to_string(id) + " Name=" + name);
                
                cout << COL_GREEN << "\n  [OK] Train " << id << " registered successfully.\n" << COL_RESET;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 2)
        {
            printSubHeader("Search Train by ID");
            int id = getIntInput("Enter Train ID : ");
            try
            {
                TrainNode* t = registry.findTrain(id);
                (void)t;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 3)
        {
            printSubHeader("Delete Train");
            int id = getIntInput("Enter Train ID to delete : ");
            string name;
            cout << "Enter Train Name" << endl;
            cin >> name;
            try
            {
                registry.deleteTrain(id);
                ur.recordTrainRemoved(id, name);
                opLog.push("TRAIN_DELETED", "ID=" + to_string(id));
                cout << COL_GREEN << "\n  [OK] Train " << id << " deleted.\n" << COL_RESET;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 4)
        {
            printSubHeader("Print Traversal");
            cout << COL_BLUE << "   [1] " << COL_SILVER << " Inorder\n";
            cout << COL_BLUE << "   [2] " << COL_SILVER << " Preorder\n";
            cout << COL_BLUE << "   [3] " << COL_SILVER << " Postorder\n" << COL_RESET;
            printLine();
            int t = getChoice(1, 3);
            string order = (t == 1) ? "inorder" : (t == 2) ? "preorder" : "postorder";
            cout << COL_CYAN << "\n  -- " << order << " traversal --\n" << COL_RESET;
            registry.printTraversal(order);
            cout << "\n";
            pause();
        }

    } while (choice != 0);
}


// ============================================================
//  MODULE 2 - COACH MANAGEMENT (Doubly Linked List)
// ============================================================

void menuCoachManagement(TrainRegistry& registry,
    SeatingChart& chart,
    UndoRedo& ur)
{
    int choice;
    do
    {
        clearScreen();
        printHeader("MODULE 2  |  COACH MANAGEMENT  (Doubly Linked List)");
        cout << COL_BLUE << "   [1] " << COL_SILVER << " Add coach to a train\n";
        cout << COL_BLUE << "   [2] " << COL_SILVER << " Remove coach from a train\n";
        cout << COL_BLUE << "   [3] " << COL_SILVER << " Print coach composition\n";
        cout << COL_BLUE << "   [4] " << COL_SILVER << " Reverse train coaches\n";
        cout << COL_DIM << "   [0]  Back to Main Menu\n" << COL_RESET;
        printLine();
        choice = getChoice(0, 4);

        if (choice == 1)
        {
            printSubHeader("Add Coach");
            int trainID = getIntInput("Enter Train ID        : ");
            int coachID = getIntInput("Enter Coach ID        : ");
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string cls = getStringInputNoFlush("Coach Class (VIP/Economy/Normal) : ");
            try
            {
                TrainNode* t = registry.findTrain(trainID);
                if (!t->trainCoaches)
                    t->trainCoaches = new CoachList();
                t->trainCoaches->addCoachByType(coachID, cls);
                ur.recordCoachAdded(trainID, coachID, cls);
                opLog.push("COACH_ADDED",
                    "Train=" + to_string(trainID) +
                    " Coach=" + to_string(coachID) +
                    " Class=" + cls);
                cout << COL_GREEN << "\n  [OK] Coach added.\n" << COL_RESET;
                
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 2)
        {
            printSubHeader("Remove Coach");
            int trainID = getIntInput("Enter Train ID  : ");
            int coachID = getIntInput("Enter Coach ID  : ");
            try
            {
                TrainNode* t = registry.findTrain(trainID);
                if (!t->trainCoaches)
                    throw runtime_error("No coaches on this train.");

                string cls = "Unknown";
                CoachNode* cur = t->trainCoaches->getHead();
                while (cur)
                {
                    if (cur->coachID == coachID)
                    {
                        cls = cur->coachClass;
                        break;
                    }
                    cur = cur->next;
                }

                t->trainCoaches->removeCoach(coachID);
                ur.recordCoachRemoved(trainID, coachID, cls);
                opLog.push("COACH_REMOVED",
                    "Train=" + to_string(trainID) +
                    " Coach=" + to_string(coachID));
                cout << COL_GREEN << "\n  [OK] Coach removed.\n" << COL_RESET;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 3)
        {
            printSubHeader("Coach Composition");
            int trainID = getIntInput("Enter Train ID : ");
            try
            {
                TrainNode* t = registry.findTrain(trainID);
                if (!t->trainCoaches)
                {
                    cout << COL_DIM << "\n  No coaches registered.\n" << COL_RESET;
                }
                else
                {
                    cout << "\n";
                    t->trainCoaches->printTrain();
                    cout << "\n";
                }
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 4)
        {
            printSubHeader("Reverse Train");
            int trainID = getIntInput("Enter Train ID : ");
            try
            {
                TrainNode* t = registry.findTrain(trainID);
                if (!t->trainCoaches)
                    throw runtime_error("No coaches to reverse.");
                t->trainCoaches->reverseTrain();
                cout << COL_GREEN << "\n  [OK] Coaches reversed.\n" << COL_RESET;
                t->trainCoaches->printTrain();
                cout << "\n";
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }

    } while (choice != 0);
}


// ============================================================
//  MODULE 3 - TRACK NETWORK (Weighted Graph + Dijkstra)
// ============================================================

void menuTrackNetwork(TrackNetwork& net)
{
    int choice;
    do
    {
        clearScreen();
        printHeader("MODULE 3  |  TRACK NETWORK  (Weighted Graph + Dijkstra)");
        cout << COL_BLUE << "   [1] " << COL_SILVER << " Add station\n";
        cout << COL_BLUE << "   [2] " << COL_SILVER << " Remove station\n";
        cout << COL_BLUE << "   [3] " << COL_SILVER << " Add route between stations\n";
        cout << COL_BLUE << "   [4] " << COL_SILVER << " Remove route\n";
        cout << COL_BLUE << "   [5] " << COL_SILVER << " Find shortest path (Dijkstra)\n";
        cout << COL_BLUE << "   [6] " << COL_SILVER << " Display all stations\n";
        cout << COL_BLUE << "   [7] " << COL_SILVER << " Display adjacency list\n";
        cout << COL_BLUE << "   [8] " << COL_SILVER << " Display adjacency matrix\n";
        cout << COL_DIM << "   [0]  Back to Main Menu\n" << COL_RESET;
        printLine();
        choice = getChoice(0, 8);

        if (choice == 1)
        {
            printSubHeader("Add Station");
            int id = getIntInput("Station ID   : ");
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string name = getStringInputNoFlush("Station Name : ");
            try
            {
                net.addStation(id, name);
                opLog.push("STATION_ADDED", "ID=" + to_string(id) + " Name=" + name);
                cout << COL_GREEN << "\n  [OK] Station added.\n" << COL_RESET;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 2)
        {
            printSubHeader("Remove Station");
            int id = getIntInput("Station ID : ");
            try
            {
                net.removeStation(id);
                opLog.push("STATION_REMOVED", "ID=" + to_string(id));
                cout << COL_GREEN << "\n  [OK] Station removed.\n" << COL_RESET;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 3)
        {
            printSubHeader("Add Route");
            int from = getIntInput("From Station ID : ");
            int to = getIntInput("To Station ID   : ");
            int weight = getIntInput("Distance (km)   : ");
            try
            {
                net.addRoute(from, to, weight);
                opLog.push("ROUTE_ADDED",
                    to_string(from) + "<->" + to_string(to) +
                    " dist=" + to_string(weight));
                cout << COL_GREEN << "\n  [OK] Route added.\n" << COL_RESET;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 4)
        {
            printSubHeader("Remove Route");
            int from = getIntInput("From Station ID : ");
            int to = getIntInput("To Station ID   : ");
            try
            {
                net.removeRoute(from, to);
                opLog.push("ROUTE_REMOVED",
                    to_string(from) + "<->" + to_string(to));
                cout << COL_GREEN << "\n  [OK] Route removed.\n" << COL_RESET;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 5)
        {
            printSubHeader("Find Shortest Path");
            int from = getIntInput("Source Station ID      : ");
            int to = getIntInput("Destination Station ID : ");
            cout << "\n";
            try
            {
                net.findShortestPath(from, to);
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 6)
        {
            printSubHeader("All Stations");
            net.displayStations();
            pause();
        }
        else if (choice == 7)
        {
            printSubHeader("Adjacency List");
            net.displayNetwork();
            pause();
        }
        else if (choice == 8)
        {
            printSubHeader("Adjacency Matrix");
            net.displayAsMatrix();
            pause();
        }

    } while (choice != 0);
}


// ============================================================
//  MODULE 4 - SEATING CHART (Hash Table + BST)
// ============================================================

void menuSeatingChart(TrainRegistry& registry,
    SeatingChart& chart,
    UndoRedo& ur)
{
    int choice;
    do
    {
        clearScreen();
        printHeader("MODULE 4  |  SEATING CHART  (Hash Table + BST)");
        cout << COL_BLUE << "   [1] " << COL_SILVER << " Sync chart with a train's coaches\n";
        cout << COL_BLUE << "   [2] " << COL_SILVER << " Book a seat\n";
        cout << COL_BLUE << "   [3] " << COL_SILVER << " Cancel a seat booking\n";
        cout << COL_BLUE << "   [4] " << COL_SILVER << " Display all seats (BST inorder)\n";
        cout << COL_BLUE << "   [5] " << COL_SILVER << " Display visual seating grid\n";
        cout << COL_DIM << "   [0]  Back to Main Menu\n" << COL_RESET;
        printLine();
        choice = getChoice(0, 5);

        if (choice == 1)
        {
            printSubHeader("Sync with Train");
            int trainID = getIntInput("Enter Train ID : ");
            try
            {
                TrainNode* t = registry.findTrain(trainID);
                if (!t->trainCoaches)
                    throw runtime_error("No coaches on train " + to_string(trainID));
                chart.syncWithTrain(t->trainCoaches->getHead());
                opLog.push("SEAT_SYNC", "TrainID=" + to_string(trainID));
                cout << COL_GREEN << "\n  [OK] Seating chart synced with Train " << trainID << ".\n" << COL_RESET;
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 2)
        {
            printSubHeader("Book Seat");
            int seat = getIntInput("Seat Number : ");
            chart.fastBookSeat(seat);
            ur.recordSeatBooked(seat);
            opLog.push("SEAT_BOOKED", "Seat=" + to_string(seat));
            pause();
        }
        else if (choice == 3)
        {
            printSubHeader("Cancel Seat Booking");
            int seat = getIntInput("Seat Number : ");
            chart.cancelSeatBooking(seat);
            ur.recordSeatCancelled(seat);
            opLog.push("SEAT_CANCELLED", "Seat=" + to_string(seat));
            pause();
        }
        else if (choice == 4)
        {
            printSubHeader("All Seats (BST Inorder)");
            chart.displayAllSeats();
            pause();
        }
        else if (choice == 5)
        {
            printSubHeader("Visual Seating Grid");
            int trainID = getIntInput("Enter Train ID for grid : ");
            try
            {
                TrainNode* t = registry.findTrain(trainID);
                if (!t->trainCoaches)
                    throw runtime_error("No coaches on this train.");
                cout << "\n";
                chart.displaySeatingGrid(t->trainCoaches->getHead());
            }
            catch (const exception& e)
            {
                cout << COL_RED << "\n  [ERROR] " << e.what() << "\n" << COL_RESET;
            }
            pause();
        }

    } while (choice != 0);
}


// ============================================================
//  MODULE 5 - OPERATION LOG (Stack)
// ============================================================

void menuOperationLog()
{
    int choice;
    do
    {
        clearScreen();
        printHeader("MODULE 5  |  OPERATION LOG  (Stack)");
        cout << COL_BLUE << "   [1] " << COL_SILVER << " View latest entry (Peek)\n";
        cout << COL_BLUE << "   [2] " << COL_SILVER << " View full log\n";
        cout << COL_BLUE << "   [3] " << COL_SILVER << " Log size\n";
        cout << COL_DIM << "   [0]  Back to Main Menu\n" << COL_RESET;
        printLine();
        choice = getChoice(0, 3);

        if (choice == 1)
        {
            printSubHeader("Latest Log Entry");
            opLog.peek();
            pause();
        }
        else if (choice == 2)
        {
            printSubHeader("Full Operation Log");
            opLog.display();
            pause();
        }
        else if (choice == 3)
        {
            cout << COL_CYAN << "\n  Total operations logged: "
                << COL_GOLD << opLog.getSize() << "\n\n" << COL_RESET;
            pause();
        }

    } while (choice != 0);
}


// ============================================================
//  MODULE 6 - FILE MANAGER (Save / Load)
// ============================================================

void menuFileManager(FileManager& fm,
    TrainRegistry& registry)
{
    int choice;
    do
    {
        clearScreen();
        printHeader("MODULE 6  |  FILE MANAGER  (Save / Load)");

        cout << COL_GOLD << "   -- SAVE --\n" << COL_RESET;
        cout << COL_BLUE << "   [1] " << COL_SILVER << " Save trains\n";
        cout << COL_BLUE << "   [2] " << COL_SILVER << " Save coaches\n";
        cout << COL_BLUE << "   [3] " << COL_SILVER << " Save track network\n";
        cout << COL_BLUE << "   [4] " << COL_SILVER << " Save seating chart\n";
        cout << COL_BLUE << "   [5] " << COL_SILVER << " Save operation log\n";
        cout << COL_BLUE << "   [6] " << COL_SILVER << " Save ALL modules\n";

        cout << "\n" << COL_GOLD << "   -- LOAD --\n" << COL_RESET;
        cout << COL_BLUE << "   [7] " << COL_SILVER << " Load trains\n";
        cout << COL_BLUE << "   [8] " << COL_SILVER << " Load coaches\n";
        cout << COL_BLUE << "   [9] " << COL_SILVER << " Load track network\n";
        cout << COL_BLUE << "  [10] " << COL_SILVER << " Load seating chart\n";
        cout << COL_BLUE << "  [11] " << COL_SILVER << " Load operation log\n";
        cout << COL_BLUE << "  [12] " << COL_SILVER << " Load ALL modules\n";

        cout << "\n" << COL_DIM << "   [0]  Back to Main Menu\n" << COL_RESET;
        printLine();
        choice = getChoice(0, 12);

        if (choice == 1)
        {
            fm.saveTrains();
            cout << COL_GREEN << "\n  [OK] Trains saved.\n" << COL_RESET;
        }
        else if (choice == 2)
        {
            fm.saveCoaches();
            cout << COL_GREEN << "\n  [OK] Coaches saved.\n" << COL_RESET;
        }
        else if (choice == 3)
        {
            fm.saveNetwork();
            cout << COL_GREEN << "\n  [OK] Network saved.\n" << COL_RESET;
        }
        else if (choice == 4)
        {
            int id = getIntInput("Train ID this chart belongs to : ");
            fm.setSeatingTrainID(id);
            fm.saveSeats();
            cout << COL_GREEN << "\n  [OK] Seats saved.\n" << COL_RESET;
        }
        else if (choice == 5)
        {
            fm.saveLog();
            cout << COL_GREEN << "\n  [OK] Log saved.\n" << COL_RESET;
        }
        else if (choice == 6)
        {
            fm.saveTrains();
            fm.saveCoaches();
            fm.saveNetwork();
            fm.saveLog();
            int id = getIntInput("Seating chart Train ID (for seats save) : ");
            fm.setSeatingTrainID(id);
            fm.saveSeats();
            cout << COL_GREEN << "\n  [OK] All modules saved.\n" << COL_RESET;
        }
        else if (choice == 7)
        {
            fm.loadTrains();
            cout << COL_GREEN << "\n  [OK] Trains loaded.\n" << COL_RESET;
        }
        else if (choice == 8)
        {
            fm.loadCoaches();
            cout << COL_GREEN << "\n  [OK] Coaches loaded.\n" << COL_RESET;
        }
        else if (choice == 9)
        {
            fm.loadNetwork();
            cout << COL_GREEN << "\n  [OK] Network loaded.\n" << COL_RESET;
        }
        else if (choice == 10)
        {
            fm.loadSeats();
            cout << COL_GREEN << "\n  [OK] Seats loaded.\n" << COL_RESET;
        }
        else if (choice == 11)
        {
            fm.loadLog();
            cout << COL_GREEN << "\n  [OK] Log loaded.\n" << COL_RESET;
        }
        else if (choice == 12)
        {
            fm.loadTrains();
            fm.loadCoaches();
            fm.loadNetwork();
            fm.loadLog();
            int id = getIntInput("Seating chart Train ID (for seats load) : ");
            fm.setSeatingTrainID(id);
            fm.loadSeats();
            cout << COL_GREEN << "\n  [OK] All modules loaded.\n" << COL_RESET;
        }

        if (choice != 0)
            pause();

    } while (choice != 0);
}


// ============================================================
//  MODULE 7 - UNDO / REDO (Command Pattern)
// ============================================================

void menuUndoRedo(UndoRedo& ur)
{
    int choice;
    do
    {
        clearScreen();
        printHeader("MODULE 7  |  UNDO / REDO  (Command Pattern)");
        cout << COL_BLUE << "   [1] " << COL_SILVER << " Undo last action\n";
        cout << COL_BLUE << "   [2] " << COL_SILVER << " Redo last undone action\n";
        cout << COL_BLUE << "   [3] " << COL_SILVER << " View undo/redo stack status\n";
        cout << COL_DIM << "   [0]  Back to Main Menu\n" << COL_RESET;
        printLine();
        choice = getChoice(0, 3);

        if (choice == 1)
        {
            printSubHeader("Undo");
            if (!ur.canUndo())
                cout << COL_DIM << "\n  Nothing to undo.\n" << COL_RESET;
            else
            {
                ur.undo();
                cout << COL_GREEN << "\n  [OK] Last action undone.\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 2)
        {
            printSubHeader("Redo");
            if (!ur.canRedo())
                cout << COL_DIM << "\n  Nothing to redo.\n" << COL_RESET;
            else
            {
                ur.redo();
                cout << COL_GREEN << "\n  [OK] Action redone.\n" << COL_RESET;
            }
            pause();
        }
        else if (choice == 3)
        {
            printSubHeader("Stack Status");
            ur.displayStatus();
            pause();
        }

    } while (choice != 0);
}


// ============================================================
//  MAIN MENU
// ============================================================

void mainMenu(TrainRegistry& registry,
    TrackNetwork& net,
    SeatingChart& chart,
    FileManager& fm,
    UndoRedo& ur)
{
    int choice;
    do
    {
        clearScreen();
        cout << COL_BLUE;
        printLine('=');
        cout << '\n';
        cout << "  THE IRON NEXUS  |  Main Menu\n";
        cout << '\n';
        printLine('=');
        cout << COL_RESET;
        cout << "\n";
        cout << " " << COL_BLUE << "  [1] " << COL_SILVER << " Train Registry       (AVL Tree)\n";
        cout << " " << COL_BLUE << "  [2] " << COL_SILVER << " Coach Management     (Doubly Linked List)\n";
        cout << " " << COL_BLUE << "  [3] " << COL_SILVER << " Track Network        (Weighted Graph + Dijkstra)\n";
        cout << " " << COL_BLUE << "  [4] " << COL_SILVER << " Seating Chart        (Hash Table + BST)\n";
        cout << " " << COL_BLUE << "  [5] " << COL_SILVER << " Operation Log        (Stack)\n";
        cout << " " << COL_BLUE << "  [6] " << COL_SILVER << " File Manager         (Save / Load)\n";
        cout << " " << COL_BLUE << "  [7] " << COL_SILVER << " Undo / Redo          (Command Pattern)\n";
        cout << " " << COL_BLUE << "  [8] " << COL_SILVER << " Set Up Initial Sample\n";
        cout << "\n";
        cout << " " << COL_DIM << "  [0]  Exit\n" << COL_RESET;
        cout << "\n";
        cout << COL_BLUE;
        printLine('=');
        cout << COL_RESET;
        choice = getChoice(0, 8);

        switch (choice)
        {
        case 1: menuTrainRegistry(registry, ur);              break;
        case 2: menuCoachManagement(registry, chart, ur); break;
        case 3: menuTrackNetwork(net);                    break;
        case 4: menuSeatingChart(registry, chart, ur);    break;
        case 5: menuOperationLog();                       break;
        case 6: menuFileManager(fm, registry);            break;
        case 7: menuUndoRedo(ur);                         break;
        case 8: setupInitialSample(registry, net, chart, ur); break;
        }

    } while (choice != 0);
}


// ============================================================
//  ENTRY POINT
// ============================================================

int main()
{
    showWelcome();

    TrainRegistry   registry;
    TrackNetwork    net;
    SeatingChart    chart;
    FileManager     fm(registry, net, chart, opLog);
    UndoRedo        ur(registry, chart, opLog);

    mainMenu(registry, net, chart, fm, ur);

    clearScreen();
    cout << COL_BLUE;
    printLine('=');
    cout << COL_GOLD << "  Thank you for using The Iron Nexus. Goodbye!\n" << COL_RESET;
    cout << COL_BLUE;
    printLine('=');
    cout << COL_RESET << "\n";
    return 0;
}










































//// ============================================================
////  THE IRON NEXUS - Test Driver
////  Modules: 1 (Train Registry)  2 (Coach Management)
////           3 (Track Network)   4 (Seating Chart)
////           5 (Operation Log)
//// ============================================================
//
//#include "fileMenuFtn.h"
//#include "undoRedoFtn.h"
//#include "undoDemoFtn.h"
//#include "libraries.h"
//
//// --- Node / struct headers ---
//#include "coachNode.h"
//#include "SeatNode.h"
//#include "networkNode.h"
//#include "logNode.h"
//
//// --- Class declaration headers ---
//#include "coach.h"
//#include "Seats.h"
//#include "network.h"
//#include "log.h"
//#include "trainNode.h"
//#include "train.h"
//
//// --- Implementation headers ---
//#include "logFtn.h"
//#include "engineerFtn.h"
//#include "SeatFtn.h"
//#include "networkFtn.h"
//#include "trainFtn.h"
//
//// Global operation log ? all modules reference this via extern
//OperationLog opLog;
//
//void banner(const string& title) {
//    cout << "\n";
//    cout << "============================================================\n";
//    cout << "  " << title << "\n";
//    cout << "============================================================\n";
//}
//
//int main() {
//
//    // --------------------------------------------------------
//    //  MODULE 1 - TRAIN REGISTRY (AVL Tree)
//    // --------------------------------------------------------
//    banner("MODULE 1: TRAIN REGISTRY");
//
//    TrainRegistry registry;
//
//    cout << "\n>> Registering trains...\n";
//    registry.registerTrain(101, "Express Alpha");
//    registry.registerTrain(55, "Night Rider");
//    registry.registerTrain(200, "Mountain Hawk");
//    registry.registerTrain(30, "Desert Wind");
//    registry.registerTrain(150, "Coastal Breeze");
//
//    cout << "\n>> Inorder traversal (sorted by ID: 30 55 101 150 200):\n";
//    registry.printTraversal("inorder");
//    cout << "\n";
//
//    cout << "\n>> Preorder traversal:\n";
//    registry.printTraversal("preorder");
//    cout << "\n";
//
//    cout << "\n>> Postorder traversal:\n";
//    registry.printTraversal("postorder");
//    cout << "\n";
//
//    cout << "\n>> Registering duplicate Train ID 101 (expect error):\n";
//    try { registry.registerTrain(101, "Fake Train"); }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Searching for Train ID 55:\n";
//    TrainNode* trainA = registry.findTrain(55);
//    (void)trainA;
//
//    cout << "\n>> Searching for non-existent Train ID 999 (expect error):\n";
//    try { registry.findTrain(999); }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Deleting Train ID 30 (Desert Wind):\n";
//    registry.deleteTrain(30);
//
//    cout << "\n>> Inorder after deletion (30 gone: 55 101 150 200):\n";
//    registry.printTraversal("inorder");
//    cout << "\n";
//
//    cout << "\n>> Deleting non-existent Train ID 999 (expect error):\n";
//    try { registry.deleteTrain(999); }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//
//    // --------------------------------------------------------
//    //  MODULE 2 - COACH MANAGEMENT (Doubly Linked List)
//    // --------------------------------------------------------
//    banner("MODULE 2: COACH MANAGEMENT");
//
//    TrainNode* trainB = registry.findTrain(101);
//    trainB->trainCoaches = new CoachList();
//
//    cout << "\n>> Adding 2x VIP, 2x Economy, 1x Normal coaches:\n";
//    trainB->trainCoaches->addCoachByType(1, "VIP");
//    trainB->trainCoaches->addCoachByType(2, "VIP");
//    trainB->trainCoaches->addCoachByType(3, "Economy");
//    trainB->trainCoaches->addCoachByType(4, "Economy");
//    trainB->trainCoaches->addCoachByType(5, "Normal");
//
//    cout << "\n>> Composition (expected: VIP1->VIP2->Eco3->Eco4->Nor5):\n";
//    trainB->trainCoaches->printTrain();
//
//    cout << "\n>> Adding invalid coach class 'Luxury' (expect error):\n";
//    try { trainB->trainCoaches->addCoachByType(6, "Luxury"); }
//    catch (const invalid_argument& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Removing Coach ID 3 (first Economy):\n";
//    trainB->trainCoaches->removeCoach(3);
//    trainB->trainCoaches->printTrain();
//
//    cout << "\n>> Removing non-existent Coach ID 99 (expect error):\n";
//    try { trainB->trainCoaches->removeCoach(99); }
//    catch (const invalid_argument& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Reversing the train:\n";
//    trainB->trainCoaches->reverseTrain();
//    trainB->trainCoaches->printTrain();
//
//    cout << "\n>> Reversing back:\n";
//    trainB->trainCoaches->reverseTrain();
//    trainB->trainCoaches->printTrain();
//
//    cout << "\n>> Reversing a single-coach train (expect error):\n";
//    try {
//        CoachList singleCoach;
//        singleCoach.addCoachByType(10, "Economy");
//        singleCoach.reverseTrain();
//    }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//
//    // --------------------------------------------------------
//    //  MODULE 4 - SEATING CHART (Hash Table + BST)
//    // --------------------------------------------------------
//    banner("MODULE 4: SEATING CHART");
//
//    SeatingChart chart;
//
//    cout << "\n>> Syncing with Train 101 coaches:\n";
//    chart.syncWithTrain(trainB->trainCoaches->getHead());
//
//    cout << "\n>> Booking seats 1, 15, 22, 41, 61:\n";
//    chart.fastBookSeat(1);
//    chart.fastBookSeat(15);
//    chart.fastBookSeat(22);
//    chart.fastBookSeat(41);
//    chart.fastBookSeat(61);
//
//    cout << "\n>> Booking seat 1 again (expect already-booked warning):\n";
//    chart.fastBookSeat(1);
//
//    cout << "\n>> Booking seat 999 (expect not-found error):\n";
//    chart.fastBookSeat(999);
//
//    cout << "\n>> Full seat manifest via BST inorder:\n";
//    chart.displayAllSeats();
//
//    cout << "\n>> Visual seating grid (booked seats in quotes):\n";
//    chart.displaySeatingGrid(trainB->trainCoaches->getHead());
//
//    cout << "\n>> Syncing with nullptr/empty train (expect cleared message):\n";
//    chart.syncWithTrain(nullptr);
//
//
//    // --------------------------------------------------------
//    //  MODULE 3 - TRACK NETWORK (Graph + Dijkstra)
//    // --------------------------------------------------------
//    banner("MODULE 3: TRACK NETWORK");
//
//    TrackNetwork net;
//
//    cout << "\n>> Registering 6 station hubs:\n";
//    net.addStation(1, "Karachi");
//    net.addStation(2, "Lahore");
//    net.addStation(3, "Islamabad");
//    net.addStation(4, "Peshawar");
//    net.addStation(5, "Quetta");
//    net.addStation(6, "Multan");
//    net.displayStations();
//
//    cout << "\n>> Duplicate station ID (expect error):\n";
//    try { net.addStation(3, "Fake City"); }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Adding tracks between stations:\n";
//    net.addRoute(1, 2, 1200);
//    net.addRoute(2, 3, 380);
//    net.addRoute(3, 4, 175);
//    net.addRoute(1, 6, 1050);
//    net.addRoute(6, 2, 340);
//    net.addRoute(5, 1, 690);
//    net.addRoute(5, 6, 1010);
//
//    cout << "\n>> Duplicate route (expect error):\n";
//    try { net.addRoute(1, 2, 999); }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Self-loop (expect error):\n";
//    try { net.addRoute(2, 2, 10); }
//    catch (const invalid_argument& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Non-positive weight (expect error):\n";
//    try { net.addRoute(2, 4, 0); }
//    catch (const invalid_argument& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Full network (adjacency list view):\n";
//    net.displayNetwork();
//
//    cout << "\n>> Adjacency matrix:\n";
//    net.displayAsMatrix();
//
//    cout << "\n>> Karachi -> Lahore (direct=1200 wins over via Multan=1390):\n";
//    net.findShortestPath(1, 2);
//
//    cout << "\n>> Karachi -> Islamabad:\n";
//    net.findShortestPath(1, 3);
//
//    cout << "\n>> Karachi -> Peshawar:\n";
//    net.findShortestPath(1, 4);
//
//    cout << "\n>> Quetta -> Peshawar (crosses full network):\n";
//    net.findShortestPath(5, 4);
//
//    cout << "\n>> Same station Karachi -> Karachi:\n";
//    net.findShortestPath(1, 1);
//
//    cout << "\n>> Adding isolated station Gwadar:\n";
//    net.addStation(7, "Gwadar");
//
//    cout << "\n>> Karachi -> Gwadar (expect no-path):\n";
//    net.findShortestPath(1, 7);
//
//    cout << "\n>> Non-existent station ID 99 (expect error):\n";
//    try { net.findShortestPath(1, 99); }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Removing route Lahore <-> Islamabad:\n";
//    net.removeRoute(2, 3);
//
//    cout << "\n>> Lahore -> Peshawar after link removed (expect no path):\n";
//    net.findShortestPath(2, 4);
//
//    cout << "\n>> Removing station Multan (ID 6):\n";
//    net.removeStation(6);
//
//    cout << "\n>> Karachi -> Lahore after Multan removed:\n";
//    net.findShortestPath(1, 2);
//
//    cout << "\n>> Removing non-existent route (expect error):\n";
//    try { net.removeRoute(2, 3); }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//    cout << "\n>> Removing non-existent station 99 (expect error):\n";
//    try { net.removeStation(99); }
//    catch (const runtime_error& e) { cout << "[CAUGHT] " << e.what() << "\n"; }
//
//
//    // --------------------------------------------------------
//    //  MODULE 5 - OPERATION LOG (Stack)
//    // --------------------------------------------------------
//    banner("MODULE 5: OPERATION LOG");
//
//    cout << "\n>> Most recent operation (peek):\n";
//    opLog.peek();
//
//    cout << "\n>> Total operations logged: " << opLog.getSize() << "\n";
//
//    cout << "\n>> Full log (most recent first):\n";
//    opLog.display();
//
//
//    banner("ALL TESTS COMPLETE");
//    cout << "\n";
//
//    // undo/redo demo
//    undoRedoDemo(registry, chart, opLog);
//
//    // file handling menu
//    fileHandlingMenu(registry, net, chart, opLog);
//
//    return 0;
//}