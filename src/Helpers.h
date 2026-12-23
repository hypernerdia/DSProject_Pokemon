#ifndef HELPERS_H
#define HELPERS_H

#include "Capsule.h"

// LIFO Undo Stack (array-backed, notebook style)
class UndoStack {
private:
    Capsule* arr;
    int top;
    int capacity;

public:
    UndoStack(int cap = 200) {
        capacity = cap;
        top = -1;
        arr = new Capsule[capacity];
    }

    ~UndoStack() { delete[] arr; }
    bool isEmpty() { return top == -1; }
    bool isFull() { return top >= capacity - 1; }

    void push(Capsule c) {
        if (isFull()) { // drop the oldest so the latest action is kept
            for (int i = 0; i < top; i++) arr[i] = arr[i + 1];
            top--;
        }
        arr[++top] = c;
    }

    Capsule pop() {
        Capsule emptyCap;
        emptyCap.capsule_id = -1;
        if (isEmpty()) return emptyCap;
        return arr[top--];
    }
};

struct QNode {
    Capsule info;
    QNode* next;
    QNode(Capsule c) { info = c; next = NULL; }
};

// FIFO Queue for due capsules
class DueQueue {
private:
    QNode* front;
    QNode* rear;

public:
    DueQueue() { front = rear = NULL; }
    ~DueQueue() { while (!isEmpty()) dequeue(); }

    bool isEmpty() { return front == NULL; }

    void enqueue(Capsule c) {
        QNode* n = new QNode(c);
        if (rear == NULL) front = rear = n;
        else { rear->next = n; rear = n; }
    }

    Capsule dequeue() {
        Capsule emptyCap;
        emptyCap.capsule_id = -1;
        if (isEmpty()) return emptyCap;
        QNode* temp = front;
        Capsule d = temp->info;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
        return d;
    }
};

#endif
