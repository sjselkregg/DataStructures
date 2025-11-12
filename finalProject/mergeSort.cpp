/*
    File:   mergeSort.cpp
    Author: zyBooks
    Updates For Project Functionality By:   Sam Selkregg
    Course:     CPSC 237-020
    Purpose:    Contains the merge sort algorithm modified with counters for data analysis.
*/
#include <iostream>
#include <cstring>
using namespace std;

/*
Function:   merge_sort
Author:     zyBooks
Purpose:    runs merge sort on our data and returns counts of primitive operations and comparisons
Parameters: S: the sequence of data to sort, n: the size of our data, comp: the comparison function, count: array of counts 
Returns:    counts: the number of comparisons and primitive operations
*/
template <typename T, typename Compare>
void merge_sort(T* S, int n, Compare comp, int *count) {
    if (n < 2) return; // array is trivially sorted
    count[0]++;
    int mid = n / 2;
    count[0]++;

    // Temporary arrays for left and right halves
    T* S1 = new T[mid];
    T* S2 = new T[n - mid];
    count[0]+=2;

    // Copy data into temporary arrays
    memcpy(S1, S, mid * sizeof(T));
    memcpy(S2, S + mid, (n - mid) * sizeof(T));
    count[0]+=4;

    // Conquer (with recursion)
    merge_sort(S1, mid, comp, count);
    merge_sort(S2, n - mid, comp, count);
    count[0]++;
    // Merge results
    int size1= mid;
    int size2 = n-mid;
    int i = 0, j = 0, k = 0;
    count[0]+=6;
    while (i < size1 && j < size2) {
        if (comp(S1[i], S2[j])) { 
            S[k++] = S1[i++]; // copy ith element of S1 to S
        } else {
            S[k++] = S2[j++]; // copy jth element of S2 to S
        }
        count[1]++;
    }

    while (i < size1){
         S[k++] = S1[i++];      //handle extra elements in S1
         count[0]+=2;
    }
    while (j < size2){
         S[k++] = S2[j++];      //handle extra elements in S2
         count[0]+=2;
    }

    
    delete[] S1;
    delete[] S2;
}