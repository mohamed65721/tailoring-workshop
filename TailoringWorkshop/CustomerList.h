// ============================================================
//  CustomerList.h  -  Singly Linked List, implemented manually
//  Role: CUSTOMER RECORDS + MEASUREMENTS.
//  The number of customers changes all the time, and we mostly
//  add new customers and walk through the list, so a linked list
//  fits (no fixed size, cheap insertion at the tail).
// ============================================================
#ifndef CUSTOMERLIST_H
#define CUSTOMERLIST_H

#include <iostream>
#include <string>
#include <cctype>
#include "Models.h"
using namespace std;

class CustomerList {
private:
    struct Node {
        Customer data;
        Node* next;
    };
    Node* head;
    Node* tail;
    int count;

    static string toLower(string s);

public:
    CustomerList();

    ~CustomerList();

    // O(n) because of the duplicate check; the link itself is O(1) using tail.
    // Returns false if the ID already exists.
    bool insert(const Customer& c);

    // O(n): find the node and unlink it. Handles head, middle, tail, single node.
    bool remove(int id);

    // O(n) linear search by ID. Returns a pointer so the caller can update fields.
    Customer* search(int id);

    // O(n) linear search by (part of) name, case-insensitive. Returns matches found.
    int displayByName(const string& part) const;

    // O(n) traversal from head to tail
    void displayAll() const;

    bool isEmpty() const;
    int size() const;
};

#endif
