#include "CustomerList.h"

string CustomerList::toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

CustomerList::CustomerList() : head(nullptr), tail(nullptr), count(0) {}

CustomerList::~CustomerList() {
    Node* cur = head;
    while (cur != nullptr) {
        Node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
}

bool CustomerList::insert(const Customer& c) {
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

bool CustomerList::remove(int id) {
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

Customer* CustomerList::search(int id) {
    for (Node* cur = head; cur != nullptr; cur = cur->next)
        if (cur->data.id == id) return &cur->data;
    return nullptr;
}

int CustomerList::displayByName(const string& part) const {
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

void CustomerList::displayAll() const {
    if (isEmpty()) {
        cout << "  (No customers registered yet.)\n";
        return;
    }
    printCustomerHeader();
    for (Node* cur = head; cur != nullptr; cur = cur->next)
        printCustomerRow(cur->data);
    cout << "  Total customers: " << count << "\n";
}

bool CustomerList::isEmpty() const { return head == nullptr; }

int CustomerList::size() const { return count; }
