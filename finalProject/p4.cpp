/*
	Course:			CPSC 237-020
	File Name: 		p4.cpp
	Created By: 	Sam Selkregg
	Last Modified:	3-Dec-2024
	Purpose:		Uses three sorting algorithms, provided by zyBooks and modified to be functional with arrays, to perform analysis on run time, number of comparisons and primitive operations within these algorithms.
*/				

#include <iostream>
#include <iomanip>
#include "insertionSort.cpp"
#include "mergeSort.cpp"
#include "quickSort.cpp"
#include <ctime>


const int STD_SIZE_ONE = 1000;      //standard sizes
const int STD_SIZE_TWO = 10000;
const int STD_SIZE_THREE = 100000;
const int seed = 9000;		// DO NOT change this seed

using namespace std ;

/* 
    Function:   dispSeq
    Purpose:    displays a sequence of numbers
    Parameters: *x: the sequence to be displayed, sz: the size of the sequence
*/
template <typename T>
void dispSeq(T *x, int sz) {
    int lineChecker = 1;
    for(int i = 0; i < sz; i++){
        if(lineChecker%30==0){
            cout << x[i] << endl;
        }else{
            cout << x[i] << ' ';
        }
        lineChecker++;
    
    }
}

/* 
    Function: makeRandomArray
    Author: Dr. Hussain (Modified by Sam Selkregg)
    Purpose: The following function is provided to you for generating random numbers.
    Parameters: n: the size of the array, seed: used for creating the range of numbers
    Returns: reference to the integer array created
*/
int* makeRandomArray(int n, int seed) {
    srand(seed);
	int num ;
    int *arr = new int[n];
    for (int i = 0; i < n; i++) {
        num = rand() % 10000;
//		store this number in your data structure
        arr[i] = num;
    }
    return arr;
}

/*
    Function:   increasing
    Purpose:    Comparison function used for the mergeSort and quickSort templates to sort in increasing order
    Parameters: N/A
    Returns:    N/A
*/
bool increasing(int x, int y){
    return x<y;
}

/*
    Function:       runMerge
    Purpose:        runs merge sort on three randomly generated arrays and returns performance data
    Parameters:     N/A
    Returns:        allCounts - array containing performance data including: clock ticks, number of primitive operations, number of array comparisons
*/
int* runMerge() {
    int *one = makeRandomArray(STD_SIZE_ONE, seed);
    int *two = makeRandomArray(STD_SIZE_TWO, seed);
    int *three = makeRandomArray(STD_SIZE_THREE, seed);
    int *counts = new int[2]{0, 0};
    int *allCounts = new int[9];
    clock_t start, end;
    // Sort and time first array
    start = clock();
    merge_sort(one, STD_SIZE_ONE, increasing, counts);
    end = clock();
    allCounts[6] = int(end - start);
    allCounts[0] = counts[0];
    allCounts[1] = counts[1];
    delete[] one;

    // Sort and time second array
    cout << endl;
    cout << "Merge-Sort (n = 10000):" << endl;
    cout << "   UNSORTED NUMBERS:" << endl;
    counts[0] = counts[1] = 0; // Reset counts
    dispSeq(two, STD_SIZE_TWO);
    start = clock();
    merge_sort(two, STD_SIZE_TWO, increasing, counts);
    end = clock();
    cout << endl << "   SORTED NUMBERS:" << endl;
    dispSeq(two, STD_SIZE_TWO);
    allCounts[7] = int(end - start);
    allCounts[2] = counts[0];
    allCounts[3] = counts[1];
    delete[] two;

    // Sort and time third array
    counts[0] = counts[1] = 0; // Reset counts
    start = clock();
    merge_sort(three, STD_SIZE_THREE, increasing, counts);
    end = clock();
    allCounts[8] = int(end - start);
    allCounts[4] = counts[0];
    allCounts[5] = counts[1];
    delete[] three;

    delete[] counts;
    return allCounts;
}

/*
    Function:       runQuick
    Purpose:        runs quick sort on three randomly generated arrays and returns performance data
    Parameters:     N/A
    Returns:        allCounts - array containing performance data including: clock ticks, number of primitive operations, number of array comparisons
*/
int* runQuick(){
    int *one = makeRandomArray(STD_SIZE_ONE, seed);
    int *two = makeRandomArray(STD_SIZE_TWO, seed);
    int *three = makeRandomArray(STD_SIZE_THREE, seed);
    int *counts = new int[2] {0, 0};
    int *allCounts = new int[9];
    clock_t start, end;

    //N = 1000
    start = clock();
    quick_sort(one, STD_SIZE_ONE, increasing, counts);
    end = clock();
    allCounts[6] = int(end - start);
    allCounts[0] = counts[0];
    allCounts[1] = counts[1];
    delete[] one;

    //N = 10000
    cout << endl;
    cout << "Quick-Sort (n = 10000):" << endl;
    cout << "   UNSORTED NUMBERS:" << endl;
    counts[0] = counts[1] = 0; // Reset counts
    dispSeq(two, STD_SIZE_TWO);
    start = clock();
    quick_sort(two, STD_SIZE_TWO, increasing, counts);
    end = clock();
    cout << endl << "   SORTED NUMBERS:" << endl;
    dispSeq(two, STD_SIZE_TWO);
    allCounts[7] = int(end - start);
    allCounts[2] = counts[0];
    allCounts[3] = counts[1];
    delete[] two;

    //N = 100000
    counts[0] = counts[1] = 0; // Reset counts
    start = clock();
    quick_sort(three, STD_SIZE_THREE, increasing, counts);
    end = clock();
    allCounts[8] = int(end - start);
    allCounts[4] = counts[0];
    allCounts[5] = counts[1];
    delete[] three;

    delete[] counts;
    return allCounts;
}

/*
    Function:       runInsertion
    Purpose:        runs insertion sort on three randomly generated arrays and returns performance data
    Parameters:     N/A
    Returns:        allCounts - array containing performance data including: clock ticks, number of primitive operations, number of array comparisons
*/
long* runInsertion(){
    int *one = makeRandomArray(STD_SIZE_ONE, seed);
    int *two = makeRandomArray(STD_SIZE_TWO, seed);
    int *three = makeRandomArray(STD_SIZE_THREE, seed);
    long *counts = new long[2];       //first is primitive, second is comparison
    long *allCounts = new long[9];    //each group of two is for the different sizes
    clock_t start, end;

    //RUN N = 1000
    start = clock();
    counts = insertion_sort(one, STD_SIZE_ONE);
    end = clock();
    allCounts[6] = long(end - start);
    allCounts[0] = counts[0];
    allCounts[1] = counts[1];
    delete[] counts;
    counts = new long[2];
    
    //RUN N = 10000
    cout << endl;
    cout << "Insertion-Sort (n = 10000):" << endl;
    cout << "   UNSORTED NUMBERS:" << endl;
    dispSeq(two, STD_SIZE_TWO); //display unsorted second array
    start = clock();
    counts = insertion_sort(two, STD_SIZE_TWO);
    end = clock();
    cout << endl << "   SORTED NUMBERS:" << endl;
    dispSeq(two, STD_SIZE_TWO); //display the sorted second array
    allCounts[7] = long(end-start);
    allCounts[2] = counts[0];
    allCounts[3] = counts[1];
    delete[] counts;
    counts = new long[2];

    //RUN N = 100000
    start = clock();
    counts = insertion_sort(three, STD_SIZE_THREE);
    end = clock();
    allCounts[8] = long(end-start);
    allCounts[4] = counts[0];
    allCounts[5] = counts[1];
    delete[] counts;

    return allCounts;
}

/*
    Function:   completeAnalysis
    Purpose:    Calls three sorting functions to fill data arrays to display to the table.

    Array Structure is as shown according to position:
    0: n = 1000 primitive operations
    1: n = 1000 array comparison operations
    2: n = 10000 primitive operations
    3: n = 10000 array comparison operations
    4: n = 100000 primitive operations
    5: n = 100000 array comparison operations
    6: n = 1000 clock ticks
    7: n = 10000 clock ticks
    8: n = 100000 clock ticks

                The function then uses these arrays to output summary tables to the user.
    Parameters: N/A
    Returns: N/A

*/
void completeAnalysis(){
    //Call sorting algorithms and retrieve data
    long* insertionData = runInsertion();
    int* mergeData = runMerge();
    int* quickData = runQuick();

    //Output number of comparisons table
    cout << endl << "SUMMARY OF STATISTICS: " << endl;
    cout << string(23, '-') << endl;
    cout << "1. Performance Criterion: Number of Comparisons" << endl;
    cout << string(60, '-') << endl;
    cout << setw(15) << left << "Algorithm"  << setw(10) << right << "1000"<< setw(15) << "10000"<< setw(15) << "100000" << endl;
    cout << string(60, '-') << endl;
    cout << setw(15) << left << "Insertion-Sort" << setw(10) << right << insertionData[1]<< setw(15) << insertionData[3]<< setw(15) << insertionData[5] << endl;
    cout << setw(15) << left << "Merge-Sort" << setw(10) << right << mergeData[1] << setw(15) << mergeData[3] << setw(15) << mergeData[5] << endl;
    cout << setw(15) << left << "Quick-Sort" << setw(10) << right << quickData[1] << setw(15) << quickData[3] << setw(15) << quickData[5] << endl;
    
    //Output primitive operations table
    cout << endl;
    cout << "2. Performance Criterion: Number of Primitive Operations" << endl;
    cout << string(60, '-') << endl;
    cout << setw(15) << left << "Algorithm" << setw(10) << right << "1000" << setw(15) << "10000" << setw(15) << "100000" << endl;
    cout << string(60, '-') << endl;
    cout << setw(15) << left << "Insertion-Sort" << setw(10) << right << insertionData[0] << setw(15) << insertionData[2] << setw(15) << insertionData[4] << endl;
    cout << setw(15) << left << "Merge-Sort" << setw(10) << right << mergeData[0] << setw(15) << mergeData[2] << setw(15) << mergeData[4] << endl;
    cout << setw(15) << left << "Quick-Sort" << setw(10) << right << quickData[0] << setw(15) << quickData[2] << setw(15) << quickData[4] << endl;

    //output clock table
    cout << endl;
    cout << "3. Performance Criterion: Execution time measured as number of clock ticks" << endl;
    cout << string(60, '-') << endl;
    cout << setw(15) << left << "Algorithm" << setw(10) << right << "1000" << setw(15) << "10000" << setw(15) << "100000" << endl;
    cout << string(60, '-') << endl;
    cout << setw(15) << left << "Insertion-Sort" << setw(10) << right << insertionData[6] << setw(15) << insertionData[7] << setw(15) << insertionData[8] << endl;
    cout << setw(15) << left << "Merge-Sort" << setw(10) << right << mergeData[6] << setw(15) << mergeData[7] << setw(15) << mergeData[8] << endl;
    cout << setw(15) << left << "Quick-Sort" << setw(10) << right << quickData[6] << setw(15) << quickData[7] << setw(15) << quickData[8] << endl;


}

/*
    Function:   main
    Purpose:    calls completeAnalysis to run our program
    Parameters: N/A
    Returns: 0 on successful completion
*/
int main() {
    completeAnalysis();

	return 0 ;
}
