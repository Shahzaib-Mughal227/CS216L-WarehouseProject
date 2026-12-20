#include "Stack.h"

Stack::Stack() : top(nullptr), count(0) {}

Stack::~Stack() {
    clear();
}

void Stack::clear() {
    while (top != nullptr) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
    count = 0;
}

void Stack::push(const UndoAction& action) {
    StackNode* newNode = new StackNode(action);
    newNode->next = top;
    top = newNode;
    count++;
}

bool Stack::pop() {
    if (isEmpty()) {
        return false;
    }

    StackNode* temp = top;
    top = top->next;
    delete temp;
    count--;
    return true;
}

bool Stack::pop(UndoAction& poppedAction) {
    if (isEmpty()) {
        return false;
    }
    poppedAction = top->data;
    return pop();
}

UndoAction* Stack::peek() const {
    if (isEmpty()) {
        return nullptr;
    }
    return &(top->data);
}

bool Stack::isEmpty() const {
    return top == nullptr;
}

int Stack::getSize() const {
    return count;
}
