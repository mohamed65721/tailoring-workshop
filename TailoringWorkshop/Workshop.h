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

    string customerName(int id) {
        Customer* c = customers.search(id);
        return c ? c->name : "(deleted customer)";
    }

    void printOrderDetails(const Order& o) {
        cout << "  Order ID    : " << o.orderID << "\n"
             << "  Customer    : " << o.customerID << " - " << customerName(o.customerID) << "\n"
             << "  Garment     : " << o.garment << "\n"
             << "  Alteration  : " << o.alteration << "\n"
             << "  Price       : " << fixed << setprecision(2) << o.price << "\n"
             << "  Due date    : " << o.dueDate << "\n"
             << "  Status      : " << statusName(o.status) << "\n";
    }

    void printMeasurements(const Customer& c) {
        cout << fixed << setprecision(1)
             << "  Measurements (cm): chest " << c.m.chest << " | waist " << c.m.waist
             << " | hips " << c.m.hips << " | shoulder " << c.m.shoulder
             << " | sleeve " << c.m.sleeve << " | length " << c.m.length << "\n";
    }

    Measurements readMeasurements() {
        Measurements m;
        cout << "  Enter measurements in cm:\n";
        m.chest    = readDouble("    Chest    : ", 30, 250);
        m.waist    = readDouble("    Waist    : ", 30, 250);
        m.hips     = readDouble("    Hips     : ", 30, 250);
        m.shoulder = readDouble("    Shoulder : ", 20, 80);
        m.sleeve   = readDouble("    Sleeve   : ", 10, 100);
        m.length   = readDouble("    Length   : ", 20, 200);
        return m;
    }

    string chooseGarment() {
        cout << "  Garment type: 1) Shirt  2) Trousers  3) Dress  4) Suit Jacket\n"
             << "                5) Abaya  6) Skirt     7) Other\n";
        int g = readInt("  Choice: ", 1, 7);
        const char* names[] = {"Shirt", "Trousers", "Dress", "Suit Jacket", "Abaya", "Skirt"};
        if (g == 7) return readText("  Type the garment name: ", 20);
        return names[g - 1];
    }

    int generateOrderID() {
        while (nextOrderID <= MAX_ID && usedOrder[nextOrderID]) nextOrderID++;
        if (nextOrderID <= MAX_ID) return nextOrderID;
        for (int i = 1; i <= MAX_ID; i++) if (!usedOrder[i]) return i;
        return -1;
    }

    int generateCustomerID() {
        while (nextCustomerID <= MAX_ID && usedCustomer[nextCustomerID]) nextCustomerID++;
        return nextCustomerID <= MAX_ID ? nextCustomerID : -1;
    }

    // Remove one ID from the middle of the queue using ONLY queue operations:
    // rotate every element once (dequeue then enqueue) and skip the target. O(n)
    bool removeFromQueue(int id) {
        int n = sewingQueue.size();
        bool found = false;
        for (int i = 0; i < n; i++) {
            int x;
            sewingQueue.dequeue(x);
            if (x == id && !found) { found = true; continue; }
            sewingQueue.enqueue(x);
        }
        return found;
    }

    // Shared core for creating an order (used by the menu and the demo data)
    bool createOrder(const Order& o) {
        if (o.orderID < 1 || o.orderID > MAX_ID || usedOrder[o.orderID] ||
            !customers.search(o.customerID) || o.status != WAITING || sewingQueue.isFull()) return false;
        if (!orders.insert(o)) return false;      // duplicate key
        if (!rangeIndex.insert(o.orderID)) { orders.remove(o.orderID); return false; }
        if (!sewingQueue.enqueue(o.orderID)) { orders.remove(o.orderID); rebuildRangeIndex(); return false; }
        usedOrder[o.orderID] = true;
        started = true;
        return true;
    }

    // Preserve LIFO order while removing a delivered/deleted ID.
    void removeFromFinished(int id) {
        Stack temp; int x;
        while(finishedStack.pop(x)) if(x!=id) temp.push(x);
        while(temp.pop(x)) finishedStack.push(x);
    }
    // Simple deletion policy: rebuild the secondary index from the BST.
    void rebuildRangeIndex() {
        rangeIndex.clear();
        int n=orders.size();
        Order* arr=new Order[n];
        n=orders.toArray(arr,n);
        for(int i=0;i<n;i++) rangeIndex.insert(arr[i].orderID);
        delete[] arr;
    }
public:
    void searchRange() {
        int low=readInt("  Minimum order ID: ",1,MAX_ID);
        int high=readInt("  Maximum order ID: ",low,MAX_ID);
        int* ids=new int[orders.size()];
        int n=rangeIndex.range(low,high,ids,orders.size());
        if(n==0) cout << "  No orders in this range.\n";
        else { printOrderHeader(); for(int i=0;i<n;i++) {
            Order* o=orders.search(ids[i]); if(o) printOrderRow(*o);
        }}
        cout << "  B+ Tree matches: " << n << "\n";
        delete[] ids;
    }
    Workshop() : sewingQueue(QUEUE_CAPACITY), nextCustomerID(1), nextOrderID(1001) {}

    // ================== CUSTOMERS (Linked List) ==================
    void addCustomer() {
        cout << "\n--- Add New Customer ---\n";
        int id = readInt("  Customer ID (1-99999, 0 = auto): ", 0, MAX_ID);
        if (id == 0) {
            id = generateCustomerID();
            if (id < 0) { cout << "  [!] No free customer IDs left.\n"; return; }
            cout << "  Auto-assigned customer ID: " << id << "\n";
        } else if (usedCustomer[id]) {
            cout << "  [!] Customer ID " << id << " already exists or was previously used. Choose a new ID.\n";
            return;
        }
        Customer c;
        c.id = id;
        c.name = readName("  Full name (English): ");
        c.phone = readPhone("  Phone: ");
        c.m = readMeasurements();
        if (!customers.insert(c)) { cout << "  [!] Customer could not be added.\n"; return; }
        usedCustomer[id] = true;
        started = true;
        cout << "  [OK] Customer " << c.name << " (ID " << id << ") added. Total customers: "
             << customers.size() << "\n";
    }

    void updateCustomer() {
        cout << "\n--- Update Customer ---\n";
        if (customers.isEmpty()) { cout << "  [!] No customers registered yet.\n"; return; }
        int id = readInt("  Customer ID: ", 1, MAX_ID);
        Customer* c = customers.search(id);
        if (c == nullptr) { cout << "  [!] Customer ID " << id << " not found.\n"; return; }
        printCustomerHeader();
        printCustomerRow(*c);
        cout << "  Update: 1) Name  2) Phone  3) Measurements  0) Cancel\n";
        int ch = readInt("  Choice: ", 0, 3);
        if (ch == 0) { cout << "  Update cancelled.\n"; return; }
        if (ch == 1) c->name = readName("  New name (English): ");
        if (ch == 2) c->phone = readPhone("  New phone: ");
        if (ch == 3) c->m = readMeasurements();
        cout << "  [OK] Customer " << id << " updated (ID unchanged).\n";
    }

    void deleteCustomer() {
        cout << "\n--- Delete Customer ---\n";
        if (customers.isEmpty()) { cout << "  [!] No customers registered yet.\n"; return; }
        int id = readInt("  Customer ID: ", 1, MAX_ID);
        Customer* c = customers.search(id);
        if (c == nullptr) { cout << "  [!] Customer ID " << id << " not found.\n"; return; }
        int recorded = orders.countAllForCustomer(id);
        if (recorded > 0) {
            cout << "  [!] Cannot delete: customer has " << recorded
                 << " recorded order(s). Delete closed order records first.\n";
            return;
        }
        string name = c->name;
        if (!readYesNo("  Delete " + name + "? (y/n): ")) { cout << "  Deletion cancelled.\n"; return; }
        customers.remove(id);
        cout << "  [OK] Customer " << name << " deleted. Total customers: " << customers.size() << "\n";
    }

    void searchCustomer() {
        cout << "\n--- Search Customer ---\n";
        if (customers.isEmpty()) { cout << "  [!] No customers registered yet.\n"; return; }
        cout << "  Search by: 1) ID  2) Name\n";
        int ch = readInt("  Choice: ", 1, 2);
        if (ch == 1) {
            int id = readInt("  Customer ID: ", 1, MAX_ID);
            Customer* c = customers.search(id);
            if (c == nullptr) { cout << "  [!] Customer ID " << id << " not found.\n"; return; }
            printCustomerHeader();
            printCustomerRow(*c);
        } else {
            string part = readText("  Name (or part of it): ", 40);
            int found = customers.displayByName(part);
            if (found == 0) cout << "  [!] No customer name contains \"" << part << "\".\n";
            else cout << "  " << found << " match(es) found.\n";
        }
    }

    void listCustomers() {
        cout << "\n--- All Customers (Linked List traversal) ---\n";
        customers.displayAll();
    }

    void customerHistory() {
        cout << "\n--- Customer Profile & Order History ---\n";
        if (customers.isEmpty()) { cout << "  [!] No customers registered yet.\n"; return; }
        int id = readInt("  Customer ID: ", 1, MAX_ID);
        Customer* c = customers.search(id);
        if (c == nullptr) { cout << "  [!] Customer ID " << id << " not found.\n"; return; }
        cout << "  " << c->name << " | phone " << c->phone << "\n";
        printMeasurements(*c);
        cout << "\n";
        int found = orders.displayByCustomer(id);
        if (found == 0) cout << "  (This customer has no orders yet.)\n";
        else cout << "  Orders: " << found << " | still active: " << orders.countActiveForCustomer(id) << "\n";
    }

    // ================== ORDERS (BST + Queue) ==================
    void placeOrder() {
        cout << "\n--- Place New Order ---\n";
        if (customers.isEmpty()) { cout << "  [!] No customers registered. Add a customer first.\n"; return; }
        if (sewingQueue.isFull()) {
            cout << "  [!] Sewing queue is FULL (" << QUEUE_CAPACITY
                 << " garments). Process garments before accepting new orders.\n";
            return;
        }
        int custID = readInt("  Customer ID: ", 1, MAX_ID);
        Customer* c = customers.search(custID);
        if (c == nullptr) { cout << "  [!] Customer ID " << custID << " not found. Register the customer first.\n"; return; }
        cout << "  Customer: " << c->name << "\n";
        printMeasurements(*c);

        int id = readInt("  Order ID (1-99999, 0 = auto): ", 0, MAX_ID);
        if (id == 0) {
            id = generateOrderID();
            if (id < 0) { cout << "  [!] No free order IDs left.\n"; return; }
            cout << "  Auto-assigned order ID: " << id << "\n";
        } else if (usedOrder[id]) {
            cout << "  [!] Order ID " << id << " already exists or was previously used. Choose a new ID.\n";
            return;
        }
        Order o;
        o.orderID = id;
        o.customerID = custID;
        o.garment = chooseGarment();
        o.alteration = readText("  Alteration required: ", 40);
        o.price = readDouble("  Price: ", 1, 100000);
        o.dueDate = readDate("  Due date (YYYY-MM-DD): ");
        o.status = WAITING;

        if (createOrder(o))
            cout << "  [OK] Order " << id << " created and added to the sewing queue (position "
                 << sewingQueue.size() << ").\n";
        else
            cout << "  [!] Order could not be created.\n";
    }

    void searchOrder() {
        cout << "\n--- Search Order by ID (BST search) ---\n";
        if (orders.isEmpty()) { cout << "  [!] No orders in the system.\n"; return; }
        int id = readInt("  Order ID: ", 1, MAX_ID);
        Order* o = orders.search(id);
        if (o == nullptr) { cout << "  [!] Order " << id << " not found.\n"; return; }
        printOrderDetails(*o);
    }

    void updateOrder() {
        cout << "\n--- Update Order ---\n";
        if (orders.isEmpty()) { cout << "  [!] No orders in the system.\n"; return; }
        int id = readInt("  Order ID: ", 1, MAX_ID);
        Order* o = orders.search(id);
        if (o == nullptr) { cout << "  [!] Order " << id << " not found.\n"; return; }
        if (o->status == DELIVERED || o->status == CANCELLED) {
            cout << "  [!] Order is " << statusName(o->status) << " and can no longer be changed.\n";
            return;
        }
        printOrderDetails(*o);
        cout << "  Update: 1) Alteration  2) Price  3) Due date  0) Cancel\n";
        int ch = readInt("  Choice: ", 0, 3);
        if (ch == 0) { cout << "  Update cancelled.\n"; return; }
        if (ch == 1 && o->status != WAITING) { cout << "  [!] Undo the finished order before changing the alteration.\n"; return; }
        if (ch == 1) o->alteration = readText("  New alteration: ", 40);
        if (ch == 2) o->price = readDouble("  New price: ", 1, 100000);
        if (ch == 3) o->dueDate = readDate("  New due date (YYYY-MM-DD): ");
        cout << "  [OK] Order " << id << " updated. (The order ID is the BST key and is never changed.)\n";
    }

    void cancelOrder() {
        cout << "\n--- Cancel Order ---\n";
        if (orders.isEmpty()) { cout << "  [!] No orders in the system.\n"; return; }
        int id = readInt("  Order ID: ", 1, MAX_ID);
        Order* o = orders.search(id);
        if (o == nullptr) { cout << "  [!] Order " << id << " not found.\n"; return; }
        if (o->status != WAITING) {
            cout << "  [!] Only WAITING orders can be cancelled (this one is "
                 << statusName(o->status) << ").\n";
            return;
        }
        if (!readYesNo("  Cancel order " + to_string(id) + "? (y/n): ")) { cout << "  Kept.\n"; return; }
        if (!removeFromQueue(id)) { cout << "  [!] Order missing from queue. No changes made.\n"; return; }
        o->status = CANCELLED;
        cout << "  [OK] Order " << id << " cancelled and removed from the sewing queue. Queue size: "
             << sewingQueue.size() << "\n";
    }

    void deleteOrder() {
        cout << "\n--- Delete Order Record (BST delete) ---\n";
        if (orders.isEmpty()) { cout << "  [!] No orders in the system.\n"; return; }
        int id = readInt("  Order ID: ", 1, MAX_ID);
        Order* o = orders.search(id);
        if (o == nullptr) { cout << "  [!] Order " << id << " not found.\n"; return; }
        if (o->status != DELIVERED && o->status != CANCELLED) {
            cout << "  [!] Only DELIVERED or CANCELLED orders can be deleted (this one is "
                 << statusName(o->status) << ").\n";
            return;
        }
        if (!readYesNo("  Permanently delete order " + to_string(id) + "? (y/n): ")) { cout << "  Kept.\n"; return; }
        if (o->status == DELIVERED) archivedRevenue += o->price;
        orders.remove(id);
        removeFromFinished(id);
        rebuildRangeIndex();
        cout << "  [OK] Order " << id << " deleted. Orders in BST: " << orders.size() << "\n";
    }

    // ================== WORKSHOP FLOOR (Queue + Stack) ==================
    void viewNextGarment() {
        int id;
        if (!sewingQueue.front(id)) { cout << "\n  Sewing queue is empty - nothing to sew.\n"; return; }
        cout << "\n--- Next Garment (front of queue) ---\n";
        Order* o = orders.search(id);
        if (o) printOrderDetails(*o);
    }

    void sewNextGarment() {
        cout << "\n--- Sew Next Garment (dequeue -> push) ---\n";
        int id;
        if (!sewingQueue.front(id)) { cout << "  [!] Sewing queue is empty - nothing to sew.\n"; return; }
        Order* o = orders.search(id);
        if (!o || o->status != WAITING) { cout << "  [!] Invalid queue record; no changes made.\n"; return; }
        finishedStack.push(id);
        sewingQueue.dequeue(id);
        o->status = FINISHED;
        cout << "  [OK] Finished: order " << id << " (" << o->garment << " - " << o->alteration
             << ") for " << customerName(o->customerID) << ".\n"
             << "  Ready for pickup. Remaining in queue: " << sewingQueue.size() << "\n";
    }

    void undoLastFinished() {
        cout << "\n--- Undo Last Finished Alteration (pop) ---\n";
        int id;
        if (!finishedStack.peek(id)) { cout << "  [!] No finished alterations to undo.\n"; return; }
        Order* o = orders.search(id);
        if (o == nullptr || o->status != FINISHED) {
            finishedStack.pop(id);
            cout << "  [!] Order " << id << " was already "
                 << (o ? statusName(o->status) : string("deleted"))
                 << " - it cannot be undone. Removed from history.\n";
            return;
        }
        if (sewingQueue.isFull()) {
            cout << "  [!] Sewing queue is full; cannot return the garment right now.\n";
            return;
        }
        if (!sewingQueue.enqueue(id)) return;
        finishedStack.pop(id);
        o->status = WAITING;
        cout << "  [OK] Undo: order " << id << " returned to the sewing queue for rework (position "
             << sewingQueue.size() << ").\n";
    }

    void deliverOrder() {
        cout << "\n--- Deliver Order to Customer ---\n";
        if (orders.isEmpty()) { cout << "  [!] No orders in the system.\n"; return; }
        int id = readInt("  Order ID: ", 1, MAX_ID);
        Order* o = orders.search(id);
        if (o == nullptr) { cout << "  [!] Order " << id << " not found.\n"; return; }
        if (o->status != FINISHED) {
            cout << "  [!] Order is " << statusName(o->status) << "; only FINISHED orders can be delivered.\n";
            return;
        }
        o->status = DELIVERED;
        removeFromFinished(id);
        cout << "  [OK] Order " << id << " delivered to " << customerName(o->customerID)
             << ". Amount collected: " << fixed << setprecision(2) << o->price << "\n";
    }

    void showQueue() {
        cout << "\n--- Sewing Queue (front -> rear) ---\n";
        if (sewingQueue.isEmpty()) { cout << "  (Queue is empty.)  Capacity: " << QUEUE_CAPACITY << "\n"; return; }
        int ids[QUEUE_CAPACITY];
        int n = sewingQueue.copyTo(ids, QUEUE_CAPACITY);
        cout << left << setw(5) << "Pos";
        printOrderHeader();
        for (int i = 0; i < n; i++) {
            Order* o = orders.search(ids[i]);
            if (o) { cout << left << setw(5) << (i + 1); printOrderRow(*o); }
        }
        cout << "  Waiting: " << n << " / " << QUEUE_CAPACITY << (sewingQueue.isFull() ? "  (FULL)" : "") << "\n";
    }

    void showFinishedStack() {
        cout << "\n--- Recently Finished Alterations Awaiting Pickup (top -> bottom) ---\n";
        if (finishedStack.isEmpty()) { cout << "  (No finished alterations yet.)\n"; return; }
        int n = finishedStack.size();
        int* ids = new int[n];
        n = finishedStack.copyTo(ids, n);
        printOrderHeader();
        for (int i = 0; i < n; i++) {
            Order* o = orders.search(ids[i]);
            if (o) printOrderRow(*o);
            else cout << left << setw(8) << ids[i] << "(record deleted)\n";
        }
        cout << "  Finished stack size: " << n << "  (top = most recent)\n";
        delete[] ids;
    }

    // ================== REPORTS (BST traversals + Insertion Sort) ==================
    void showOrdersTraversal(int type) {
        const char* names[] = {"", "Inorder (sorted by Order ID)", "Preorder", "Postorder"};
        cout << "\n--- All Orders: " << names[type] << " ---\n";
        if (orders.isEmpty()) { cout << "  (No orders in the system.)\n"; return; }
        printOrderHeader();
        if (type == 1) orders.inorder();
        else if (type == 2) orders.preorder();
        else orders.postorder();
        cout << "  Total orders: " << orders.size() << "\n";
    }

    void showSortedOrders(SortKey key) {
        const char* names[] = {"Due Date (earliest first)", "Price (lowest first)", "Customer ID"};
        cout << "\n--- Orders sorted by " << names[key] << " (Insertion Sort) ---\n";
        if (orders.isEmpty()) { cout << "  (No orders in the system.)\n"; return; }
        int n = orders.size();
        Order* arr = new Order[n];
        n = orders.toArray(arr, n);
        insertionSort(arr, n, key);
        printOrderHeader();
        for (int i = 0; i < n; i++) printOrderRow(arr[i]);
        cout << "  Sorted " << n << " orders (worst case O(n^2)).\n";
        delete[] arr;
    }

    void showStatistics() {
        cout << "\n--- Workshop Statistics ---\n";
        int counts[4] = {0, 0, 0, 0};
        double collected = archivedRevenue, pending = 0;
        int n = orders.size();
        if (n > 0) {
            Order* arr = new Order[n];
            n = orders.toArray(arr, n);
            for (int i = 0; i < n; i++) {
                counts[arr[i].status]++;
                if (arr[i].status == DELIVERED) collected += arr[i].price;
                else if (arr[i].status != CANCELLED) pending += arr[i].price;
            }
            delete[] arr;
        }
        cout << "  Customers (Linked List) : " << customers.size() << "\n"
             << "  Orders (BST)            : " << orders.size() << "   | BST height (edges): " << (orders.isEmpty() ? string("n/a (empty tree)") : to_string(orders.height())) << "\n"
             << "     Waiting   : " << counts[WAITING] << "\n"
             << "     Finished  : " << counts[FINISHED] << "\n"
             << "     Delivered : " << counts[DELIVERED] << "\n"
             << "     Cancelled : " << counts[CANCELLED] << "\n"
             << "  Sewing queue (Queue)    : " << sewingQueue.size() << " / " << QUEUE_CAPACITY << "\n"
             << "  Finished awaiting pickup (Stack): " << finishedStack.size() << "\n"
             << fixed << setprecision(2)
             << "  Revenue collected       : " << collected << "\n"
             << "  Revenue pending         : " << pending << "\n";
    }

    // ================== DEMO DATA ==================
    void loadSampleData() {
        cout << "\n--- Load Sample Data ---\n";
        if (started || !customers.isEmpty() || !orders.isEmpty()) {
            cout << "  [!] Sample data can only be loaded at the start of a new session.\n";
            return;
        }
        Customer cs[] = {
            {1, "Sample Customer 1",   "00000000001", {102, 88, 98, 46, 62, 75}},
            {2, "Sample Customer 2",       "00000000002", {90, 72, 96, 39, 58, 110}},
            {3, "Sample Customer 3",    "00000000003", {110, 95, 104, 48, 64, 78}},
            {4, "Sample Customer 4",   "00000000004", {86, 68, 92, 37, 56, 105}},
            {5, "Sample Customer 5","00000000005", {98, 84, 96, 45, 61, 104}}
        };
        for (int i = 0; i < 5; i++) { customers.insert(cs[i]); usedCustomer[cs[i].id] = true; }
        nextCustomerID = 6;

        // Inserted in a non-sorted order so the BST is not a straight line
        Order os[] = {
            {1005, 1, "Trousers",    "Shorten 3 cm",          80,  localDate(5), WAITING},
            {1002, 2, "Dress",       "Take in waist 2 cm",    150, localDate(2), WAITING},
            {1008, 3, "Suit Jacket", "Adjust sleeves",        220, localDate(10), WAITING},
            {1001, 4, "Abaya",       "Hem length",            120, localDate(1), WAITING},
            {1003, 5, "Shirt",       "Slim fit sides",        90,  localDate(3), WAITING},
            {1007, 1, "Suit Jacket", "Let out chest 2 cm",    250, localDate(8), WAITING},
            {1006, 2, "Skirt",       "Replace zipper",        60,  localDate(4), WAITING}
        };
        for (int i = 0; i < 7; i++) createOrder(os[i]);
        nextOrderID = 1009;

        cout << "  [OK] Loaded 5 customers and 7 orders (all waiting in the sewing queue).\n";
    }
};

#endif
