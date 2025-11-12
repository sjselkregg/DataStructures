/*	File:			sort.cpp
	Last Modified:	12-Sep-24
	Purpose:		Implements the Insertion Sort Algorithm
					The insertion_sort function based on given pseudocode and the 
					main function are to be written by the students to demonstrate
					the working of algorithm. Also, write the disp_arr function
					to display the array after each iteration.
	Simplifications:
		1. Array is a static array of integers.
	Functions Needed:
		1. disp_arr			To display the array passed as a parameter
		2. insertion_sort	To sort the array passed as a parameter
*/

#include <iostream>
#include <string.h>
using namespace std ;

/*	Function:	disp_arr
	Last Modified:	12-Sep-2024
	Purpose:	To display the array of integers passed as a parameter
	Parameters:	1. Array of integers
				2. Number of elements in the array
*/

template <typename T>
void disp_arr (T arr[], int n) {
	// write code here
	cout << endl;
	for(int i = 0; i<n; i++){
		cout << arr[i] << " ";
	}
	cout << endl;
}

                                                                                 
/*	Function:	insertion_sort
	Last Modified:	12-Sep-2024
	Purpose:	To sort the array of integers passed as a parameter
	Parameters:	1. Array of integers
				2. Number of elements in the array
*/
/*
void insertion_sort(int data[], int n) {
    // Write code to implement the given pseudocode
	int temp, j;
	for(int k = 1; k < n; k++){
		temp = data[k];
		j = k;
		while((j>0)&&(temp<data[j-1])){
			data[j] = data[j-1];
			j--;
		}
		data[j] = temp;
		//disp_arr(data, n);				only used to display steps of sort
	}
}
*/

template <typename T>
void insertion_sort(T data[], int n) {
    // Write code to implement the given pseudocode
	T temp;
	int	j;
	for(int k = 1; k < n; k++){
		temp = data[k];
		j = k;
		while((j>0)&&(temp<data[j-1])){
			data[j] = data[j-1];
			j--;
		}
		data[j] = temp;
		//disp_arr(data, n);				only used to display steps of sort
	}
}

int main() {
	int n = 5;
	int x[n] = {4, 22, 7, 16, 2};			// Initialize an array of 5 unsorted integers
	disp_arr(x, n);							// Display the array on a single line
	insertion_sort(x, n);					// Call the sort function
	disp_arr(x, n);
	
	
	string y[n] = {"Gravy", "Sauce", "Cheese", "Milk steak", "Water"};
	disp_arr(y, n);
	insertion_sort(y, n);
	disp_arr(y, n);
	return 0 ;
}