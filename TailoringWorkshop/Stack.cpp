#include "Stack.h"

Stack::Stack() : topNode(nullptr), count(0) {}

Stack::~Stack() {
    int dummy;
    while (pop(dummy)) {}
}

void Stack::push(int value) {
    Node* n = new Node;
    n->data = value;
    n->next = topNode;
    topNode = n;
    count++;
}

bool Stack::pop(int& out) {
    if (!peek(out)) return false;
    Node* temp = topNode;
    topNode = topNode->next;
    delete temp;
    count--;
    return true;
}

bool Stack::peek(int& out) const {
    if (isEmpty()) return false;
    out = topNode->data;
    return true;
}

bool Stack::isEmpty() const { return topNode == nullptr; }

int Stack::size() const { return count; }

int Stack::copyTo(int arr[], int maxSize) const {
    int i = 0;
    for (Node* cur = topNode; cur != nullptr && i < maxSize; cur = cur->next)
        arr[i++] = cur->data;
    return i;
}
