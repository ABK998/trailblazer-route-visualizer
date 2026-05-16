#include "Graph.h"
#include "List.h"
#include <algorithm>
#include <iostream>
#include <climits>

using namespace std;

Graph::Graph(int vertices){
    numVertices = vertices;
    adjLists = new List[numVertices];
}
Graph::~Graph(){
    delete[] adjLists;

}

void Graph::addEdge(int src,int des,int weight){
    adjLists[src].insert(src,des,weight);
    if(src!=des){
        adjLists[des].insert(des,src,weight);
    }
    cout << src << ", " << des << ", " << weight << endl;
}

std::vector<int> Graph::getShortestPath(int src,int des){
    int* dist = new int[numVertices];
    int* parent = new int[numVertices];

    for(int i = 0; i < numVertices;i++){
            dist[i] = INT_MAX;
            parent[i] = -1;
    }

    dist[src] = 0;

    MinHeap pq;
    List li;

    pq.push({0,src});

    while(!pq.empty()){
        int d = pq.top().first; //curr dis
        int u= pq.top().second; //curr ver
        pq.pop();

        List::Node* temp = adjLists[u].getHead();
        while(temp!=nullptr){
            int edgeWeight = temp->weight;
            int v = temp->dest;

            // relaxation
            if(dist[u]!=INT_MAX && dist[u] + edgeWeight < dist[v]){
                    dist[v] = dist[u] + edgeWeight;
                    parent[v] = u;
                    pq.push({dist[v],v});

            }
            temp = temp->next;
        }


    }
    std::vector<int> shortestDis =  (std::vector<int>)dist[des];

    std::vector<int> path;

    if (dist[des] == INT_MAX) {
        delete[] dist;
        delete[] parent;
        return path;
    }

    int curr = des;
    while(curr != -1 && curr != src ){
        path.push_back(curr);
        curr = parent[curr];
    }
    path.push_back(src);
    std::reverse(path.begin(),path.end());


    delete[] dist;
    delete[] parent;
    return path;
}

