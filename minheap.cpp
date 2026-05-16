#include <iostream>
#include <algorithm>
#include "minheap.h"

using namespace std;

MinHeap::MinHeap() {
    size = 0;
}

void MinHeap::push(pair<int, int> p) {
    size++;
    arr[size] = p;

    int i = size;
    while (i > 1) {
        int parent = i / 2;
        if (arr[parent].first > arr[i].first) {
            swap(arr[parent], arr[i]);
            i = parent;
        } else {
            break;
        }
    }
}

pair<int, int> MinHeap::top() {
    return arr[1];
}

void MinHeap::pop() {
    if (size == 0) return;

    arr[1] = arr[size];
    size--;

    int i = 1;
    while (true) {
        int left = 2 * i;
        int right = 2 * i + 1;
        int smallest = i;

        if (left <= size && arr[left].first < arr[smallest].first)
            smallest = left;

        if (right <= size && arr[right].first < arr[smallest].first)
            smallest = right;

        if (smallest == i) break;

        swap(arr[i], arr[smallest]);
        i = smallest;
    }
}

bool MinHeap::empty() {
    return (size == 0);
}
