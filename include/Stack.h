#ifndef STACK_H
#define STACK_H

#include "Product.h"
#include "Order.h"
#include <string>

// Stores a snapshot of a warehouse action so it can be undone later
struct UndoAction {
    std::string actionType;   // e.g., "ADD_PRODUCT", "DELETE_PRODUCT", "RESTOCK", "PROCESS_ORDER"
    Product productSnapshot;  // Copy of the product state before the change
    std::string description;  // Short readable note about the action
    Order orderSnapshot;      // Copy of order when undoing a dispatched order

    UndoAction()
        : actionType(""), productSnapshot(), description(""), orderSnapshot() {}

    UndoAction(const std::string& actionType, const Product& productSnapshot,
               const std::string& description = "",
               const Order& orderSnapshot = Order())
        : actionType(actionType), productSnapshot(productSnapshot),
          description(description), orderSnapshot(orderSnapshot) {}
};

// Linked-list node storing one UndoAction
struct StackNode {
    UndoAction data;
    StackNode* next;

    StackNode(const UndoAction& action)
        : data(action), next(nullptr) {}
};

// Linked-list LIFO Stack to undo recent warehouse actions
class Stack {
private:
    StackNode* top;
    int count;

public:
    Stack();
    ~Stack();

    // Prevent shallow copies that could cause double-delete errors
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // Core operations
    void push(const UndoAction& action);
    bool pop();
    bool pop(UndoAction& poppedAction);
    UndoAction* peek() const;

    // Utility getters
    bool isEmpty() const;
    int getSize() const;
    void clear();
};

#endif
