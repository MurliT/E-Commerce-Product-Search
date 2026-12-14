#ifndef HEAP_H
#define HEAP_H

#include <vector>

struct HeapItem {
    int productId;
    double score;

    bool operator<(const HeapItem& other) const {
        return score < other.score; // Max heap comparison
    }
};

class MaxHeap {
private:
    std::vector<HeapItem> tree;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MaxHeap() = default;
    ~MaxHeap() = default;

    void push(int productId, double score);
    HeapItem pop();
    HeapItem peek() const;
    bool empty() const;
    size_t size() const;
    void clear();

    std::vector<HeapItem> extractTopK(int k);
};

#endif // HEAP_H
