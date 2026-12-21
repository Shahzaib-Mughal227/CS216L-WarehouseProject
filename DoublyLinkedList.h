#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include "Order.h"
#include <fstream>

// Doubly-linked-list node storing one completed customer order
struct DLLNode {
    Order data;
    DLLNode* prev;
    DLLNode* next;

    DLLNode(const Order& order)
        : data(order), prev(nullptr), next(nullptr) {}
};

// Doubly Linked List storing completed order history in chronological order.
// Supports O(1) append at the tail, O(1) removal from the tail (for undo),
// and bidirectional traversal (oldest-to-newest and newest-to-oldest).
class DoublyLinkedList {
private:
    DLLNode* head;
    DLLNode* tail;
    int count;

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    // Prevent shallow copies that could cause double-delete errors
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Core operations
    void pushBack(const Order& order);
    bool removeBack(Order& removedOrder);
    Order* peekBack() const;

    // Display & persistence
    void printForward() const;
    void printBackward() const;
    void writeToFile(std::ofstream& out) const;

    // Utility functions
    bool isEmpty() const;
    int size() const;
    void clear();
};

#endif
