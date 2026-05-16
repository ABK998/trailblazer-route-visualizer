#pragma once
#include <iostream>

class List {
public:
    struct Node {
        int source;
        int dest;
        int weight;
        Node* next;
    };

private:
    Node* head;

public:
    List();
    void insert(int s,int d, int w);
    void display();
    Node* getHead();
};
