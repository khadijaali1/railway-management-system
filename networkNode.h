#pragma once
#include "libraries.h"

//---------------------------------------------------------------------------
// Station Node Structure
// Represents a single station (hub) in the railway network.
// The network supports a maximum of 15 stations as per project spec.
//---------------------------------------------------------------------------
struct Station {
    int stationID;
    string stationName;

    // Default constructor needed for the fixed-size array in TrackNetwork
    Station() {
        stationID = 0;
        stationName = "";
    }

    Station(int id, string name) {
        stationID = id;
        stationName = name;
    }
};
//---------------------------------------------------------------------------
// Station Node Structure
//---------------------------------------------------------------------------




//---------------------------------------------------------------------------
// Edge Node Structure
// Represents a single connection (track) in the adjacency list of a station.
// Each EdgeNode is one entry in a station's linked list of neighbors.
// The graph is undirected: every route creates two EdgeNodes, one on each
// station's adjacency list, both with the same weight.
//---------------------------------------------------------------------------
struct EdgeNode {
    int destID;    // The station ID this edge points to
    int weight;    // Distance or travel time on this track

    EdgeNode* next; // Next edge in this station's adjacency list

    EdgeNode(int dest, int w) {
        destID = dest;
        weight = w;
        next = nullptr;
    }
};
//---------------------------------------------------------------------------
// Edge Node Structure
//---------------------------------------------------------------------------
