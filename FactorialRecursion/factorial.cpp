/*  File(s):	    factorial.cpp
	By:				Sam Selkregg
	Last Modified:	24-Sept-2024
	Purpose:		Demonstrates recursion for computing factorials
*/

#include <iostream>

using namespace std;

long factorial(int n) {
    if (n < 0)
        throw invalid_argument("n must be nonnegative");
    else if (n == 0)
        return 1;                                 // base case                                                                                                 
    else
		cout << n << "! = " << n << " * factorial(" << (n-1) << ")" << endl;
        return n * factorial(n-1);                // recursive case                                                                                            
}

int main() {

	int x;
	do{
		cout << endl << "Enter a number: ";
		cin >> x;
		if(x>0){
			cout << endl << endl;
			long ans = factorial(x);
			cout << x << " factorial is: " << ans << endl;
		}
	}while(x>0);
	
	return 0;
}