#ifndef UNDO_STACK_H
#define UNDO_STACK_H

#include "Student.h"

enum class UndoActionType {
    ACTION_DELETE,
    ACTION_UPDATE
};

struct UndoAction {
    UndoActionType type;
    Student previousStudentState;
    Student updatedStudentState; // Used only if type == ACTION_UPDATE
};

struct StackNode {
    UndoAction action;
    StackNode* next;

    explicit StackNode(const UndoAction& act) : action(act), next(nullptr) {}
};

/**
 * @class UndoStack
 * @brief Custom LIFO Stack implementation for the Undo system.
 */
class UndoStack {
private:
    StackNode* topNode;
    int count;

public:
    UndoStack();
    ~UndoStack();

    UndoStack(const UndoStack&) = delete;
    UndoStack& operator=(const UndoStack&) = delete;

    void push(const UndoAction& action); // O(1) Time Complexity
    bool pop(UndoAction& outAction);     // O(1) Time Complexity
    bool peek(UndoAction& outAction) const;

    bool isEmpty() const;
    int getSize() const;
    void clear();
};

#endif // UNDO_STACK_H
