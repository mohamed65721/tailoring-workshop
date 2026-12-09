#include "Models.h"

string statusName(OrderStatus s) {
    switch (s) {
        case WAITING:   return "Waiting";
        case FINISHED:  return "Finished";
        case DELIVERED: return "Delivered";
        case CANCELLED: return "Cancelled";
    }
    return "Unknown";
}

string cut(const string& s, size_t width) {
    if (s.size() <= width) return s;
    return s.substr(0, width - 1) + ".";
}

void printCustomerHeader() {
    cout << left << setw(7) << "ID" << setw(20) << "Name" << setw(14) << "Phone"
         << setw(7) << "Chest" << setw(7) << "Waist" << setw(7) << "Hips"
         << setw(7) << "Shldr" << setw(7) << "Sleeve" << setw(7) << "Length" << "\n";
    cout << string(83, '-') << "\n";
}

void printCustomerRow(const Customer& c) {
    cout << left << setw(7) << c.id << setw(20) << cut(c.name, 19) << setw(14) << c.phone
         << fixed << setprecision(1)
         << setw(7) << c.m.chest << setw(7) << c.m.waist << setw(7) << c.m.hips
         << setw(7) << c.m.shoulder << setw(7) << c.m.sleeve << setw(7) << c.m.length << "\n";
}

void printOrderHeader() {
    cout << left << setw(8) << "OrderID" << setw(8) << "CustID" << setw(13) << "Garment"
         << setw(22) << "Alteration" << setw(10) << "Price" << setw(12) << "Due Date"
         << "Status" << "\n";
    cout << string(83, '-') << "\n";
}

void printOrderRow(const Order& o) {
    cout << left << setw(8) << o.orderID << setw(8) << o.customerID << setw(13) << cut(o.garment, 12)
         << setw(22) << cut(o.alteration, 21) << fixed << setprecision(2) << setw(10) << o.price
         << setw(12) << o.dueDate << statusName(o.status) << "\n";
}
