#include "heap.h"
#include <stdexcept>
#include <algorithm>

void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (tree[index].score > tree[parent].score) {
            std::swap(tree[index], tree[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void MaxHeap::heapifyDown(int index) {
    int n = static_cast<int>(tree.size());
    while (index < n) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < n && tree[left].score > tree[largest].score) {
            largest = left;
        }
        if (right < n && tree[right].score > tree[largest].score) {
            largest = right;
        }

        if (largest != index) {
            std::swap(tree[index], tree[largest]);
            index = largest;
        } else {
            break;
        }
    }
}

void MaxHeap::push(int productId, double score) {
    tree.push_back({productId, score});
    heapifyUp(static_cast<int>(tree.size()) - 1);
}

HeapItem MaxHeap::pop() {
    if (tree.empty()) {
        throw std::runtime_error("Heap is empty");
    }

    HeapItem topItem = tree[0];
    tree[0] = tree.back();
    tree.pop_back();

    if (!tree.empty()) {
        heapifyDown(0);
    }

    return topItem;
}

HeapItem MaxHeap::peek() const {
    if (tree.empty()) {
        throw std::runtime_error("Heap is empty");
    }
    return tree[0];
}

bool MaxHeap::empty() const {
    return tree.empty();
}

size_t MaxHeap::size() const {
    return tree.size();
}

void MaxHeap::clear() {
    tree.clear();
}

std::vector<HeapItem> MaxHeap::extractTopK(int k) {
    std::vector<HeapItem> topK;
    MaxHeap tempHeap = *this;

    for (int i = 0; i < k && !tempHeap.empty(); ++i) {
        topK.push_back(tempHeap.pop());
    }

    return topK;
}
