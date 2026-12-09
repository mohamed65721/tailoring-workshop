#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include "../Source_Code/Workshop.h"
int main(){
    BPlusTree t; int out[200];
    assert(t.range(0,100,out,200)==0);
    for(int i=0;i<100;i++) assert(t.insert((i*37)%100+1));
    for(int i=1;i<=100;i++) {assert(t.contains(i));assert(!t.insert(i));}
    assert(t.range(15,85,out,200)==71);
    for(int i=0;i<71;i++) assert(out[i]==i+15);
    assert(t.range(15,85,out,3)==3); assert(!t.contains(101));
    t.clear();assert(!t.contains(1));assert(t.insert(42));assert(t.range(42,42,out,200)==1 && out[0]==42);
    Stack s; int x; assert(!s.pop(x));s.push(1);s.push(2);assert(s.peek(x)&&x==2);assert(s.pop(x)&&x==2);assert(s.pop(x)&&x==1);assert(s.isEmpty());
    Queue q(2);assert(!q.dequeue(x));assert(q.enqueue(1));assert(q.enqueue(2));assert(!q.enqueue(3));assert(q.dequeue(x)&&x==1);assert(q.enqueue(3));assert(q.dequeue(x)&&x==2);assert(q.dequeue(x)&&x==3);assert(q.isEmpty());
    CustomerList c; Customer a={1,"Test","01012345678",{100,80,90,40,60,70}};assert(c.insert(a));assert(!c.insert(a));assert(c.search(1));assert(c.remove(1));assert(c.isEmpty());assert(c.insert(a));
    OrderBST b; Order o={5,1,"Shirt","Hem",20,"2026-12-20",WAITING};assert(b.insert(o));o.orderID=3;assert(b.insert(o));o.orderID=7;assert(b.insert(o));assert(!b.insert(o));assert(b.remove(5));assert(!b.search(5));assert(b.search(3)&&b.search(7));assert(b.size()==2);
    Order arr[3]={o,o,o};arr[0].price=100;arr[1].price=5;arr[2].price=50;insertionSort(arr,3,BY_PRICE);assert(arr[0].price==5&&arr[1].price==50&&arr[2].price==100);
    Workshop w;std::ostringstream log;auto* old=std::cout.rdbuf(log.rdbuf());
    w.loadSampleData();w.sewNextGarment();w.sewNextGarment();w.undoLastFinished();
    auto run=[&](void (Workshop::*fn)(),const std::string& input){std::istringstream in(input);auto* previous=std::cin.rdbuf(in.rdbuf());(w.*fn)();std::cin.rdbuf(previous);std::cin.clear();};
    run(&Workshop::deliverOrder,"1005\n");w.showFinishedStack();assert(log.str().find("(No finished alterations yet.)")!=std::string::npos);
    run(&Workshop::deleteCustomer,"1\n");assert(log.str().find("recorded order(s)")!=std::string::npos);
    run(&Workshop::deleteOrder,"1005\ny\n");run(&Workshop::searchRange,"1001\n1008\n");assert(log.str().find("B+ Tree matches: 6")!=std::string::npos);
    run(&Workshop::placeOrder,"1\n1005\n"); assert(log.str().find("previously used")!=std::string::npos);
    run(&Workshop::searchRange,"1005\n1005\n");assert(log.str().find("B+ Tree matches: 0")!=std::string::npos);
    run(&Workshop::placeOrder,"1\n1010\n1\nNew hem\n75\n"+localDate(3)+"\n");
    run(&Workshop::searchRange,"1010\n1010\n");assert(log.str().find("B+ Tree matches: 1")!=std::string::npos);w.showFinishedStack();
    w.showStatistics();assert(log.str().find("Revenue collected       : 80.00")!=std::string::npos);
    assert(!validName("2") && !validName("Ahmed123") && !validName("---") && validName("Ahmed Hassan") && validName("Anne-Marie"));
    assert(!validPhone("4") && !validPhone("01312345678") && validPhone("01012345678") && validPhone("+201012345678") && !validPhone("+2001012345678"));
    assert(!validDescription("123") && validDescription("Shorten 3 cm"));
    run(&Workshop::addCustomer,"6\n2\nAhmed123\nJane Doe\n4\n01012345678\n0\n100\n80\n90\n40\n60\n70\n");
    assert(log.str().find("Invalid name")!=std::string::npos && log.str().find("Customer Jane Doe (ID 6) added")!=std::string::npos);
    run(&Workshop::deleteCustomer,"6\ny\n");run(&Workshop::addCustomer,"6\n");
    run(&Workshop::placeOrder,"1\n1011\n7\n123\nCoat\n123\nFix 2 cm\n-1\n0x10\n65\n2026-02-30\n"+localDate(-1)+"\n"+localDate(1)+"\n");
    assert(log.str().find("Due date cannot be in the past")!=std::string::npos && log.str().find("Order 1011 created")!=std::string::npos);
    run(&Workshop::deliverOrder,"1011\n");assert(log.str().find("only FINISHED orders can be delivered")!=std::string::npos);
    run(&Workshop::cancelOrder,"1011\ny\n");run(&Workshop::deleteOrder,"1011\ny\n");
    run(&Workshop::searchRange,"1010\n1011\n");
    // Fill the remaining queue slots and ensure undo does not change the finished stack on overflow.
    w.sewNextGarment();
    for(int i=1100;i<1113;i++) run(&Workshop::placeOrder,"1\n"+std::to_string(i)+"\n1\nHem\n50\n"+localDate(2)+"\n");
    // Current queue started at six after sew, so add one more to reach capacity.
    run(&Workshop::placeOrder,"1\n1113\n1\nHem\n50\n"+localDate(2)+"\n");
    w.showQueue(); w.undoLastFinished();
    assert(log.str().find("Waiting: 20 / 20")!=std::string::npos && log.str().find("cannot return the garment right now")!=std::string::npos);
    w.sewNextGarment(); w.undoLastFinished();
    assert(log.str().find("returned to the sewing queue")!=std::string::npos);
    std::cout.rdbuf(old);
    std::ofstream workflowLog("Tests/integrated_workflow.txt");
    workflowLog << log.str();
    if (!workflowLog) {
        std::cerr << "FAIL: could not write integrated workflow transcript.\n";
        return 2;
    }
    std::cout << "PASS: B+ Tree (100 keys, splits, range, duplicate, clear); Stack; Queue; Linked List; BST; Insertion Sort; integrated sew/undo/deliver/delete/range, retired IDs, revenue, invalid names/phones/descriptions/dates/decimal input and full-queue undo.\n";
}
