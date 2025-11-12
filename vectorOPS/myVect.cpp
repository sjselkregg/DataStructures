/*
File:			myV.cpp
By:				Dr. Hussain
Adapted From:	zyBook - Chapter 5
Last Modified:	18-Sep-2024
Static sized array; a simplified version of std::vect
Simplifications:
	1. Fixed capacity (10 elements) always greater than size
	2. Static array to represent the vector
	3. Important functions to write: push_back(), pop_back(), operator[]
*/
#include <iostream>
using namespace std ;	// not given in the text

template <typename T>
class Vector {
  private:
    int cap = 0;             // capacity of the array (0 because its dynamic)
    int sz = 0;               // number of actual entries
    T *data;      		  // Declare a data pointer
 
  public:
    Vector() {}											// Constructs an empty vector
    int capacity() 	{ return cap; }						// Returns current capacity of the array
    int size() 		{ return sz; }					    // Returns the number of elements stored
    T& operator[](int i) { return data[i]; }   		    // Returns reference to the element at index i; 
														// behavior is undefined if i is out of bounds

    void push_back(const T& elem) {	//should put an element where size is pointing to
           if (sz==cap){ 
				reserve(max(1,2*cap));
		   }
		   data[sz++] = elem; 		// Insert an element at the end of the vector and increment sz after the statement
		
    }
    
    void pop_back() {
			sz--; 					// Remove an element from the end of the vector
	}
	
	void reserve (int memory) {
	T* temp = new T [memory];
	//copy data to temp in for loop
	for(int k = 0; k<sz; k++){
		temp[k] = data[k];
	}
	//delete old data (delete[] data;)
	delete[] data;
	// change pointers		data = temp;
	data = temp;
	cap = memory;
	}
	
	void insert(const T& elem, int position) {			//inserts an element at a specific position
		if (sz==cap){ 									//determine if the array needs to increase capacity
				reserve(max(1,2*cap));
		   }
		   
		for(int k = sz; k>position-1; k--){
			data[k] = data[k-1];
		}
		data[position-1] = elem;
		sz++;
	}
	
	void erase(int position) {							//removes an element at a specific position
		for(int k = (position-1); k<sz; k++){
			data[k] = data[k+1];
		}
		sz--;
	}
};

template <typename T>
void disp_vector (T& v) {
	cout << "Vector size: " << v.size() << " and capacity: " << v.capacity() << ". Data: " ;
	for (int i=0 ; i<v.size(); i++) cout << v[i] << " " ;
	cout << endl ;
}
	
int main () {
	Vector<int> v;
	disp_vector (v) ; 	v.push_back(5) ;
	disp_vector (v) ;	v.push_back(3) ;
	disp_vector (v) ;	v.push_back(15) ;
	disp_vector (v) ;	v.push_back(31) ;
	disp_vector (v) ;	v.push_back(22) ;
	disp_vector (v) ;	v.push_back(18) ;
	disp_vector (v) ;	v.pop_back() ;
	disp_vector (v) ;	v.pop_back() ;
	disp_vector (v) ;	v.pop_back() ;
	disp_vector (v) ;
	v.erase(2);
	disp_vector(v);
	v.insert(3, 2);
	disp_vector(v);
	return 0 ;
}


/*
void reserve (int memory) {
	T* temp = new T [memory];
	//copy data to temp in for loop
	//delete old data (delete[] data;)
	// change pointers		data = temp;
	cap = memory;
}

if(sz == cap)&&
		reserve(max(1,2*cap));
		
		
delete[] data;
	
*/