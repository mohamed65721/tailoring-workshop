#include "Queue.h"

Queue::Queue(int cap) : frontNode(nullptr), rearNode(nullptr), count(0), capacity(cap) {}

Queue::~Queue() {
    int dummy;
    while (dequeue(dummy)) {}
}

bool Queue::enqueue(int value) {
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

bool Queue::dequeue(int& out) {
    if (!front(out)) return false;
    Node* temp = frontNode;
    frontNode = frontNode->next;
    if (frontNode == nullptr) rearNode = nullptr;  // queue became empty
    delete temp;
    count--;
    return true;
}

bool Queue::front(int& out) const {
    if (isEmpty()) return false;
    out = frontNode->data;
    return true;
}

bool Queue::isEmpty() const { return frontNode == nullptr; }

bool Queue::isFull() const { return count >= capacity; }

int Queue::size() const { return count; }

int Queue::getCapacity() const { return capacity; }

int Queue::copyTo(int arr[], int maxSize) const {
    int i = 0;
    for (Node* cur = frontNode; cur != nullptr && i < maxSize; cur = cur->next)
        arr[i++] = cur->data;
    return i;
}
