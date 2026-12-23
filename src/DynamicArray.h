#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "Capsule.h"

// Baseline contiguous array with doubling resize
class DynamicArray {
private:
    Capsule* arr;
    int capacity;
    int currentSize;

    void resize() {
        capacity = capacity * 2;
        Capsule* newArr = new Capsule[capacity];
        for (int i = 0; i < currentSize; i++) newArr[i] = arr[i];
        delete[] arr;
        arr = newArr;
    }

public:
    DynamicArray(int cap = 16) {
        capacity = cap;
        currentSize = 0;
        arr = new Capsule[capacity];
    }

    ~DynamicArray() { delete[] arr; }

    bool isEmpty() { return currentSize == 0; }
    bool isFull() { return currentSize >= capacity; }

    void insert(Capsule c) {
        if (isFull()) resize();
        arr[currentSize++] = c;
    }

    // Linear scan: O(n)
    Capsule* search(int id) {
        for (int i = 0; i < currentSize; i++) {
            if (arr[i].capsule_id == id) return &arr[i];
        }
        return NULL;
    }

    bool updateMood(int id, int newMood) {
        Capsule* temp = search(id);
        if (temp == NULL) return false;
        temp->mood_score = newMood;
        return true;
    }

    // Shift left to remove: O(n)
    bool deleteById(int id) {
        if (isEmpty()) return false;
        for (int i = 0; i < currentSize; i++) {
            if (arr[i].capsule_id == id) {
                for (int j = i; j < currentSize - 1; j++) arr[j] = arr[j + 1];
                currentSize--;
                return true;
            }
        }
        return false;
    }

    int rangeQueryMood(int low, int high) {
        int matches = 0;
        for (int i = 0; i < currentSize; i++) {
            if (arr[i].mood_score >= low && arr[i].mood_score <= high) matches++;
        }
        return matches;
    }

    double memoryMB() {
        return (double)(capacity * sizeof(Capsule)) / (1024.0 * 1024.0);
    }
};

#endif
