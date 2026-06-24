#pragma once
#include "network.h"
#include <climits> // for INT_MAX used in Dijkstra


//-----------------------------------------------------------------------
// Private Helper: getIndex
// Linear scan of the stations array to find the position of a given ID.
// Returns -1 if not found. O(n) where n = stationCount (max 15).
//-----------------------------------------------------------------------
int TrackNetwork::getIndex(int stationID) const {
    for (int i = 0; i < stationCount; i++) {
        if (stations[i].stationID == stationID) {
            return i;
        }
    }
    return -1;
}
//-----------------------------------------------------------------------
// Private Helper: getIndex
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// Private Helper: clearAdjList
// Walks the linked list at adjList[idx] and deletes every EdgeNode.
//-----------------------------------------------------------------------
void TrackNetwork::clearAdjList(int idx) {
    EdgeNode* current = adjList[idx];
    while (current != nullptr) {
        EdgeNode* nextEdge = current->next;
        delete current;
        current = nextEdge;
    }
    adjList[idx] = nullptr;
}
//-----------------------------------------------------------------------
// Private Helper: clearAdjList
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// Private Helper: removeAllEdgesTo
// After a station is removed, this cleans up every other station's
// adjacency list — deleting any EdgeNode that was pointing to the
// now-deleted station.
//-----------------------------------------------------------------------
void TrackNetwork::removeAllEdgesTo(int stationID) {
    for (int i = 0; i < stationCount; i++) {
        EdgeNode* prev = nullptr;
        EdgeNode* current = adjList[i];

        while (current != nullptr) {
            if (current->destID == stationID) {
                // Unlink this edge from the list
                if (prev == nullptr) {
                    adjList[i] = current->next;
                }
                else {
                    prev->next = current->next;
                }
                EdgeNode* toDelete = current;
                current = current->next;
                delete toDelete;
                // Do NOT update prev — it stays correct after the splice
            }
            else {
                prev = current;
                current = current->next;
            }
        }
    }
}
//-----------------------------------------------------------------------
// Private Helper: removeAllEdgesTo
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// addStation
// Registers a new station hub in the network.
// Rejects if the network is already at MAX_STATIONS (15) or if the
// station ID is a duplicate.
//-----------------------------------------------------------------------
void TrackNetwork::addStation(int id, string name) {
    if (stationCount >= MAX_STATIONS) {
        throw runtime_error("Network is at full capacity. Maximum " +
            to_string(MAX_STATIONS) + " stations are allowed.");
    }
    if (getIndex(id) != -1) {
        throw runtime_error("Station with ID " + to_string(id) +
            " already exists in the network.");
    }

    stations[stationCount] = Station(id, name);
    adjList[stationCount] = nullptr;
    stationCount++;

    cout << "[SUCCESS] Station '" << name << "' (ID: " << id
        << ") has been added to the network." << endl;
}
//-----------------------------------------------------------------------
// addStation
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// removeStation
// Removes a station and all routes that connect to it.
// Steps:
//   1. Free the station's own adjacency list.
//   2. Remove every edge in other stations that pointed to this station.
//   3. Shift the stations[] and adjList[] arrays to close the gap.
//-----------------------------------------------------------------------
void TrackNetwork::removeStation(int id) {
    int idx = getIndex(id);
    if (idx == -1) {
        throw runtime_error("Station with ID " + to_string(id) +
            " not found in the network.");
    }

    string removedName = stations[idx].stationName;

    // Step 1: Free this station's own adjacency list
    clearAdjList(idx);

    // Step 2: Remove edges in other lists pointing to this station.
    // We do this BEFORE shifting so that the other stations' indices
    // are still valid during the scan.
    removeAllEdgesTo(id);

    // Step 3: Shift stations and adjList left to fill the gap
    for (int i = idx; i < stationCount - 1; i++) {
        stations[i] = stations[i + 1];
        adjList[i] = adjList[i + 1];
    }
    // Clear the now-duplicate last slot
    adjList[stationCount - 1] = nullptr;
    stationCount--;

    cout << "[SUCCESS] Station '" << removedName << "' (ID: " << id
        << ") and all its routes have been removed from the network." << endl;
}
//-----------------------------------------------------------------------
// removeStation
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// addRoute
// Adds a weighted, undirected track between two stations.
// Two EdgeNodes are created: one on fromID's list and one on toID's list,
// both carrying the same weight, making the graph undirected.
// Rejects self-loops, non-positive weights, missing stations,
// and duplicate routes.
//-----------------------------------------------------------------------
void TrackNetwork::addRoute(int fromID, int toID, int weight) {
    if (fromID == toID) {
        throw invalid_argument("Cannot add a route from a station to itself.");
    }
    if (weight <= 0) {
        throw invalid_argument("Route weight must be a positive value.");
    }

    int fromIdx = getIndex(fromID);
    int toIdx = getIndex(toID);

    if (fromIdx == -1) {
        throw runtime_error("Source station with ID " + to_string(fromID) +
            " not found.");
    }
    if (toIdx == -1) {
        throw runtime_error("Destination station with ID " + to_string(toID) +
            " not found.");
    }

    // Check if a route already exists between these two stations
    EdgeNode* check = adjList[fromIdx];
    while (check != nullptr) {
        if (check->destID == toID) {
            throw runtime_error("A route between Station " + to_string(fromID) +
                " and Station " + to_string(toID) + " already exists.");
        }
        check = check->next;
    }

    // Add edge: fromID -> toID (prepend to keep insertion O(1))
    EdgeNode* edgeA = new EdgeNode(toID, weight);
    edgeA->next = adjList[fromIdx];
    adjList[fromIdx] = edgeA;

    // Add edge: toID -> fromID (undirected graph)
    EdgeNode* edgeB = new EdgeNode(fromID, weight);
    edgeB->next = adjList[toIdx];
    adjList[toIdx] = edgeB;

    cout << "[SUCCESS] Route added: " << stations[fromIdx].stationName
        << " <-> " << stations[toIdx].stationName
        << "  (Weight: " << weight << ")" << endl;
}
//-----------------------------------------------------------------------
// addRoute
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// removeRoute
// Removes the undirected track between two stations.
// Deletes the EdgeNode from both stations' adjacency lists.
// Throws if either station is missing or no route exists between them.
//-----------------------------------------------------------------------
void TrackNetwork::removeRoute(int fromID, int toID) {
    int fromIdx = getIndex(fromID);
    int toIdx = getIndex(toID);

    if (fromIdx == -1) {
        throw runtime_error("Station with ID " + to_string(fromID) + " not found.");
    }
    if (toIdx == -1) {
        throw runtime_error("Station with ID " + to_string(toID) + " not found.");
    }

    // Remove edge from fromID's adjacency list
    EdgeNode* prev = nullptr;
    EdgeNode* current = adjList[fromIdx];
    bool found = false;

    while (current != nullptr) {
        if (current->destID == toID) {
            if (prev == nullptr) {
                adjList[fromIdx] = current->next;
            }
            else {
                prev->next = current->next;
            }
            delete current;
            found = true;
            break;
        }
        prev = current;
        current = current->next;
    }

    if (!found) {
        throw runtime_error("No route exists between Station " +
            to_string(fromID) + " and Station " + to_string(toID) + ".");
    }

    // Remove the reverse edge from toID's adjacency list
    prev = nullptr;
    current = adjList[toIdx];

    while (current != nullptr) {
        if (current->destID == fromID) {
            if (prev == nullptr) {
                adjList[toIdx] = current->next;
            }
            else {
                prev->next = current->next;
            }
            delete current;
            break;
        }
        prev = current;
        current = current->next;
    }

    cout << "[SUCCESS] Route between '"
        << stations[fromIdx].stationName << "' and '"
        << stations[toIdx].stationName << "' has been removed." << endl;
}
//-----------------------------------------------------------------------
// removeRoute
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// findShortestPath — Dijkstra's Algorithm
//
// Finds and prints the minimum-weight path between two stations.
//
// Implementation uses three plain arrays of size MAX_STATIONS:
//   dist[]   — current best known distance from source to each station
//   visited[]— whether a station has been finalized
//   parent[] — index of the previous station on the best path
//
// At each iteration we pick the unvisited station with the smallest
// dist[] value (O(V) scan — acceptable for max 15 stations), finalize
// it, then relax all its outgoing edges.
//
// After the algorithm, we reconstruct the path by backtracking through
// parent[] from destination to source, store it in a small array,
// then print it in forward order.
//-----------------------------------------------------------------------
void TrackNetwork::findShortestPath(int fromID, int toID) const {
    if (stationCount == 0) {
        throw runtime_error("The network has no stations.");
    }

    int srcIdx = getIndex(fromID);
    int dstIdx = getIndex(toID);

    if (srcIdx == -1) {
        throw runtime_error("Source station with ID " + to_string(fromID) +
            " not found.");
    }
    if (dstIdx == -1) {
        throw runtime_error("Destination station with ID " + to_string(toID) +
            " not found.");
    }
    if (fromID == toID) {
        cout << "[INFO] Source and destination are the same station ('"
            << stations[srcIdx].stationName << "'). Distance = 0." << endl;
        return;
    }

    // --- Initialise Dijkstra arrays ---
    int  dist[MAX_STATIONS];
    bool visited[MAX_STATIONS];
    int  parent[MAX_STATIONS];

    for (int i = 0; i < stationCount; i++) {
        dist[i]    = INT_MAX;
        visited[i] = false;
        parent[i]  = -1;
    }
    dist[srcIdx] = 0;

    // --- Main loop: runs stationCount times ---
    for (int iter = 0; iter < stationCount; iter++) {

        // Pick the unvisited station with the smallest known distance
        int u = -1;
        for (int i = 0; i < stationCount; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        // If the smallest distance is still INF, all remaining stations
        // are unreachable from the source — stop early.
        if (u == -1 || dist[u] == INT_MAX) {
            break;
        }

        visited[u] = true;

        // Relax every edge leaving station u
        EdgeNode* edge = adjList[u];
        while (edge != nullptr) {
            int v = getIndex(edge->destID);

            if (v != -1 && !visited[v]) {
                // Guard against integer overflow before adding
                if (dist[u] != INT_MAX && dist[u] + edge->weight < dist[v]) {
                    dist[v]   = dist[u] + edge->weight;
                    parent[v] = u;
                }
            }
            edge = edge->next;
        }
    }

    // --- Check reachability ---
    if (dist[dstIdx] == INT_MAX) {
        cout << "[INFO] No path exists between '"
            << stations[srcIdx].stationName << "' and '"
            << stations[dstIdx].stationName << "'." << endl;
        return;
    }

    // --- Reconstruct path by backtracking through parent[] ---
    // Walk from destination back to source, storing each index
    int path[MAX_STATIONS];
    int pathLen = 0;
    int cursor = dstIdx;

    while (cursor != -1) {
        path[pathLen++] = cursor;
        cursor = parent[cursor];
    }

    // --- Print result ---
    cout << endl << "=== SHORTEST PATH RESULT ===" << endl;
    cout << "From  : " << stations[srcIdx].stationName << endl;
    cout << "To    : " << stations[dstIdx].stationName << endl;
    cout << "Total Distance: " << dist[dstIdx] << " units" << endl;
    cout << "Route : ";

    // path[] is filled destination-to-source, so print in reverse
    for (int i = pathLen - 1; i >= 0; i--) {
        cout << stations[path[i]].stationName;
        if (i > 0) {
            cout << " -> ";
        }
    }
    cout << endl << "=============================" << endl << endl;
}
//-----------------------------------------------------------------------
// findShortestPath — Dijkstra's Algorithm
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// displayStations
// Prints a simple numbered list of all registered stations.
//-----------------------------------------------------------------------
void TrackNetwork::displayStations() const {
    if (stationCount == 0) {
        cout << "[INFO] No stations registered in the network." << endl;
        return;
    }

    cout << endl << "=== REGISTERED STATIONS ===" << endl;
    for (int i = 0; i < stationCount; i++) {
        cout << "  [" << (i + 1) << "] "
            << stations[i].stationName
            << "  (ID: " << stations[i].stationID << ")" << endl;
    }
    cout << "Total: " << stationCount << " station(s)" << endl;
    cout << "===========================" << endl << endl;
}
//-----------------------------------------------------------------------
// displayStations
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// displayNetwork
// Prints each station followed by its direct neighbours and edge weights.
// For an undirected graph each edge appears in both stations' lists, so
// we print both sides — this accurately shows who is reachable from each hub.
//-----------------------------------------------------------------------
void TrackNetwork::displayNetwork() const {
    if (stationCount == 0) {
        cout << "[INFO] The network is empty." << endl;
        return;
    }

    cout << endl << "=== RAILWAY TRACK NETWORK ===" << endl;

    for (int i = 0; i < stationCount; i++) {
        cout << "  " << stations[i].stationName
            << " (ID: " << stations[i].stationID << ")" << endl;

        EdgeNode* edge = adjList[i];
        if (edge == nullptr) {
            cout << "    (no connections)" << endl;
        }
        else {
            while (edge != nullptr) {
                int neighborIdx = getIndex(edge->destID);
                string neighborName = (neighborIdx != -1)
                    ? stations[neighborIdx].stationName
                    : "Unknown";

                cout << "    --> " << neighborName
                    << " (ID: " << edge->destID << ")"
                    << "  [Weight: " << edge->weight << "]" << endl;

                edge = edge->next;
            }
        }
    }

    cout << "=============================" << endl << endl;
}
//-----------------------------------------------------------------------
// displayNetwork
//-----------------------------------------------------------------------




//-----------------------------------------------------------------------
// displayAsMatrix
// Prints a weighted adjacency matrix of the network.
// Entry [i][j] holds the direct edge weight between station i and j,
// or 0 if there is no direct connection.
// This is the structured matrix format required by the Storage module.
//-----------------------------------------------------------------------
void TrackNetwork::displayAsMatrix() const {
    if (stationCount == 0) {
        cout << "[INFO] The network is empty. No matrix to display." << endl;
        return;
    }

    cout << endl << "=== ADJACENCY MATRIX ===" << endl;

    // Build a 2D weight matrix from the adjacency lists
    int matrix[MAX_STATIONS][MAX_STATIONS];
    for (int i = 0; i < stationCount; i++) {
        for (int j = 0; j < stationCount; j++) {
            matrix[i][j] = 0;
        }
    }

    for (int i = 0; i < stationCount; i++) {
        EdgeNode* edge = adjList[i];
        while (edge != nullptr) {
            int j = getIndex(edge->destID);
            if (j != -1) {
                matrix[i][j] = edge->weight;
            }
            edge = edge->next;
        }
    }

    // Print column headers (station IDs)
    cout << "       ";
    for (int j = 0; j < stationCount; j++) {
        cout.width(6);
        cout << stations[j].stationID;
    }
    cout << endl;

    // Print a separator line
    cout << "       ";
    for (int j = 0; j < stationCount; j++) {
        cout << "------";
    }
    cout << endl;

    // Print each row: row label (station ID) + weights
    for (int i = 0; i < stationCount; i++) {
        cout.width(4);
        cout << stations[i].stationID << " | ";
        for (int j = 0; j < stationCount; j++) {
            cout.width(6);
            cout << matrix[i][j];
        }
        cout << "   " << stations[i].stationName << endl;
    }

    cout << endl;
    cout << "(0 = no direct connection)" << endl;
    cout << "=========================" << endl << endl;
}
//-----------------------------------------------------------------------
// displayAsMatrix
//-----------------------------------------------------------------------
