#include "DoublyLinkedList.h"
#include "Utils.h"
#include <iostream>

DoublyLinkedList::DoublyLinkedList()
    : head(nullptr), tail(nullptr), count(0) {}

DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

void DoublyLinkedList::clear() {
    // Walk from head to tail and delete every dynamically allocated node
    DLLNode* current = head;
    while (current != nullptr) {
        DLLNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

void DoublyLinkedList::pushBack(const Order& order) {
    DLLNode* newNode = new DLLNode(order);

    if (tail == nullptr) {
        // List was empty: new node is both head and tail
        head = newNode;
        tail = newNode;
    } else {
        // Link new node after the current tail in O(1) time
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    count++;
}

bool DoublyLinkedList::removeBack(Order& removedOrder) {
    if (tail == nullptr) {
        return false;
    }

    DLLNode* temp = tail;
    removedOrder = temp->data;

    if (head == tail) {
        // Removing the only node in the list
        head = nullptr;
        tail = nullptr;
    } else {
        // Move tail one step backward in O(1) time
        tail = tail->prev;
        tail->next = nullptr;
    }

    delete temp;
    count--;
    return true;
}

Order* DoublyLinkedList::peekBack() const {
    if (tail == nullptr) {
        return nullptr;
    }
    return &(tail->data);
}

void DoublyLinkedList::printForward() const {
    if (isEmpty()) {
        std::cout << "No completed orders in history yet.\n";
        return;
    }

    Utils::printSeparator('-', 72);
    std::cout << Utils::formatColumn("OrderID", 10)
              << Utils::formatColumn("Customer", 20)
              << Utils::formatColumn("SKU", 14)
              << Utils::formatColumn("Qty", 8, true)
              << Utils::formatColumn("Status", 14, true) << "\n";
    Utils::printSeparator('-', 72);

    // Traverse from head to tail (oldest to newest)
    DLLNode* current = head;
    while (current != nullptr) {
        const Order& o = current->data;
        std::cout << Utils::formatColumn(std::to_string(o.orderID), 10)
                  << Utils::formatColumn(o.customerName, 20)
                  << Utils::formatColumn(o.sku, 14)
                  << Utils::formatColumn(std::to_string(o.quantity), 8, true)
                  << Utils::formatColumn(o.status, 14, true) << "\n";
        current = current->next;
    }
    Utils::printSeparator('-', 72);
}

void DoublyLinkedList::printBackward() const {
    if (isEmpty()) {
        std::cout << "No completed orders in history yet.\n";
        return;
    }

    Utils::printSeparator('-', 72);
    std::cout << Utils::formatColumn("OrderID", 10)
              << Utils::formatColumn("Customer", 20)
              << Utils::formatColumn("SKU", 14)
              << Utils::formatColumn("Qty", 8, true)
              << Utils::formatColumn("Status", 14, true) << "\n";
    Utils::printSeparator('-', 72);

    // Traverse from tail to head (newest to oldest)
    DLLNode* current = tail;
    while (current != nullptr) {
        const Order& o = current->data;
        std::cout << Utils::formatColumn(std::to_string(o.orderID), 10)
                  << Utils::formatColumn(o.customerName, 20)
                  << Utils::formatColumn(o.sku, 14)
                  << Utils::formatColumn(std::to_string(o.quantity), 8, true)
                  << Utils::formatColumn(o.status, 14, true) << "\n";
        current = current->prev;
    }
    Utils::printSeparator('-', 72);
}

void DoublyLinkedList::writeToFile(std::ofstream& out) const {
    DLLNode* current = head;
    while (current != nullptr) {
        const Order& o = current->data;
        out << o.orderID << "|"
            << o.customerName << "|"
            << o.sku << "|"
            << o.quantity << "|"
            << o.status << "\n";
        current = current->next;
    }
}

bool DoublyLinkedList::isEmpty() const {
    return head == nullptr;
}

int DoublyLinkedList::size() const {
    return count;
}
