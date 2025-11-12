/*	File(s):		binaryClass.cpp
	Source:			Code Fragment 4.1.3 in the zyBook
	Last Modified:	26-Sep-2024
	Purpose:		Demonstrates Binary Search using recursion
*/	
#include <iostream>

using namespace std;

// Returns true if the target value is found in the indicated portion of the data array.
// This search only considers the array portion from data[low] to data[high] inclusive.
bool binary_search(int data[], int target, int low, int high) {
	cout <<"binary_search called ... key = " << target << ", low = " << low << ", high = " << high;
    if (low > high)
        return false;                                             // interval empty; no match                                                                  
    else {
        int mid{(low + high) / 2};
		cout << ", mid = " << mid << ", and data[mid] = " << data[mid] << endl;
        if (target == data[mid])
            return true;                                          // found a match                                                                             
        else if (target < data[mid])
            return binary_search(data, target, low, mid - 1);     // recur left of the middle                                                                  
        else
            return binary_search(data, target, mid + 1, high);    // recur right of the middle                                                                 
    }
}


int main(){
	int data[16] = {2, 4, 5, 7, 8, 9, 12, 14, 17, 19, 22, 25, 27, 28, 33, 37};
	cout << "The data is: ";
	
	int nElem = sizeof(data)/sizeof(int);		//gets the size of data and converts to integer values
	
	for(int i = 0; i<nElem; i++){
		cout << data[i] << " ";
	}
	
	int key;
	
	do{
		cout << "\nWhat integer would you like to search for? <1-40> <0 to exit> ";
		cin >> key;
		
		if(key==0)
			continue;
		
		bool flag = binary_search(data, key, 0, 15);
		
		if(flag == true){
			cout << "\nThe key " << key << " was found in the data." << endl;
		}else{
			cout << "\nThe key " << key << " was not found in the data." << endl;
		}
	}while(key!=0);
	
	return 0;
}
