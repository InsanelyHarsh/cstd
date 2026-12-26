#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "sort.h"

//TODO: claude
static void swap_bytes(void* a, void* b, size_t size) {
    unsigned char* x = a;
    unsigned char* y = b;
    for (size_t i = 0; i < size; i++) {
        unsigned char t = x[i];
        x[i] = y[i];
        y[i] = t;
    }
}

// sift element at idx down so the subtree rooted at idx is a heap
// is_max = 1 -> max-heap, 0 -> min-heap
static void heapify(char* arr, size_t n, size_t size, size_t idx, comparator compar, int is_max) {
    for (;;) {
        size_t p = idx;
        size_t left = idx*2 + 1;
        size_t right = idx*2 + 2;

        if (left < n) {
            // compare left with parent
            int c = compar(arr+size*p, arr+size*left);
            if ((is_max && c<0) || (!is_max && c>0)) {
                p = left;
            }
        }

        if (right < n) {
            // compare right with current winner
            int c = compar(arr+size*p, arr+size*right);
            if ((is_max && c<0) || (!is_max && c>0)) {
                p = right;
            }
        }

        if (p == idx) return;

        swap_bytes(arr+size*idx, arr+size*p, size);
        idx = p; // continue sifting down from the child
    }
}

// remove top element: swap with last element, heapify 0..n-2.
// the popped element ends up at index n-1
static void heap_pop(char* arr, size_t n, size_t size, comparator compar, int is_max) {
    if (n < 2) return;
    swap_bytes(arr, arr+size*(n-1), size);
    heapify(arr, n-1, size, 0, compar, is_max);
}

void heap_sort(void* base, size_t nmemb, size_t size, comparator compar) {
    if (nmemb < 2) return;
    char* arr = base;

    // build max-heap bottom-up: O(n)
    for (size_t i = nmemb/2; i-- > 0;) {
        heapify(arr, nmemb, size, i, compar, 1);
    }

    // repeatedly move the max to the end -> ascending order
    for (size_t n = nmemb; n > 1; n--) {
        heap_pop(arr, n, size, compar, 1);
    }
}


void sort(void* arr, size_t size, comparator compar, int l, int m, int r) {

    void* temp = malloc(size*(r-l+1));
    if (temp == NULL) return;
    int k = 0; //temp idx

    int i = l; //l..m
    int j = m+1; //m..r
    while(i<=m && j<=r) {
        int c = compar((char*)arr+size*i, (char*)arr+size*j);

        if (c == 0) {// insert twice
            memcpy((char*)temp+size*k, (char*)arr+size*i, size); 
            k++;
            memcpy((char*)temp+size*k, (char*)arr+size*i, size); 
            k++;

            i++, j++;
        }else if (c < 0) {
            memcpy((char*)temp+size*k, (char*)arr+size*i, size); 
            k++;
            i++;
        }else {
            memcpy((char*)temp+size*k, (char*)arr+size*j, size); 
            k++;
            j++;
        }

    }

    // put remaining
    while(i<=m) {
        memcpy((char*)temp+size*k, (char*)arr+size*i, size); 
        k++;
        i++;
    }

    // put remaining
    while(j<=r) {
        memcpy((char*)temp+size*k, (char*)arr+size*j, size); 
        k++;
        j++;
    }

    // copy temp to arr
    memcpy((char*)arr+size*l, temp, size*k);
    free(temp);
}

void merge(void* arr, size_t size, comparator compar, int l, int r) {
    if (l >= r) return;

    int m =  l + (r-l)/2;

    merge(arr, size, compar, l, m);
    merge(arr, size, compar, m+1, r);

    // sort
    sort(arr, size, compar, l, m, r);
}

void merge_sort(void* base, size_t nmemb, size_t size, comparator compar) {
    if (base == NULL || nmemb == 0 || size == 0) return;

    merge(base, size, compar, 0, nmemb-1);
}

/*
find pivot and use that pivot to sort

*/
void quick_sort(void* base, size_t nmemb, size_t size, comparator compar) {
}