#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include "Capsule.h"

struct DLLNode {
    Capsule info;
    DLLNode* prev;
    DLLNode* next;

    DLLNode(Capsule c) {
        info = c;
        prev = NULL;
        next = NULL;
    }
};

// Pointer-based list using explicit NULL checks
class DoublyLinkedList {
private:
    DLLNode* first;
    DLLNode* last;
    int count;

public:
    DoublyLinkedList() {
        first = NULL;
        last = NULL;
        count = 0;
    }

    ~DoublyLinkedList() {
        DLLNode* current = first;
        while (current != NULL) {
            DLLNode* temp = current->next;
            delete current;
            current = temp;
        }
    }

    bool isEmpty() { return first == NULL; }

    void insertEnd(Capsule c) {
        DLLNode* newNode = new DLLNode(c);
        if (first == NULL) {
            first = last = newNode;
        } else {
            last->next = newNode;
            newNode->prev = last;
            last = newNode;
        }
        count++;
    }

    Capsule* search(int id) {
        DLLNode* temp = first;
        while (temp != NULL) {
            if (temp->info.capsule_id == id) return &temp->info;
            temp = temp->next;
        }
        return NULL;
    }

    bool updateMood(int id, int newMood) {
        Capsule* temp = search(id);
        if (temp == NULL) return false;
        temp->mood_score = newMood;
        return true;
    }

    bool deleteById(int id) {
        if (isEmpty()) return false;
        DLLNode* current = first;
        while (current != NULL) {
            if (current->info.capsule_id == id) {
                if (current == first && current == last) {
                    first = last = NULL;
                } else if (current == first) {
                    first = current->next;
                    first->prev = NULL;
                } else if (current == last) {
                    last = current->prev;
                    last->next = NULL;
                } else {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                }
                delete current;
                count--;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    int rangeQueryMood(int low, int high) {
        int matches = 0;
        DLLNode* temp = first;
        while (temp != NULL) {
            if (temp->info.mood_score >= low && temp->info.mood_score <= high) matches++;
            temp = temp->next;
        }
        return matches;
    }

    double memoryMB() {
        return (double)(count * sizeof(DLLNode)) / (1024.0 * 1024.0);
    }
};

#endif
