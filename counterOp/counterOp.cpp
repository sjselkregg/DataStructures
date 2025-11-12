/*	File(s):		counterOp.cpp
	By:				Dr. Hussain
	Last Modified:	17-Sep-2024
	Purpose:		Demostrates operator overloading
*/	
#include <iostream>
using namespace std;

class Counter {
  private:
    int value{0};    		// a simple integer instance variable

  public:
    Counter() {};    		// Constructs a new Counter with value zero.
    Counter(int initial) : value{initial} {}    // Constructs a new Counter with given initial value.
    int get_value() const { return value; }    	// Returns the current value.
    void increment() { value++; }   		 	// Increments the value by one.
    void increment(int delta) { value += delta; }    // Increments the value by the specified delta.
    void reset() { value = 0; }    				// Resets the value to zero.
	bool operator == (Counter c1) {
		return value == c1.get_value();	//only worry about c1 because the first one is already given
	}									//we are using value in this class to use the left side
};

int main() {
    Counter c{7}, d{9} ;
	cout << "** Counter Values: " << endl ;
	cout << "Counter c: " << c.get_value() << endl ;
	cout << "Counter d: " << d.get_value() << endl ;
	if (c==d) cout << "Same Counters" << endl;
	else cout << "Different Counters" << endl;
	c.increment(2);
	cout << "** Counter Values: " << endl ;
	cout << "Counter c: " << c.get_value() << endl ;
	cout << "Counter d: " << d.get_value() << endl ;
	if (c==d) cout << "Same Counters" << endl;
	else cout << "Different Counters" << endl;
    return EXIT_SUCCESS;
}

