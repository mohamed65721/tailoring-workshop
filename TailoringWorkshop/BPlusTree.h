#ifndef BPLUSTREE_H
#define BPLUSTREE_H
// Order-4 B+ tree: max 3 keys per node; all record IDs in linked leaves.
class BPlusTree {
    struct Node {
        bool leaf;
        int n, keys[4];
        Node* child[5];
        Node* next;
        Node(bool l);
    };
    Node* root;
    void destroy(Node* p);
    Node* findLeaf(int key) const;
    // Return new right sibling on overflow; separator passed to parent.
    Node* insertRec(Node* p,int key,int& separator);
public:
    BPlusTree();
    ~BPlusTree();
    void clear();
    bool contains(int key) const;
    bool insert(int key);
    // Sorted range scan: descend once then follow leaf links.
    int range(int low,int high,int out[],int capacity) const;
};
#endif
