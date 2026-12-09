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

    static string toLower(string s) {
        for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
        return s;
    }

public:
    CustomerList() : head(nullptr), tail(nullptr), count(0) {}

    ~CustomerList() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    // O(n) because of the duplicate check; the link itself is O(1) using tail.
    // Returns false if the ID already exists.
    bool insert(const Customer& c) {
        if (search(c.id) != nullptr) return false;
        Node* n = new Node;
        n->data = c;
        n->next = nullptr;
        if (head == nullptr) head = tail = n;
        else {
            tail->next = n;
            tail = n;
        }
        count++;
        return true;
    }

    // O(n): find the node and unlink it. Handles head, middle, tail, single node.
    bool remove(int id) {
        Node* prev = nullptr;
        Node* cur = head;
        while (cur != nullptr && cur->data.id != id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;           // not found

        if (prev == nullptr) head = cur->next;      // deleting the head
        else prev->next = cur->next;

        if (cur == tail) tail = prev;               // deleting the tail
        delete cur;
        count--;
        return true;
    }

    // O(n) linear search by ID. Returns a pointer so the caller can update fields.
    Customer* search(int id) {
        for (Node* cur = head; cur != nullptr; cur = cur->next)
            if (cur->data.id == id) return &cur->data;
        return nullptr;
    }

    // O(n) linear search by (part of) name, case-insensitive. Returns matches found.
    int displayByName(const string& part) const {
        string key = toLower(part);
        int found = 0;
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            if (toLower(cur->data.name).find(key) != string::npos) {
                if (found == 0) printCustomerHeader();
                printCustomerRow(cur->data);
                found++;
            }
        }
        return found;
    }

    // O(n) traversal from head to tail
    void displayAll() const {
        if (isEmpty()) {
            cout << "  (No customers registered yet.)\n";
            return;
        }
        printCustomerHeader();
        for (Node* cur = head; cur != nullptr; cur = cur->next)
            printCustomerRow(cur->data);
        cout << "  Total customers: " << count << "\n";
    }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }
};

#endif
