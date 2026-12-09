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

    Node* insertRec(Node* n, const Order& o, bool& inserted) {
        if (n == nullptr) {
            Node* fresh = new Node;
            fresh->data = o;
            fresh->left = fresh->right = nullptr;
            inserted = true;
            return fresh;
        }
        if (o.orderID < n->data.orderID)      n->left  = insertRec(n->left, o, inserted);
        else if (o.orderID > n->data.orderID) n->right = insertRec(n->right, o, inserted);
        // equal key -> duplicate -> do nothing (inserted stays false)
        return n;
    }

    Node* findMin(Node* n) const {
        while (n->left != nullptr) n = n->left;
        return n;
    }

    // Three deletion cases: leaf, one child, two children (use inorder successor)
    Node* removeRec(Node* n, int key, bool& removed) {
        if (n == nullptr) return nullptr;
        if (key < n->data.orderID)      n->left  = removeRec(n->left, key, removed);
        else if (key > n->data.orderID) n->right = removeRec(n->right, key, removed);
        else {
            removed = true;
            if (n->left == nullptr) {            // leaf or only right child
                Node* r = n->right;
                delete n;
                return r;
            }
            if (n->right == nullptr) {           // only left child
                Node* l = n->left;
                delete n;
                return l;
            }
            Node* succ = findMin(n->right);      // two children
            n->data = succ->data;
            n->right = removeRec(n->right, succ->data.orderID, removed);
        }
        return n;
    }

    void inorderRec(Node* n) const {
        if (n == nullptr) return;
        inorderRec(n->left);
        printOrderRow(n->data);
        inorderRec(n->right);
    }

    void preorderRec(Node* n) const {
        if (n == nullptr) return;
        printOrderRow(n->data);
        preorderRec(n->left);
        preorderRec(n->right);
    }

    void postorderRec(Node* n) const {
        if (n == nullptr) return;
        postorderRec(n->left);
        postorderRec(n->right);
        printOrderRow(n->data);
    }

    void toArrayRec(Node* n, Order arr[], int& i, int maxSize) const {
        if (n == nullptr || i >= maxSize) return;
        toArrayRec(n->left, arr, i, maxSize);
        if (i < maxSize) arr[i++] = n->data;
        toArrayRec(n->right, arr, i, maxSize);
    }

    void byCustomerRec(Node* n, int custID, int& found) const {
        if (n == nullptr) return;
        byCustomerRec(n->left, custID, found);
        if (n->data.customerID == custID) {
            if (found == 0) printOrderHeader();
            printOrderRow(n->data);
            found++;
        }
        byCustomerRec(n->right, custID, found);
    }

    int countAllRec(Node* n,int id) const {
        if(!n) return 0;
        return (n->data.customerID==id ? 1:0)+countAllRec(n->left,id)+countAllRec(n->right,id);
    }
    Order* searchRec(Node* n,int id) {
        if(!n) return nullptr;
        if(n->data.orderID==id) return &n->data;
        if(id<n->data.orderID) return searchRec(n->left,id);
        return searchRec(n->right,id);
    }
    int countActiveRec(Node* n, int custID) const {
        if (n == nullptr) return 0;
        int here = (n->data.customerID == custID &&
                    (n->data.status == WAITING || n->data.status == FINISHED)) ? 1 : 0;
        return here + countActiveRec(n->left, custID) + countActiveRec(n->right, custID);
    }

    // Height = number of EDGES on the longest path root -> leaf
    // (as defined in Lecture 6: a leaf has height 0, an empty tree -1)
    int heightRec(Node* n) const {
        if (n == nullptr) return -1;
        int l = heightRec(n->left), r = heightRec(n->right);
        return 1 + (l > r ? l : r);
    }

    void destroy(Node* n) {
        if (n == nullptr) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    OrderBST() : root(nullptr), count(0) {}
    ~OrderBST() { destroy(root); }

    // O(h): returns false if the orderID already exists (duplicate key)
    bool insert(const Order& o) {
        bool inserted = false;
        root = insertRec(root, o, inserted);
        if (inserted) count++;
        return inserted;
    }

    // O(h): returns false if the key does not exist
    bool remove(int orderID) {
        bool removed = false;
        root = removeRec(root, orderID, removed);
        if (removed) count--;
        return removed;
    }

    // O(h) recursive search. Returns pointer so callers can update non-key fields.
    Order* search(int orderID) {
        return searchRec(root,orderID);
    }

    void inorder() const   { inorderRec(root); }    // sorted by order ID
    void preorder() const  { preorderRec(root); }
    void postorder() const { postorderRec(root); }

    // Copies all orders (sorted by ID) into arr; returns how many were copied
    int toArray(Order arr[], int maxSize) const {
        int i = 0;
        toArrayRec(root, arr, i, maxSize);
        return i;
    }

    int displayByCustomer(int custID) const {
        int found = 0;
        byCustomerRec(root, custID, found);
        return found;
    }

    // Orders that are still in the workshop (Waiting or Finished-not-delivered)
    int countAllForCustomer(int id) const { return countAllRec(root,id); }
    int countActiveForCustomer(int custID) const { return countActiveRec(root, custID); }

    int height() const { return heightRec(root); }
    bool isEmpty() const { return root == nullptr; }
    int size() const { return count; }
};

#endif
