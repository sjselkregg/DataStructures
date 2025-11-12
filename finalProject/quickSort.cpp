/*
    File:   quickSort.cpp
    Author: zyBooks
    Updates For Project Functionality By:   Sam Selkregg
    Course:     CPSC237-020
    Purpose:    Contains the quick sort algorithm modified with counters for data analysis.
*/
#include <iostream>

using namespace std;

/*
Function:   quick_sort
Purpose:    sort our array using quick sort, counts number of primitive operations and array comparisons
Parameters: S: the sequence to sort, n: the size of the sequence, comp: the comparison operation, counts: the number of operations and comparisons
*/
template <typename T, typename Compare>
void quick_sort(T* S, int n, Compare comp, int* counts) {
    if (n < 2) return; // Array is trivially sorted
    counts[0]++;                    //primitive operation
    // Divide
    T pivot = S[n - 1]; 
    counts[0]++;                    //primitive operation
    int sizeL = 0, sizeE = 0, sizeG = 0;        //empty sizes instead of lists
    counts[0] += 3;                         //three primitive operations
    T* L = new T[n];                        // strictly less than pivot
    T* E = new T[n];                        // equal to pivot
    T* G = new T[n];                        // strictly greater than pivot
    counts[0] += 3;                 //three primitive operations
    for (int i = 0; i < n; i++) { 
        counts[0] += 2;                //two primitives in forloop  
        if (comp(S[i], pivot)) {
            L[sizeL++] = S[i]; 
            counts[0]++;            //primitive operation
        } else if (comp(pivot, S[i])) {
            G[sizeG++] = S[i]; 
            counts[0]++;            //primitive operation
        } else {
            E[sizeE++] = S[i]; 
            counts[0]++;            //primitive operation
        }
        counts[1] += 2;             //loop comparison operation
    }

    // Conquer
    quick_sort(L, sizeL, comp, counts); 
    quick_sort(G, sizeG, comp, counts); 
    counts[0] += 2; //two primitive operations
    // Concatenate results back into S
    int index = 0;
    for (int i = 0; i < sizeL; i++){ 
        S[index++] = L[i];
        counts[0] += 3;     //primitive operations
    }
    for (int i = 0; i < sizeE; i++){
        S[index++] = E[i];
        counts[0] += 3;     //primitive operations
    }
    for (int i = 0; i < sizeG; i++){
        S[index++] = G[i];
        counts[0] += 3;     //primitive operations
    }

    delete[] L;
    delete[] E;
    delete[] G;
}