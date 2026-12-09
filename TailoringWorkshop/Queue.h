// ============================================================
//  Queue.h  -  Linked-node Queue (FIFO), implemented manually
//  Role: GARMENTS AWAITING SEWING (order IDs).
//  The first garment received is the first one sewn (fair order).
//  A capacity limit models the workshop's limited rack space.
// ============================================================
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

class Queue {
private:
    struct Node {
        int data;
        Node* next;
    };
    Node* frontNode;
    Node* rearNode;
    int count;
    int capacity;

public:
    explicit Queue(int cap = 20) : frontNode(nullptr), rearNode(nullptr), count(0), capacity(cap) {}

    ~Queue() {
        int dummy;
        while (dequeue(dummy)) {}
    }

    // O(1): add at the rear. Returns false if the queue is full.
    bool enqueue(int value) {
        if (isFull()) return false;
        Node* n = new Node;
        n->data = value;
        n->next = nullptr;
        if (isEmpty()) frontNode = rearNode = n;
        else {
            rearNode->next = n;
            rearNode = n;
        }
        count++;
        return true;
    }

    // O(1): remove from the front. Returns false if the queue is empty.
    bool dequeue(int& out) {
        if (isEmpty()) return false;
        Node* temp = frontNode;
        out = temp->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) rearNode = nullptr;  // queue became empty
        delete temp;
        count--;
        return true;
    }

    // O(1): read the front without removing it
    bool front(int& out) const {
        if (isEmpty()) return false;
        out = frontNode->data;
        return true;
    }

    bool isEmpty() const { return frontNode == nullptr; }
    bool isFull() const { return count >= capacity; }
    int size() const { return count; }
    int getCapacity() const { return capacity; }

    // O(n): copies items from front to rear (used for display only)
    int copyTo(int arr[], int maxSize) const {
        int i = 0;
        for (Node* cur = frontNode; cur != nullptr && i < maxSize; cur = cur->next)
            arr[i++] = cur->data;
        return i;
    }
};

#endif
