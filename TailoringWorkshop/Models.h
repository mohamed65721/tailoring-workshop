// ============================================================
//  Models.h  -  Data records used by the whole application
//  CS212 Data Structures - Tailoring Order Workshop
// ============================================================
#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Body measurements of a customer (in centimeters)
struct Measurements {
    double chest;
    double waist;
    double hips;
    double shoulder;
    double sleeve;
    double length;
};

// One customer record (stored in the Linked List)
struct Customer {
    int id;
    string name;
    string phone;
    Measurements m;
};

// Life cycle of an order
enum OrderStatus { WAITING, FINISHED, DELIVERED, CANCELLED };

inline string statusName(OrderStatus s) {
    switch (s) {
        case WAITING:   return "Waiting";
        case FINISHED:  return "Finished";
        case DELIVERED: return "Delivered";
        case CANCELLED: return "Cancelled";
    }
    return "Unknown";
}

// One tailoring order (stored in the BST, key = orderID)
struct Order {
    int orderID;
    int customerID;
    string garment;      // e.g. Trousers, Dress
    string alteration;   // e.g. "Shorten 3 cm"
    double price;
    string dueDate;      // YYYY-MM-DD (string compare = date compare)
    OrderStatus status;
};

// ---------- Printing helpers (formatted tables) ----------
inline string cut(const string& s, size_t width) {
    if (s.size() <= width) return s;
    return s.substr(0, width - 1) + ".";
}

inline void printCustomerHeader() {
    cout << left << setw(7) << "ID" << setw(20) << "Name" << setw(14) << "Phone"
         << setw(7) << "Chest" << setw(7) << "Waist" << setw(7) << "Hips"
         << setw(7) << "Shldr" << setw(7) << "Sleeve" << setw(7) << "Length" << "\n";
    cout << string(83, '-') << "\n";
}

inline void printCustomerRow(const Customer& c) {
    cout << left << setw(7) << c.id << setw(20) << cut(c.name, 19) << setw(14) << c.phone
         << fixed << setprecision(1)
         << setw(7) << c.m.chest << setw(7) << c.m.waist << setw(7) << c.m.hips
         << setw(7) << c.m.shoulder << setw(7) << c.m.sleeve << setw(7) << c.m.length << "\n";
}

inline void printOrderHeader() {
    cout << left << setw(8) << "OrderID" << setw(8) << "CustID" << setw(13) << "Garment"
         << setw(22) << "Alteration" << setw(10) << "Price" << setw(12) << "Due Date"
         << "Status" << "\n";
    cout << string(83, '-') << "\n";
}

inline void printOrderRow(const Order& o) {
    cout << left << setw(8) << o.orderID << setw(8) << o.customerID << setw(13) << cut(o.garment, 12)
         << setw(22) << cut(o.alteration, 21) << fixed << setprecision(2) << setw(10) << o.price
         << setw(12) << o.dueDate << statusName(o.status) << "\n";
}

#endif
