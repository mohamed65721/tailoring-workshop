// ============================================================
//  OrderBST.h  -  Binary Search Tree, implemented manually
//  Role: MAIN INDEX OF ORDERS, key = orderID (unique).
//  This is the single "source of truth" for order data; the
//  Queue and the Stack only store order IDs that point here.
//  Search is O(log n) on average instead of O(n) in a list.
//  Duplicate keys are REJECTED (insert returns false).
// ============================================================
#ifndef ORDERBST_H
#define ORDERBST_H

#include <iostream>
#include "Models.h"
using namespace std;

class OrderBST {
private:
    struct Node {
        Order data;
        Node* left;
        Node* right;
    };
    Node* root;
    int count;

    Node* insertRec(Node* n, const Order& o, bool& inserted);

    Node* findMin(Node* n) const;

    // Three deletion cases: leaf, one child, two children (use inorder successor)
    Node* removeRec(Node* n, int key, bool& removed);

    // Visit before, between or after the two recursive calls.
    void traverse(Node* n, int type) const;

    void toArrayRec(Node* n, Order arr[], int& i, int maxSize) const;

    void byCustomerRec(Node* n, int custID, int& found) const;

    Order* searchRec(Node* n,int id);
    int countForCustomer(Node* n, int id, bool activeOnly) const;

    // Height = number of EDGES on the longest path root -> leaf
    // (as defined in Lecture 6: a leaf has height 0, an empty tree -1)
    int heightRec(Node* n) const;

    void destroy(Node* n);

public:
    OrderBST();
    ~OrderBST();

    // O(h): returns false if the orderID already exists (duplicate key)
    bool insert(const Order& o);

    // O(h): returns false if the key does not exist
    bool remove(int orderID);

    // O(h) recursive search. Returns pointer so callers can update non-key fields.
    Order* search(int orderID);

    void inorder() const;
    void preorder() const;
    void postorder() const;

    // Copies all orders (sorted by ID) into arr; returns how many were copied
    int toArray(Order arr[], int maxSize) const;

    int displayByCustomer(int custID) const;

    // Orders that are still in the workshop (Waiting or Finished-not-delivered)
    int countAllForCustomer(int id) const;
    int countActiveForCustomer(int custID) const;

    int height() const;
    bool isEmpty() const;
    int size() const;
};

#endif
