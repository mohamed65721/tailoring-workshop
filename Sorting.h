#ifndef SORTING_H
#define SORTING_H

#include "Models.h"

enum SortKey { BY_DUE_DATE, BY_PRICE, BY_CUSTOMER_ID };

// true if a must come before b for the chosen key (ties broken by orderID)
inline bool comesBefore(const Order& a, const Order& b, SortKey key) {
    switch (key) {
        case BY_DUE_DATE:
            if (a.dueDate != b.dueDate) return a.dueDate < b.dueDate;
            break;
        case BY_PRICE:
            if (a.price != b.price) return a.price < b.price;
            break;
        case BY_CUSTOMER_ID:
            if (a.customerID != b.customerID) return a.customerID < b.customerID;
            break;
    }
    return a.orderID < b.orderID;
}

// Lab 7 insertion sort: shift larger records to the right.
inline void insertionSort(Order arr[], int n, SortKey key) {
    for (int i=1; i<n; i++) {
        Order value=arr[i];
        int j=i-1;
        while(j>=0 && comesBefore(value,arr[j],key)) {
            arr[j+1]=arr[j]; j--;
        }
        arr[j+1]=value;
    }
}
#endif
