#ifndef MINHEAP_H
#define MINHEAP_H

#include "Product.h"

// Array-based Binary Min-Heap ordered by lowest Product::stockQuantity
class MinHeap {
private:
    Product** heap;
    int capacity;
    int size;

    // Helper functions to maintain the min-heap property
    void swapNodes(int i, int j);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void resize();

public:
    MinHeap(int initialCapacity = 16);
    ~MinHeap();

    // Prevent shallow copies that could cause double-delete errors
    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    // Core operations
    bool insert(Product* product);
    Product* extractMin();
    Product* peekMin() const;

    // Restores heap order after stockQuantity at 'index' changes
    void updateAtIndex(int index);
    void updateAtIndex(int index, int newStockQuantity);

    // Removes the product at 'index' in O(log n) time
    bool removeAtIndex(int index);
    void clear();

    // Utility getters
    int getSize() const;
    bool isEmpty() const;
};

#endif
