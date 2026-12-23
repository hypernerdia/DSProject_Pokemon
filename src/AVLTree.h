#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <algorithm>
#include "Capsule.h"

struct AVLNode {
    Capsule info;
    AVLNode* llink;
    AVLNode* rlink;
    int height;

    AVLNode(Capsule c) {
        info = c;
        llink = NULL;
        rlink = NULL;
        height = 1;
    }
};

// Self-balancing tree keyed by capsule_id: O(log n)
class AVLTree {
private:
    AVLNode* root;
    int count;

    int height(AVLNode* n) { return (n == NULL) ? 0 : n->height; }

    int balanceFactor(AVLNode* n) {
        return (n == NULL) ? 0 : height(n->llink) - height(n->rlink);
    }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->llink;
        AVLNode* temp = x->rlink;
        x->rlink = y;
        y->llink = temp;
        y->height = max(height(y->llink), height(y->rlink)) + 1;
        x->height = max(height(x->llink), height(x->rlink)) + 1;
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->rlink;
        AVLNode* temp = y->llink;
        y->llink = x;
        x->rlink = temp;
        x->height = max(height(x->llink), height(x->rlink)) + 1;
        y->height = max(height(y->llink), height(y->rlink)) + 1;
        return y;
    }

    AVLNode* rebalance(AVLNode* node, int key, bool isInsert) {
        node->height = max(height(node->llink), height(node->rlink)) + 1;
        int bf = balanceFactor(node);

        if (bf > 1 && (isInsert ? key < node->llink->info.capsule_id : balanceFactor(node->llink) >= 0))
            return rightRotate(node);
        if (bf < -1 && (isInsert ? key > node->rlink->info.capsule_id : balanceFactor(node->rlink) <= 0))
            return leftRotate(node);
        if (bf > 1) {
            node->llink = leftRotate(node->llink);
            return rightRotate(node);
        }
        if (bf < -1) {
            node->rlink = rightRotate(node->rlink);
            return leftRotate(node);
        }
        return node;
    }

    AVLNode* insertRec(AVLNode* node, Capsule c, bool& inserted) {
        if (node == NULL) {
            inserted = true;
            return new AVLNode(c);
        }
        if (c.capsule_id < node->info.capsule_id)
            node->llink = insertRec(node->llink, c, inserted);
        else if (c.capsule_id > node->info.capsule_id)
            node->rlink = insertRec(node->rlink, c, inserted);
        else
            return node;

        return rebalance(node, c.capsule_id, true);
    }

    AVLNode* minNode(AVLNode* node) {
        AVLNode* temp = node;
        while (temp->llink != NULL) temp = temp->llink;
        return temp;
    }

    AVLNode* deleteRec(AVLNode* node, int id, bool& deleted) {
        if (node == NULL) return NULL;
        if (id < node->info.capsule_id)
            node->llink = deleteRec(node->llink, id, deleted);
        else if (id > node->info.capsule_id)
            node->rlink = deleteRec(node->rlink, id, deleted);
        else {
            deleted = true;
            if (node->llink == NULL || node->rlink == NULL) {
                AVLNode* temp = (node->llink != NULL) ? node->llink : node->rlink;
                delete node;
                return temp;
            }
            AVLNode* succ = minNode(node->rlink);
            node->info = succ->info;
            bool dummy = false;
            node->rlink = deleteRec(node->rlink, succ->info.capsule_id, dummy);
        }
        if (node == NULL) return NULL;
        return rebalance(node, id, false);
    }

    void rangeRec(AVLNode* node, int low, int high, int& matches) {
        if (node == NULL) return;
        rangeRec(node->llink, low, high, matches);
        if (node->info.mood_score >= low && node->info.mood_score <= high) matches++;
        rangeRec(node->rlink, low, high, matches);
    }

    void destroyRec(AVLNode* node) {
        if (node == NULL) return;
        destroyRec(node->llink);
        destroyRec(node->rlink);
        delete node;
    }

public:
    AVLTree() { root = NULL; count = 0; }
    ~AVLTree() { destroyRec(root); }

    void insert(Capsule c) {
        bool inserted = false;
        root = insertRec(root, c, inserted);
        if (inserted) count++;
    }

    Capsule* search(int id) {
        AVLNode* temp = root;
        while (temp != NULL) {
            if (id == temp->info.capsule_id) return &temp->info;
            temp = (id < temp->info.capsule_id) ? temp->llink : temp->rlink;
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
        bool deleted = false;
        root = deleteRec(root, id, deleted);
        if (deleted) count--;
        return deleted;
    }

    int rangeQueryMood(int low, int high) {
        int matches = 0;
        rangeRec(root, low, high, matches);
        return matches;
    }

    double memoryMB() {
        return (double)(count * sizeof(AVLNode)) / (1024.0 * 1024.0);
    }
};

#endif
