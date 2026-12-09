// ============================================================
//  CS212 - Data Structures | Course Project
//  Project 94: Tailoring Order Workshop
//
//  Menu-driven console application that manages a tailoring
//  workshop using manually implemented data structures:
//     Stack       -> recently finished alterations (undo)
//     Queue       -> garments awaiting sewing (FIFO)
//     Linked List -> customer records and measurements
//     BST         -> order lookup by order ID
//     Insertion Sort  -> order reports sorted by due date / price
//
//  Compile:  g++ -std=c++11 -Wall main.cpp -o tailoring
//  Run:      ./tailoring        (Windows: tailoring.exe)
// ============================================================
#include <iostream>
#include "Workshop.h"
#ifdef _WIN32
#include "GUI.h"
#endif
using namespace std;

void customersMenu(Workshop& w) {
    while (true) {
        cout << "\n========== CUSTOMERS (Linked List) ==========\n"
             << "  1. Add customer + measurements\n"
             << "  2. Update customer\n"
             << "  3. Delete customer\n"
             << "  4. Search customer (ID / name)\n"
             << "  5. List all customers\n"
             << "  6. Customer profile & order history\n"
             << "  0. Back\n";
        int ch = readInt("Select: ", 0, 6);
        switch (ch) {
            case 1: w.addCustomer(); break;
            case 2: w.updateCustomer(); break;
            case 3: w.deleteCustomer(); break;
            case 4: w.searchCustomer(); break;
            case 5: w.listCustomers(); break;
            case 6: w.customerHistory(); break;
            case 0: return;
        }
    }
}

void ordersMenu(Workshop& w) {
    while (true) {
        cout << "\n============ ORDERS (BST + Queue) ============\n"
             << "  1. Place new order\n"
             << "  2. Search order by ID\n"
             << "  3. Update order\n"
             << "  4. Cancel waiting order\n"
             << "  5. Deliver finished order\n"
             << "  6. Delete order record\n"
             << "  0. Back\n";
        int ch = readInt("Select: ", 0, 6);
        switch (ch) {
            case 1: w.placeOrder(); break;
            case 2: w.searchOrder(); break;
            case 3: w.updateOrder(); break;
            case 4: w.cancelOrder(); break;
            case 5: w.deliverOrder(); break;
            case 6: w.deleteOrder(); break;
            case 0: return;
        }
    }
}

void floorMenu(Workshop& w) {
    while (true) {
        cout << "\n======= WORKSHOP FLOOR (Queue + Stack) =======\n"
             << "  1. View next garment (front)\n"
             << "  2. Sew next garment\n"
             << "  3. Undo last finished alteration\n"
             << "  4. Show sewing queue\n"
             << "  5. Show recently finished (stack)\n"
             << "  0. Back\n";
        int ch = readInt("Select: ", 0, 5);
        switch (ch) {
            case 1: w.viewNextGarment(); break;
            case 2: w.sewNextGarment(); break;
            case 3: w.undoLastFinished(); break;
            case 4: w.showQueue(); break;
            case 5: w.showFinishedStack(); break;
            case 0: return;
        }
    }
}

void reportsMenu(Workshop& w) {
    while (true) {
        cout << "\n========== REPORTS (BST + Insertion Sort) ==========\n"
             << "  1. All orders - Inorder (by Order ID)\n"
             << "  2. All orders - Preorder\n"
             << "  3. All orders - Postorder\n"
             << "  4. Orders sorted by due date\n"
             << "  5. Orders sorted by price\n"
             << "  6. Orders sorted by customer ID\n"
             << "  7. Workshop statistics\n"
             << "  8. B+ Tree range search\n"
             << "  0. Back\n";
        int ch = readInt("Select: ", 0, 8);
        switch (ch) {
            case 1: case 2: case 3: w.showOrdersTraversal(ch); break;
            case 4: w.showSortedOrders(BY_DUE_DATE); break;
            case 5: w.showSortedOrders(BY_PRICE); break;
            case 6: w.showSortedOrders(BY_CUSTOMER_ID); break;
            case 7: w.showStatistics(); break;
            case 8: w.searchRange(); break;
            case 0: return;
        }
    }
}

int main() {
    Workshop workshop;
    cout << "*************************************************\n"
         << "*        TAILORING ORDER WORKSHOP SYSTEM        *\n"
         << "*         CS212 Data Structures Project         *\n"
         << "*************************************************\n";

    while (true) {
        cout << "\n================== MAIN MENU ==================\n"
             << "  1. Customers\n"
             << "  2. Orders\n"
             << "  3. Workshop floor (sewing)\n"
             << "  4. Reports & sorting\n"
             << "  5. Load sample data (demo)\n"
#ifdef _WIN32
             << "  6. Open graphical interface\n"
#endif
             << "  0. Exit\n";
        #ifdef _WIN32
        int ch = readInt("Select: ", 0, 6);
#else
        int ch = readInt("Select: ", 0, 5);
#endif
        switch (ch) {
#ifdef _WIN32
            case 6: runGUI(workshop); break;
#endif
            case 1: customersMenu(workshop); break;
            case 2: ordersMenu(workshop); break;
            case 3: floorMenu(workshop); break;
            case 4: reportsMenu(workshop); break;
            case 5: workshop.loadSampleData(); break;
            case 0:
                if (readYesNo("Are you sure you want to exit? All data will be lost. (y/n): ")) {
                    cout << "Goodbye!\n";
                    return 0;
                }
                break;
        }
    }
}
