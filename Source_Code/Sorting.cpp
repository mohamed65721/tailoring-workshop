#include "Sorting.h"

bool comesBefore(const Order& a, const Order& b, SortKey key) {
    if (key == BY_DUE_DATE && a.dueDate != b.dueDate)
        return a.dueDate < b.dueDate;
    if (key == BY_PRICE && a.price != b.price)
        return a.price < b.price;
    if (key == BY_CUSTOMER_ID && a.customerID != b.customerID)
        return a.customerID < b.customerID;
    return a.orderID < b.orderID;
}

void insertionSort(Order arr[], int n, SortKey key) {
    for (int i=1; i<n; i++) {
        Order value=arr[i];
        int j=i-1;
        while(j>=0 && comesBefore(value,arr[j],key)) {
            arr[j+1]=arr[j]; j--;
        }
        arr[j+1]=value;
    }
}
