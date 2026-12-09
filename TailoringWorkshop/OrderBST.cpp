#include "OrderBST.h"

OrderBST::Node* OrderBST::insertRec(Node* n, const Order& o, bool& inserted) {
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

OrderBST::Node* OrderBST::findMin(Node* n) const {
    while (n->left != nullptr) n = n->left;
    return n;
}

OrderBST::Node* OrderBST::removeRec(Node* n, int key, bool& removed) {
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

void OrderBST::traverse(Node* n, int type) const {
    if (n == nullptr) return;
    if (type == 2) printOrderRow(n->data); // preorder
    traverse(n->left, type);
    if (type == 1) printOrderRow(n->data); // inorder
    traverse(n->right, type);
    if (type == 3) printOrderRow(n->data); // postorder
}

void OrderBST::toArrayRec(Node* n, Order arr[], int& i, int maxSize) const {
    if (n == nullptr || i >= maxSize) return;
    toArrayRec(n->left, arr, i, maxSize);
    if (i < maxSize) arr[i++] = n->data;
    toArrayRec(n->right, arr, i, maxSize);
}

void OrderBST::byCustomerRec(Node* n, int custID, int& found) const {
    if (n == nullptr) return;
    byCustomerRec(n->left, custID, found);
    if (n->data.customerID == custID) {
        if (found == 0) printOrderHeader();
        printOrderRow(n->data);
        found++;
    }
    byCustomerRec(n->right, custID, found);
}

Order* OrderBST::searchRec(Node* n,int id) {
    if(!n) return nullptr;
    if(n->data.orderID==id) return &n->data;
    if(id<n->data.orderID) return searchRec(n->left,id);
    return searchRec(n->right,id);
}

int OrderBST::countForCustomer(Node* n, int id, bool activeOnly) const {
    if (!n) return 0;
    int here = 0;
    if (n->data.customerID == id && (!activeOnly ||
        n->data.status == WAITING || n->data.status == FINISHED)) here = 1;
    return here + countForCustomer(n->left, id, activeOnly)
                + countForCustomer(n->right, id, activeOnly);
}

int OrderBST::heightRec(Node* n) const {
    if (n == nullptr) return -1;
    int l = heightRec(n->left), r = heightRec(n->right);
    return 1 + (l > r ? l : r);
}

void OrderBST::destroy(Node* n) {
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

OrderBST::OrderBST() : root(nullptr), count(0) {}

OrderBST::~OrderBST() { destroy(root); }

bool OrderBST::insert(const Order& o) {
    bool inserted = false;
    root = insertRec(root, o, inserted);
    if (inserted) count++;
    return inserted;
}

bool OrderBST::remove(int orderID) {
    bool removed = false;
    root = removeRec(root, orderID, removed);
    if (removed) count--;
    return removed;
}

Order* OrderBST::search(int orderID) {
    return searchRec(root,orderID);
}

void OrderBST::inorder() const { traverse(root, 1); }    // sorted by order ID

void OrderBST::preorder() const { traverse(root, 2); }

void OrderBST::postorder() const { traverse(root, 3); }

int OrderBST::toArray(Order arr[], int maxSize) const {
    int i = 0;
    toArrayRec(root, arr, i, maxSize);
    return i;
}

int OrderBST::displayByCustomer(int custID) const {
    int found = 0;
    byCustomerRec(root, custID, found);
    return found;
}

int OrderBST::countAllForCustomer(int id) const { return countForCustomer(root,id,false); }

int OrderBST::countActiveForCustomer(int custID) const { return countForCustomer(root,custID,true); }

int OrderBST::height() const { return heightRec(root); }

bool OrderBST::isEmpty() const { return root == nullptr; }

int OrderBST::size() const { return count; }
