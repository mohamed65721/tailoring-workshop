#ifndef SORTING_H
#define SORTING_H

#include "Models.h"

enum SortKey { BY_DUE_DATE, BY_PRICE, BY_CUSTOMER_ID };

// true if a must come before b for the chosen key (ties broken by orderID)
bool comesBefore(const Order& a, const Order& b, SortKey key);

// Lab 7 insertion sort: shift larger records to the right.
void insertionSort(Order arr[], int n, SortKey key);
#endif
