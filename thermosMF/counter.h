#ifndef COUNTER_H_
#define COUNTER_H_
#include <iostream>
/*	counter.h: obtained from Dr. Hussain's file on D2l	*/
class Counter {
private:
	int value{ 0 };    		// a simple integer instance variable
public:
	Counter() {};    		// Constructs a new Counter with value zero
	Counter(int initial) : value{ initial } {}    // Constructs a new Counter with given initial value.
	int get_value() const { return value; }    	// Returns the current value.
	void increment() { value++; }   		 	// Increments the value by one.
	void increment(int delta) { value += delta; }    // Increments the value by the specified delta.
	void reset() { value = 0; }    				// Resets the value to zero.
};

#endif /* COUNTER H */