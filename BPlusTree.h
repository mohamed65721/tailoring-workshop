#ifndef BPLUSTREE_H
#define BPLUSTREE_H
// Order-4 B+ tree: max 3 keys per node; all record IDs in linked leaves.
class BPlusTree {
    struct Node {
        bool leaf;
        int n, keys[4];
        Node* child[5];
        Node* next;
        Node(bool l) : leaf(l), n(0), next(nullptr) {
            for (int i=0;i<5;i++) child[i]=nullptr;
        }
    };
    Node* root;
    void destroy(Node* p) {
        if (!p) return;
        if (!p->leaf) for(int i=0;i<=p->n;i++) destroy(p->child[i]);
        delete p;
    }
    Node* findLeaf(int key) const {
        Node* p=root;
        while(p && !p->leaf) {
            int i=0; while(i<p->n && key>=p->keys[i]) i++;
            p=p->child[i];
        }
        return p;
    }
    // Return new right sibling on overflow; separator passed to parent.
    Node* insertRec(Node* p,int key,int& separator) {
        int i=0;
        if(p->leaf) {
            while(i<p->n && p->keys[i]<key) i++;
            for(int j=p->n;j>i;j--) p->keys[j]=p->keys[j-1];
            p->keys[i]=key; p->n++;
            if(p->n<=3) return nullptr;
            Node* r=new Node(true); r->n=2;
            for(int j=0;j<2;j++) r->keys[j]=p->keys[j+2];
            p->n=2; r->next=p->next; p->next=r;
            separator=r->keys[0]; return r;
        }
        while(i<p->n && key>=p->keys[i]) i++;
        int sep=0; Node* r=insertRec(p->child[i],key,sep);
        if(!r) return nullptr;
        for(int j=p->n;j>i;j--) {p->keys[j]=p->keys[j-1];p->child[j+1]=p->child[j];}
        p->keys[i]=sep; p->child[i+1]=r; p->n++;
        if(p->n<=3) return nullptr;
        Node* right=new Node(false); separator=p->keys[2];
        right->n=1; right->keys[0]=p->keys[3];
        right->child[0]=p->child[3]; right->child[1]=p->child[4];
        p->child[3]=p->child[4]=nullptr; p->n=2;
        return right;
    }
public:
    BPlusTree():root(nullptr){}
    ~BPlusTree(){clear();}
    void clear(){destroy(root);root=nullptr;}
    bool contains(int key) const {
        Node* p=findLeaf(key); if(!p) return false;
        for(int i=0;i<p->n;i++) if(p->keys[i]==key) return true;
        return false;
    }
    bool insert(int key) {
        if(contains(key)) return false;
        if(!root) root=new Node(true);
        int sep=0; Node* r=insertRec(root,key,sep);
        if(r){Node* p=new Node(false);p->n=1;p->keys[0]=sep;p->child[0]=root;p->child[1]=r;root=p;}
        return true;
    }
    // Sorted range scan: descend once then follow leaf links.
    int range(int low,int high,int out[],int capacity) const {
        if(low>high || capacity<=0) return 0;
        int count=0; Node* p=findLeaf(low);
        while(p){for(int i=0;i<p->n;i++){
            int k=p->keys[i]; if(k>high || count==capacity) return count;
            if(k>=low) out[count++]=k;
        }p=p->next;} return count;
    }
};
#endif
