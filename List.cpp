#include "List.h"
#include <iostream>
using namespace std;

List::List() {
    head = nullptr;
}

void List::insert(int s,int d, int w) {
    Node* newNode = new Node;
    newNode->dest = d;
    newNode->source = s;
    newNode->weight = w;
    newNode->next = head;
    head = newNode;
}

void List::display() {
    Node* temp = head;
    while (temp) {
        cout << "[ "<< temp->source << "->" << temp->dest << "|" << temp->weight << "] -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

List::Node* List::getHead() {
    return head;
}
