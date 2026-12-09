// ============================================================
//  Stack.h  -  Linked-node Stack (LIFO), implemented manually
//  Role: history of RECENTLY FINISHED alterations (order IDs).
//  The most recently finished garment is on top, so "Undo last
//  finished" always reverses the latest action first.
// ============================================================
#ifndef STACK_H
#define STACK_H

#include <iostream>
using namespace std;

class Stack {
private:
    struct Node {
        int data;
        Node* next;
    };
    Node* topNode;
    int count;

public:
    Stack() : topNode(nullptr), count(0) {}

    ~Stack() {
        int dummy;
        while (pop(dummy)) {}
    }

    // O(1): new node becomes the top
    void push(int value) {
        Node* n = new Node;
        n->data = value;
        n->next = topNode;
        topNode = n;
        count++;
    }

    // O(1): removes the top. Returns false if the stack is empty.
    bool pop(int& out) {
        if (isEmpty()) return false;
        Node* temp = topNode;
        out = temp->data;
        topNode = topNode->next;
        delete temp;
        count--;
        return true;
    }

    // O(1): reads the top without removing it
    bool peek(int& out) const {
        if (isEmpty()) return false;
        out = topNode->data;
        return true;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }

    // O(n): copies items from top to bottom (used for display only)
    int copyTo(int arr[], int maxSize) const {
        int i = 0;
        for (Node* cur = topNode; cur != nullptr && i < maxSize; cur = cur->next)
            arr[i++] = cur->data;
        return i;
    }
};

#endif
