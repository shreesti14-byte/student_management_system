#include "UndoStack.h"
#include <iostream>

UndoStack::UndoStack() : topNode(nullptr), count(0) {}

UndoStack::~UndoStack() {
    clear();
}

void UndoStack::clear() {
    while (!isEmpty()) {
        UndoAction dummy;
        pop(dummy);
    }
}

bool UndoStack::isEmpty() const {
    return topNode == nullptr;
}

int UndoStack::getSize() const {
    return count;
}

void UndoStack::push(const UndoAction& action) {
    StackNode* newNode = new StackNode(action);
    newNode->next = topNode;
    topNode = newNode;
    count++;
}

bool UndoStack::pop(UndoAction& outAction) {
    if (isEmpty()) return false;

    StackNode* temp = topNode;
    outAction = temp->action;
    topNode = topNode->next;
    delete temp;
    count--;
    return true;
}

bool UndoStack::peek(UndoAction& outAction) const {
    if (isEmpty()) return false;
    outAction = topNode->action;
    return true;
}
