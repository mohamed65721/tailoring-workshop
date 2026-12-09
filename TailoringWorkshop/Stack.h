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
    Stack();

    ~Stack();

    // O(1): new node becomes the top
    void push(int value);

    // O(1): removes the top. Returns false if the stack is empty.
    bool pop(int& out);

    // O(1): reads the top without removing it
    bool peek(int& out) const;

    bool isEmpty() const;
    int size() const;

    // O(n): copies items from top to bottom (used for display only)
    int copyTo(int arr[], int maxSize) const;
};

#endif
