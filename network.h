#pragma once
#include "libraries.h"
#include "networkNode.h"
class FileManager;

//---------------------------------------------------------------------------
// Track Network — Weighted Undirected Graph
//
// Models the railway network as a graph of up to 15 station hubs connected
// by weighted tracks. Internally uses an adjacency list: each station has
// a linked list of EdgeNodes describing its direct connections.
//
// Dijkstra's algorithm is used to find the shortest (cheapest) path between
// any two stations. All operations are implemented from scratch — no STL
// containers are used anywhere in this module.
//---------------------------------------------------------------------------
class TrackNetwork {
private:
    static const int MAX_STATIONS = 15;

    // Fixed-size array of stations (the graph's vertices)
    Station stations[MAX_STATIONS];

    // Fixed-size array of adjacency list heads (one per station slot)
    // adjList[i] is the head of the linked list of edges for stations[i]
    EdgeNode* adjList[MAX_STATIONS];

    // Number of stations currently in the network
    int stationCount;

    //-----------------------------------------------------------------------
    // Private helpers
    //-----------------------------------------------------------------------

    // Returns the array index of the station with the given ID.
    // Returns -1 if no such station exists.
    int getIndex(int stationID) const;

    // Walks every other station's adjacency list and removes any EdgeNode
    // whose destID matches the given station ID.
    // Called during removeStation to clean up dangling edges.
    void removeAllEdgesTo(int stationID);

    // Frees the entire adjacency list at adjList[idx] and sets it to nullptr.
    void clearAdjList(int idx);

public:

    friend class FileManager;

    TrackNetwork() {
        stationCount = 0;
        for (int i = 0; i < MAX_STATIONS; i++) {
            adjList[i] = nullptr;
        }
    }

    ~TrackNetwork() {
        // Free every adjacency list to prevent memory leaks on shutdown
        for (int i = 0; i < stationCount; i++) {
            clearAdjList(i);
        }
    }

    //-----------------------------------------------------------------------
    // Station management
    //-----------------------------------------------------------------------
    void addStation(int id, string name);
    void removeStation(int id);

    //-----------------------------------------------------------------------
    // Route management
    //-----------------------------------------------------------------------
    void addRoute(int fromID, int toID, int weight);
    void removeRoute(int fromID, int toID);

    //-----------------------------------------------------------------------
    // Pathfinding
    //-----------------------------------------------------------------------
    // Runs Dijkstra's algorithm from fromID to toID.
    // Prints the total distance and the full station-by-station route.
    void findShortestPath(int fromID, int toID) const;

    //-----------------------------------------------------------------------
    // Display
    //-----------------------------------------------------------------------
    // Prints each station and its direct connections with weights
    void displayNetwork() const;

    // Prints just the list of registered stations
    void displayStations() const;

    // Prints the network as a weighted adjacency matrix (for file save)
    void displayAsMatrix() const;
};
//---------------------------------------------------------------------------
// Track Network
//---------------------------------------------------------------------------
