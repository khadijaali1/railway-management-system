#pragma once
#include "fileManager.h"

//=======================================================================
// MODULE 1: TRAIN REGISTRY  (AVL Tree)
//=======================================================================

//-----------------------------------------------------------------------
// saveTrainsInOrder
// In-order traversal: visits nodes sorted by trainID (smallest to largest).
// Writing in-order means the file is sorted, and loadTrains() can call
// registerTrain() for each line without worrying about duplicates.
//-----------------------------------------------------------------------
void FileManager::saveTrainsInOrder(TrainNode* node, ofstream& out) const {
    if (node == nullptr) return;
    saveTrainsInOrder(node->left, out);
    out << node->trainID << "|" << node->trainName << "\n";
    saveTrainsInOrder(node->right, out);
}

//-----------------------------------------------------------------------
// treeStructureHelper  [BONUS]
// Pre-order traversal with depth-based indentation.
// Produces a human-readable file that shows the AVL tree hierarchy:
//   [ID] Name          <- root (depth 0)
//       [ID] Name      <- left child (depth 1)
//           [NULL]     <- null leaf
//       [ID] Name      <- right child (depth 1)
//-----------------------------------------------------------------------
void FileManager::treeStructureHelper(TrainNode* node, ofstream& out, int depth) const {
    string indent(depth * 4, ' ');
    if (node == nullptr) {
        out << indent << "[NULL]\n";
        return;
    }
    out << indent << "[" << node->trainID << "] " << node->trainName << "\n";
    treeStructureHelper(node->left,  out, depth + 1);
    treeStructureHelper(node->right, out, depth + 1);
}

//-----------------------------------------------------------------------
// saveTrains
// Saves all registered trains in sorted order (in-order traversal).
// File format:
//   IRON_NEXUS_TRAINS
//   TRAINID|TRAINNAME
//   ...
//   END
//-----------------------------------------------------------------------
void FileManager::saveTrains(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "[ERROR] Could not open file for writing: " << filename << endl;
        return;
    }
    out << "IRON_NEXUS_TRAINS\n";
    out << "# Format: TRAINID|TRAINNAME\n";
    if (registry.root == nullptr) {
        out << "EMPTY\n";
    } else {
        saveTrainsInOrder(registry.root, out);
    }
    out << "END\n";
    out.close();
    cout << "[SAVED] Train Registry -> " << filename << endl;
}

//-----------------------------------------------------------------------
// loadTrains
// Clears the existing registry, then registers each train from the file.
//-----------------------------------------------------------------------
void FileManager::loadTrains(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "[ERROR] Could not open file for reading: " << filename << endl;
        return;
    }
    string line;
    getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "IRON_NEXUS_TRAINS") {
        cout << "[ERROR] Invalid file format: " << filename << endl;
        in.close();
        return;
    }
    // Clear existing registry before loading
    registry.clearTree(registry.root);

    int loaded = 0;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        if (line == "END" || line == "EMPTY")     break;

        size_t sep = line.find('|');
        if (sep == string::npos) continue;

        try {
            int    id   = stoi(line.substr(0, sep));
            string name = line.substr(sep + 1);
            registry.registerTrain(id, name);
            loaded++;
        } catch (...) {
            cout << "[WARN] Skipping malformed train entry: " << line << endl;
        }
    }
    in.close();
    cout << "[LOADED] Train Registry <- " << filename
         << " (" << loaded << " trains)" << endl;
}

//-----------------------------------------------------------------------
// saveTrainsStructural  [BONUS]
// Writes the AVL tree in a visual hierarchical format using pre-order
// traversal with indentation so the file retains the tree's structure.
// File format:
//   IRON_NEXUS_TRAINS_TREE
//   [ID] Name              <- root
//       [ID] Name          <- left child (4-space indent per level)
//           [NULL]
//       [ID] Name          <- right child
//   END
//-----------------------------------------------------------------------
void FileManager::saveTrainsStructural(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "[ERROR] Could not open file for writing: " << filename << endl;
        return;
    }
    out << "IRON_NEXUS_TRAINS_TREE\n";
    out << "# AVL Tree saved in pre-order with indentation\n";
    out << "# Each level adds 4 spaces. [NULL] marks an empty child.\n";
    out << "# Format: [TRAINID] TRAINNAME\n";
    out << "#\n";
    if (registry.root == nullptr) {
        out << "[EMPTY TREE]\n";
    } else {
        treeStructureHelper(registry.root, out, 0);
    }
    out << "END\n";
    out.close();
    cout << "[SAVED] Train Registry (Tree Structure) -> " << filename << endl;
}

//=======================================================================
// MODULE 2: COACH MANAGEMENT  (Doubly Linked List per Train)
//=======================================================================

//-----------------------------------------------------------------------
// coachesHelper
// In-order traversal of the AVL tree so trains are processed in ID order.
// For each train that has a coach list, writes a TRAIN|ID header followed
// by one COACHID|CLASS line per coach (head-to-tail order).
//-----------------------------------------------------------------------
void FileManager::coachesHelper(TrainNode* node, ofstream& out) const {
    if (node == nullptr) return;
    coachesHelper(node->left, out);
    if (node->trainCoaches != nullptr) {
        out << "TRAIN|" << node->trainID << "\n";
        CoachNode* curr = node->trainCoaches->head;
        while (curr != nullptr) {
            out << curr->coachID << "|" << curr->coachClass << "\n";
            curr = curr->next;
        }
    }
    coachesHelper(node->right, out);
}

//-----------------------------------------------------------------------
// clearCoachesHelper
// Deletes every train's CoachList before a fresh load to avoid stale data.
//-----------------------------------------------------------------------
void FileManager::clearCoachesHelper(TrainNode* node) {
    if (node == nullptr) return;
    clearCoachesHelper(node->left);
    if (node->trainCoaches != nullptr) {
        delete node->trainCoaches;
        node->trainCoaches = nullptr;
    }
    clearCoachesHelper(node->right);
}

//-----------------------------------------------------------------------
// saveCoaches
// File format:
//   IRON_NEXUS_COACHES
//   TRAIN|TRAINID
//   COACHID|CLASS
//   ...
//   END
//-----------------------------------------------------------------------
void FileManager::saveCoaches(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "[ERROR] Could not open file for writing: " << filename << endl;
        return;
    }
    out << "IRON_NEXUS_COACHES\n";
    out << "# TRAIN|TRAINID marks start of a train's coach list\n";
    out << "# Format per coach: COACHID|CLASS\n";
    coachesHelper(registry.root, out);
    out << "END\n";
    out.close();
    cout << "[SAVED] Coach Management -> " << filename << endl;
}

//-----------------------------------------------------------------------
// loadCoaches
// Finds each TRAIN|ID in the file, locates that train in the registry,
// creates a CoachList for it, and adds coaches one by one.
// Trains must already be loaded (loadTrains) before calling this.
//-----------------------------------------------------------------------
void FileManager::loadCoaches(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "[ERROR] Could not open file for reading: " << filename << endl;
        return;
    }
    string line;
    getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "IRON_NEXUS_COACHES") {
        cout << "[ERROR] Invalid file format: " << filename << endl;
        in.close();
        return;
    }
    // Clear all existing coach lists before loading
    clearCoachesHelper(registry.root);

    TrainNode* currentTrain = nullptr;
    int loaded = 0;

    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        if (line == "END") break;

        if (line.substr(0, 6) == "TRAIN|") {
            int trainID    = stoi(line.substr(6));
            currentTrain   = registry.searchTree(registry.root, trainID);
            if (currentTrain == nullptr) {
                cout << "[WARN] Train ID " << trainID
                     << " not found. Skipping its coaches." << endl;
            } else {
                currentTrain->trainCoaches = new CoachList();
            }
            continue;
        }

        if (currentTrain == nullptr || currentTrain->trainCoaches == nullptr) continue;

        size_t sep = line.find('|');
        if (sep == string::npos) continue;

        try {
            int    coachID    = stoi(line.substr(0, sep));
            string coachClass = line.substr(sep + 1);
            currentTrain->trainCoaches->addCoachByType(coachID, coachClass);
            loaded++;
        } catch (...) {
            cout << "[WARN] Skipping malformed coach entry: " << line << endl;
        }
    }
    in.close();
    cout << "[LOADED] Coach Management <- " << filename
         << " (" << loaded << " coaches)" << endl;
}

//=======================================================================
// MODULE 3: TRACK NETWORK  (Weighted Undirected Graph)
//=======================================================================

//-----------------------------------------------------------------------
// saveNetwork
// Stations are written first, then routes.
// Each undirected route is saved only once (when the source station's
// array index is less than the destination's index).
// File format:
//   IRON_NEXUS_NETWORK
//   STATIONS
//   STATIONID|STATIONNAME
//   ...
//   ROUTES
//   FROMID|TOID|WEIGHT
//   ...
//   END
//-----------------------------------------------------------------------
void FileManager::saveNetwork(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "[ERROR] Could not open file for writing: " << filename << endl;
        return;
    }
    out << "IRON_NEXUS_NETWORK\n";

    // Stations
    out << "STATIONS\n";
    out << "# Format: STATIONID|STATIONNAME\n";
    for (int i = 0; i < network.stationCount; i++) {
        out << network.stations[i].stationID << "|"
            << network.stations[i].stationName << "\n";
    }

    // Routes - save each undirected edge once (source index < dest index)
    out << "ROUTES\n";
    out << "# Format: FROMID|TOID|WEIGHT\n";
    for (int i = 0; i < network.stationCount; i++) {
        EdgeNode* edge = network.adjList[i];
        while (edge != nullptr) {
            int j = network.getIndex(edge->destID);
            if (j > i) {
                out << network.stations[i].stationID << "|"
                    << edge->destID << "|"
                    << edge->weight << "\n";
            }
            edge = edge->next;
        }
    }

    out << "END\n";
    out.close();
    cout << "[SAVED] Track Network -> " << filename << endl;
}

//-----------------------------------------------------------------------
// loadNetwork
// Clears the existing network, then adds stations and routes from file.
//-----------------------------------------------------------------------
void FileManager::loadNetwork(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "[ERROR] Could not open file for reading: " << filename << endl;
        return;
    }
    string line;
    getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "IRON_NEXUS_NETWORK") {
        cout << "[ERROR] Invalid file format: " << filename << endl;
        in.close();
        return;
    }
    // Clear existing network
    for (int i = 0; i < network.stationCount; i++) {
        network.clearAdjList(i);
    }
    network.stationCount = 0;

    bool readingStations = false;
    bool readingRoutes   = false;
    int  stationsLoaded  = 0;
    int  routesLoaded    = 0;

    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        if (line == "END") break;

        if (line == "STATIONS") {
            readingStations = true;
            readingRoutes   = false;
            continue;
        }
        if (line == "ROUTES") {
            readingRoutes   = true;
            readingStations = false;
            continue;
        }

        if (readingStations) {
            size_t sep = line.find('|');
            if (sep == string::npos) continue;
            try {
                int    id   = stoi(line.substr(0, sep));
                string name = line.substr(sep + 1);
                network.addStation(id, name);
                stationsLoaded++;
            } catch (...) {
                cout << "[WARN] Skipping malformed station entry: " << line << endl;
            }
        } else if (readingRoutes) {
            size_t sep1 = line.find('|');
            if (sep1 == string::npos) continue;
            size_t sep2 = line.find('|', sep1 + 1);
            if (sep2 == string::npos) continue;
            try {
                int from   = stoi(line.substr(0, sep1));
                int to     = stoi(line.substr(sep1 + 1, sep2 - sep1 - 1));
                int weight = stoi(line.substr(sep2 + 1));
                network.addRoute(from, to, weight);
                routesLoaded++;
            } catch (...) {
                cout << "[WARN] Skipping malformed route entry: " << line << endl;
            }
        }
    }
    in.close();
    cout << "[LOADED] Track Network <- " << filename
         << " (" << stationsLoaded << " stations, "
         << routesLoaded << " routes)" << endl;
}

//-----------------------------------------------------------------------
// saveNetworkMatrix  [BONUS]
// Saves the network as a weighted adjacency matrix.
// Rows = source stations, Columns = destination stations.
// Cell value = edge weight, 0 = no direct connection.
// File format:
//   IRON_NEXUS_NETWORK_MATRIX
//   (header row with station names)
//   (data rows)
//   END
//-----------------------------------------------------------------------
void FileManager::saveNetworkMatrix(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "[ERROR] Could not open file for writing: " << filename << endl;
        return;
    }
    out << "IRON_NEXUS_NETWORK_MATRIX\n";
    out << "# Weighted adjacency matrix (0 = no direct connection)\n";

    int n = network.stationCount;
    if (n == 0) {
        out << "[EMPTY NETWORK]\n";
        out << "END\n";
        out.close();
        cout << "[SAVED] Network Matrix -> " << filename << endl;
        return;
    }

    // Column header row
    out << "         "; // row-label padding
    for (int i = 0; i < n; i++) {
        string name = network.stations[i].stationName;
        if (name.length() > 10) name = name.substr(0, 10);
        out << name;
        // Pad to 12 characters
        for (int k = (int)name.length(); k < 12; k++) out << " ";
    }
    out << "\n";

    // Data rows
    for (int i = 0; i < n; i++) {
        // Row label (left-aligned, padded to 9 chars)
        string rowLabel = network.stations[i].stationName;
        if (rowLabel.length() > 9) rowLabel = rowLabel.substr(0, 9);
        out << rowLabel;
        for (int k = (int)rowLabel.length(); k < 9; k++) out << " ";

        for (int j = 0; j < n; j++) {
            int weight = 0;
            if (i != j) {
                EdgeNode* edge = network.adjList[i];
                while (edge != nullptr) {
                    if (edge->destID == network.stations[j].stationID) {
                        weight = edge->weight;
                        break;
                    }
                    edge = edge->next;
                }
            }
            string ws = to_string(weight);
            out << ws;
            for (int k = (int)ws.length(); k < 12; k++) out << " ";
        }
        out << "\n";
    }

    out << "END\n";
    out.close();
    cout << "[SAVED] Network Matrix -> " << filename << endl;
}

//=======================================================================
// MODULE 4: SEATING CHART  (Hash Table + BST)
//=======================================================================

//-----------------------------------------------------------------------
// seatsHelper
// In-order BST traversal: visits seats in ascending seat-number order.
// Only booked seats are written to the file.
//-----------------------------------------------------------------------
void FileManager::seatsHelper(SeatNode* node, ofstream& out) const {
    if (node == nullptr) return;
    seatsHelper(node->left, out);
    if (node->isBooked) {
        out << node->seatNumber << "\n";
    }
    seatsHelper(node->right, out);
}

//-----------------------------------------------------------------------
// saveSeats
// Saves the train ID associated with the chart and all booked seat numbers.
// File format:
//   IRON_NEXUS_SEATS
//   TRAIN|TRAINID
//   SEATNUM
//   ...
//   END
//-----------------------------------------------------------------------
void FileManager::saveSeats(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "[ERROR] Could not open file for writing: " << filename << endl;
        return;
    }
    out << "IRON_NEXUS_SEATS\n";
    out << "# Format: TRAIN|TRAINID followed by booked seat numbers\n";

    if (seatingTrainID == -1 || chart.bstRoot == nullptr) {
        out << "EMPTY\n";
    } else {
        out << "TRAIN|" << seatingTrainID << "\n";
        seatsHelper(chart.bstRoot, out);
    }

    out << "END\n";
    out.close();
    cout << "[SAVED] Seating Chart -> " << filename << endl;
}

//-----------------------------------------------------------------------
// loadSeats
// Reads the train ID, syncs the seating chart with that train's coaches,
// then books each seat number listed in the file.
// Trains and coaches must be loaded before calling this.
//-----------------------------------------------------------------------
void FileManager::loadSeats(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "[ERROR] Could not open file for reading: " << filename << endl;
        return;
    }
    string line;
    getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "IRON_NEXUS_SEATS") {
        cout << "[ERROR] Invalid file format: " << filename << endl;
        in.close();
        return;
    }

    bool chartSynced = false;
    int  seatsLoaded = 0;

    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        if (line == "END" || line == "EMPTY")     break;

        if (line.substr(0, 6) == "TRAIN|") {
            seatingTrainID   = stoi(line.substr(6));
            TrainNode* tNode = registry.searchTree(registry.root, seatingTrainID);
            if (tNode != nullptr && tNode->trainCoaches != nullptr) {
                chart.syncWithTrain(tNode->trainCoaches->getHead());
                chartSynced = true;
            } else {
                cout << "[WARN] Train ID " << seatingTrainID
                     << " not found or has no coaches. Chart not synced." << endl;
            }
            continue;
        }

        if (!chartSynced) continue;

        try {
            int seatNum = stoi(line);
            chart.fastBookSeat(seatNum);
            seatsLoaded++;
        } catch (...) {
            cout << "[WARN] Skipping malformed seat entry: " << line << endl;
        }
    }
    in.close();
    cout << "[LOADED] Seating Chart <- " << filename
         << " (" << seatsLoaded << " booked seats)" << endl;
}

//=======================================================================
// MODULE 5: OPERATION LOG  (Linked-List Stack)
//=======================================================================

//-----------------------------------------------------------------------
// logHelper
// Recurses to the bottom of the stack (oldest entry) first, then writes
// on the way back up. This means the file contains entries oldest-first.
// When loadLog() pushes them in file order, the last-pushed entry
// (the most recent original entry) ends up on top - restoring the
// original LIFO order exactly.
//-----------------------------------------------------------------------
void FileManager::logHelper(LogEntry* entry, ofstream& out) const {
    if (entry == nullptr) return;
    logHelper(entry->next, out);                               // go to bottom
    out << entry->operationType << "|" << entry->details << "\n"; // write on way up
}

//-----------------------------------------------------------------------
// saveLog
// File format:
//   IRON_NEXUS_LOG
//   OPERATIONTYPE|DETAILS   (oldest entry first)
//   ...
//   END
// Note: the details field may itself contain '|' characters.
// The parser splits only on the FIRST '|', so details are preserved.
//-----------------------------------------------------------------------
void FileManager::saveLog(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "[ERROR] Could not open file for writing: " << filename << endl;
        return;
    }
    out << "IRON_NEXUS_LOG\n";
    out << "# Entries saved oldest-first so push() on load restores correct order\n";
    out << "# Format: OPERATIONTYPE|DETAILS\n";

    if (opLog.top == nullptr) {
        out << "EMPTY\n";
    } else {
        logHelper(opLog.top, out);
    }

    out << "END\n";
    out.close();
    cout << "[SAVED] Operation Log -> " << filename << endl;
}

//-----------------------------------------------------------------------
// loadLog
// Clears the existing log stack, then pushes each entry from the file.
// Because entries are stored oldest-first, pushing them in file order
// leaves the most-recent entry on top (correct LIFO order).
//-----------------------------------------------------------------------
void FileManager::loadLog(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "[ERROR] Could not open file for reading: " << filename << endl;
        return;
    }
    string line;
    getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "IRON_NEXUS_LOG") {
        cout << "[ERROR] Invalid file format: " << filename << endl;
        in.close();
        return;
    }
    // Clear existing log
    LogEntry* curr = opLog.top;
    while (curr != nullptr) {
        LogEntry* next = curr->next;
        delete curr;
        curr = next;
    }
    opLog.top  = nullptr;
    opLog.size = 0;

    int loaded = 0;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        if (line == "END" || line == "EMPTY")     break;

        // Split on the FIRST '|' only (details may contain more '|')
        size_t sep = line.find('|');
        if (sep == string::npos) continue;

        string opType  = line.substr(0, sep);
        string details = line.substr(sep + 1);
        opLog.push(opType, details);
        loaded++;
    }
    in.close();
    cout << "[LOADED] Operation Log <- " << filename
         << " (" << loaded << " entries)" << endl;
}

//=======================================================================
// COMBINED: Save All / Load All
//=======================================================================

//-----------------------------------------------------------------------
// saveAll
// Saves every module to its default file and also writes the two
// structural bonus files (train tree + network matrix).
//-----------------------------------------------------------------------
void FileManager::saveAll() const {
    cout << "\n[FILE MANAGER] Saving all modules...\n";
    saveTrains();
    saveCoaches();
    saveNetwork();
    saveSeats();
    saveLog();
    saveTrainsStructural();   // BONUS: train tree structure
    saveNetworkMatrix();      // BONUS: network adjacency matrix
    cout << "[FILE MANAGER] All modules saved.\n\n";
}

//-----------------------------------------------------------------------
// loadAll
// Loads modules in dependency order:
//   1. Trains (the AVL tree must exist first)
//   2. Coaches (each coach list attaches to an existing train node)
//   3. Network (independent of trains)
//   4. Seats (requires train + coaches to already be loaded for sync)
//   5. Log (loaded last so it replaces any log entries created during
//            the loading of the other modules)
//-----------------------------------------------------------------------
void FileManager::loadAll() {
    cout << "\n[FILE MANAGER] Loading all modules...\n";
    loadTrains();
    loadCoaches();
    loadNetwork();
    loadSeats();
    loadLog();
    cout << "[FILE MANAGER] All modules loaded.\n\n";
}
