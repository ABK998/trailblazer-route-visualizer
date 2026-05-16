#pragma once
#include "minheap.h"
#include "List.h"
#include <vector>

class Graph {
private:
    int numVertices;


public:
    List* adjLists;
    Graph(int vertices);
    ~Graph();
    void addEdge(int src, int dest, int weight);
    std::vector<int> getShortestPath(int src, int des);
    void printPath(int path[], int j);
};
