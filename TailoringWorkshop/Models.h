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

string statusName(OrderStatus s);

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
string cut(const string& s, size_t width);

void printCustomerHeader();

void printCustomerRow(const Customer& c);

void printOrderHeader();

void printOrderRow(const Order& o);

#endif
