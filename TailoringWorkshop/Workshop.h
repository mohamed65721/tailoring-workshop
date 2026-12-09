// ============================================================
//  Workshop.h  -  Integration layer: connects all structures
//
//   CustomerList (Linked List) : customers + measurements
//   OrderBST     (BST)         : all orders, key = orderID
//   sewingQueue  (Queue)       : IDs of garments awaiting sewing
//   finishedStack(Stack)       : IDs of recently finished work
//
//  Consistency rules:
//   - Order data lives ONLY in the BST; Queue/Stack hold IDs.
//   - An order is created only if the customer exists AND the
//     queue has space (so BST and Queue never disagree).
//   - A customer with any recorded orders cannot be deleted.
//   - Order IDs (the BST key) can never be changed by update.
// ============================================================
#ifndef WORKSHOP_H
#define WORKSHOP_H

#include <iostream>
#include <string>
#include "Models.h"
#include "Stack.h"
#include "Queue.h"
#include "CustomerList.h"
#include "OrderBST.h"
#include "BPlusTree.h"
#include "Sorting.h"
#include "InputUtils.h"
using namespace std;

class Workshop {
private:
    static const int QUEUE_CAPACITY = 20;   // max garments on the waiting rack
    static const int MAX_ID = 99999;

    CustomerList customers;
    OrderBST orders;
    BPlusTree rangeIndex;
    Queue sewingQueue;
    Stack finishedStack;
    int nextCustomerID;
    int nextOrderID;
    bool usedCustomer[MAX_ID + 1] = {};
    bool usedOrder[MAX_ID + 1] = {};
    bool started = false;
    double archivedRevenue = 0;

    string customerName(int id);

    void printOrderDetails(const Order& o);

    void printCustomer(const Customer& c);

    void printMeasurements(const Customer& c);

    Measurements readMeasurements();

    string chooseGarment();

    Customer* findCustomer();

    Order* findOrder();

    // Shared ID input; the used arrays retain retired IDs for this session.
    int readNewID(const string& label, bool used[], int& next);

    // Remove one ID from the middle of the queue using ONLY queue operations:
    // rotate every element once (dequeue then enqueue) and skip the target. O(n)
    bool removeFromQueue(int id);

    // Shared core for creating an order (used by the menu and the demo data)
    bool createOrder(const Order& o);

    // Preserve LIFO order while removing a delivered/deleted ID.
    void removeFromFinished(int id);
    // Simple deletion policy: rebuild the secondary index from the BST.
    void rebuildRangeIndex();
public:
    void searchRange();
    Workshop();

    // ================== CUSTOMERS (Linked List) ==================
    void addCustomer();

    void updateCustomer();

    void deleteCustomer();

    void searchCustomer();

    void listCustomers();

    void customerHistory();

    // ================== ORDERS (BST + Queue) ==================
    void placeOrder();

    void searchOrder();

    void updateOrder();

    void cancelOrder();

    void deleteOrder();

    // ================== WORKSHOP FLOOR (Queue + Stack) ==================
    void viewNextGarment();

    void sewNextGarment();

    void undoLastFinished();

    void deliverOrder();

    void showQueue();

    void showFinishedStack();

    // ================== REPORTS (BST traversals + Insertion Sort) ==================
    void showOrdersTraversal(int type);

    void showSortedOrders(SortKey key);

    void showStatistics();

    // ================== DEMO DATA ==================
    void loadSampleData();
};

#endif
