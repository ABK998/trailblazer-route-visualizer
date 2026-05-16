#pragma once
#include <utility>

class MinHeap {
public:
    std::pair<int, int> arr[10000];
    int size;

    MinHeap();
    void push(std::pair<int, int> p);
    void pop();
    std::pair<int, int> top();
    bool empty();
};
