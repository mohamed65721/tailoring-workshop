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
    explicit Queue(int cap = 20);

    ~Queue();

    // O(1): add at the rear. Returns false if the queue is full.
    bool enqueue(int value);

    // O(1): remove from the front. Returns false if the queue is empty.
    bool dequeue(int& out);

    // O(1): read the front without removing it
    bool front(int& out) const;

    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    int getCapacity() const;

    // O(n): copies items from front to rear (used for display only)
    int copyTo(int arr[], int maxSize) const;
};

#endif
