#include "MinHeap.h"

MinHeap::MinHeap(int initialCapacity) {
    if (initialCapacity < 4) {
        initialCapacity = 4;
    }
    capacity = initialCapacity;
    size = 0;

    heap = new Product*[capacity];
    for (int i = 0; i < capacity; i++) {
        heap[i] = nullptr;
    }
}

MinHeap::~MinHeap() {
    clear();
    delete[] heap;
    heap = nullptr;
    capacity = 0;
}

void MinHeap::clear() {
    for (int i = 0; i < size; i++) {
        if (heap[i] != nullptr) {
            heap[i]->heapIndex = -1;
            heap[i] = nullptr;
        }
    }
    size = 0;
}

void MinHeap::swapNodes(int i, int j) {
    Product* temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;

    // Keep each Product's stored heapIndex synchronized with its array position
    heap[i]->heapIndex = i;
    heap[j]->heapIndex = j;
}

void MinHeap::resize() {
    int newCapacity = capacity * 2;
    Product** newHeap = new Product*[newCapacity];

    for (int i = 0; i < size; i++) {
        newHeap[i] = heap[i];
    }
    for (int i = size; i < newCapacity; i++) {
        newHeap[i] = nullptr;
    }

    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

void MinHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index]->stockQuantity < heap[parent]->stockQuantity) {
            swapNodes(index, parent);
            index = parent;
        } else {
            break;
        }
    }
}

void MinHeap::heapifyDown(int index) {
    while (true) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && heap[left]->stockQuantity < heap[smallest]->stockQuantity) {
            smallest = left;
        }
        if (right < size && heap[right]->stockQuantity < heap[smallest]->stockQuantity) {
            smallest = right;
        }

        if (smallest != index) {
            swapNodes(index, smallest);
            index = smallest;
        } else {
            break;
        }
    }
}

bool MinHeap::insert(Product* product) {
    if (product == nullptr || product->heapIndex != -1) {
        return false;
    }

    if (size == capacity) {
        resize();
    }

    heap[size] = product;
    product->heapIndex = size;
    size++;

    heapifyUp(size - 1);
    return true;
}

Product* MinHeap::peekMin() const {
    if (size == 0) {
        return nullptr;
    }
    return heap[0];
}

Product* MinHeap::extractMin() {
    if (size == 0) {
        return nullptr;
    }

    Product* minProduct = heap[0];
    minProduct->heapIndex = -1;

    size--;
    if (size > 0) {
        heap[0] = heap[size];
        heap[0]->heapIndex = 0;
        heapifyDown(0);
    }

    heap[size] = nullptr;
    return minProduct;
}

void MinHeap::updateAtIndex(int index) {
    if (index < 0 || index >= size) {
        return;
    }

    int parent = (index - 1) / 2;
    if (index > 0 && heap[index]->stockQuantity < heap[parent]->stockQuantity) {
        heapifyUp(index);
    } else {
        heapifyDown(index);
    }
}

void MinHeap::updateAtIndex(int index, int newStockQuantity) {
    if (index < 0 || index >= size) {
        return;
    }

    heap[index]->stockQuantity = newStockQuantity;
    updateAtIndex(index);
}

bool MinHeap::removeAtIndex(int index) {
    if (index < 0 || index >= size) {
        return false;
    }

    heap[index]->heapIndex = -1;
    size--;

    // Replace the removed slot with the last element and restore heap property
    if (index < size) {
        heap[index] = heap[size];
        heap[index]->heapIndex = index;
        updateAtIndex(index);
    }

    heap[size] = nullptr;
    return true;
}

int MinHeap::getSize() const {
    return size;
}

bool MinHeap::isEmpty() const {
    return size == 0;
}
