/*
    File:   insertionSort.cpp
    Author: zyBooks
    Updates For Project Functionality By:   Sam Selkregg
    Course:     CPSC 237-020
    Purpose:    Contains the insertion sort algorithm modified with counters for data analysis.
*/
#include <iostream>

using namespace std;

/*
    Function:   insertion_sort
    Author:     zyBooks
    Purpose:    sort our algorithm using insertion sort
    Parameters: data: the data to be sorted, n: the size of the data
*/
template <typename T>
long* insertion_sort(T data[], int n) {
    long *counters = new long[2];                 //counters to be returned for analysis
    counters[0] = 0;
    counters[1] = 0;
    for (int k = 1; k < n; k++) {               // begin with second character
        counters[0] += 2;       //account for comparison and addition in forloop
        T cur{data[k]};                         // might relocate cur=data[k]
        counters[0]++;
        int j{k};                               // find correct index j for cur
        counters[0]++;
        while (j > 0 && cur < data[j - 1]) {    // thus, data[j - 1] must move after cur
            counters[1]++;
            counters[0]++;
            data[j] = data[j - 1];              // slide data[j - 1] rightward
            counters[0]++;
            j--;                                // and consider previous j
            counters[0]++;
        }
        data[j] = cur;                           // this is the proper place for cur
        counters[0]++;
    }
    return counters;
}