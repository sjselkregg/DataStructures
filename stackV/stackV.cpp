/*	File:	stackV.cpp
	By:
	Last Modified:	29-Oct-2024
	Implement a stack class that adapts a Vector class as a container type, and
	demonstarte its working
*/

// include necessary header files here

// Copy here the Code Fragment 5.5.1 for Vector class
// You may omit the member functions that are not needed for stack implementation
// dynamically sized array; a simplified version of std::vector
template <typename T>
class Vector {
  private:
    int cap{0};                            // capacity of the array
    int sz{0};                             // number of actual entries
    T* data{nullptr};                      // pointer to array of elements

  public:
    // Constructs an empty vector
    Vector() {}

    // Returns the current capacity of the underlying array
    int capacity() const { return cap; }

    // Returns the number of elements stored
    int size() const { return sz; }

    // Tests whether the vector is empty.
    bool empty() const { return sz == 0; }

    // Returns const reference to the element at index i; behavior is undefined if i is out of bounds
    const T& operator[](int i) const { return data[i]; }

    // Returns reference to the element at index i; behavior is undefined if i is out of bounds
    T& operator[](int i) { return data[i]; }

    // Returns const reference to the element at index i; raises out_of_range exception with invalid index
    const T& at(int i) const {
        if (i < 0 || i >= sz) throw out_of_range("Invalid index");
        return data[i];
    }

    // Returns reference to the element at index i; raises out_of_range exception with invalid index
    T& at(int i) {
        if (i < 0 || i >= sz) throw out_of_range("Invalid index");
        return data[i];
    }

    // Returns a const reference to the first element; behavior is undefined if vector is empty
    const T& front() const { return data[0]; }

    // Returns a live reference to the first element; behavior is undefined if vector is empty
    T& front() { return data[0]; }

    // Returns a const reference to the last element. behavior is undefined if vector is empty
    const T& back() const { return data[sz - 1]; }

    // Returns a live reference to the last element; behavior is undefined if vector is empty
    T& back() { return data[sz - 1]; }

    // Inserts an element at end of the vector
    void push_back(const T& elem) {
        if (sz == cap) reserve(max(1, 2 * cap));       // double array size
        data[sz++] = elem;
    }

    // Removes an element from the end of the vector
    void pop_back() { sz--; }

    // Inserts an element at index i; behavior is undefined if i is out of bounds
    void insert(int i, const T& elem) {
        if (sz == cap) reserve(max(1, 2 * cap));       // double array size
        for (int k = sz - 1; k >= i; k--)              // shift subsequent elements upward
            data[k + 1] = move(data[k]);
        data[i] = elem;
        sz++;                                          // there is one more element
    }

    // Removes element at index i; behavior is undefined if i is out of bounds
    void erase(int i) {
        for (int k = i + 1; k < sz; k++)               // shift subsequent elements down
            data[k - 1] = move(data[k]);
        sz--;                                          // there is one less element
    }

    // Requests that the vector capacity be at least as large as the indicated capacity
    void reserve(int minimum) {
        if (cap < minimum) {
            T* temp{new T[minimum]};
            for (int k = 0; k < sz; k++)
                temp[k] = move(data[k]);
            delete[] data;                             // delete old array (if any)
            data = move(temp);                         // begin using new array
            cap = minimum;                             // new capacity
        }
    }

    // support for iterators and rule-of-five in later sections
};

// Copy here the Code Fragment 7.1.2 for stack class implementation that adapts a Vector class as a container type
template <typename T, typename Container = vector<T>>
class stack {
  private:
    Container data;            // use a Container instance for storage
  public:
    void push(const T& elem) { data.push_back(elem); }
    void pop() { data.pop_back(); }
    T& top() { return data.back(); }
    const T& top() const { return data.back(); }
    int size() const { return data.size(); }
    bool empty() const { return data.empty(); }
};

// Function to display the stack's size and top element
template <typename T>
void dispStack(const Stack<T>& s) {
    cout << s.size() << " elements on the stack. ";
    if (!s.empty()) {
        cout << "The one at the top is: " << s.top() << endl;
    } else {
        cout << "The stack is empty." << endl;
    }
}

// Function to display the action being performed
template <typename T>
void dispAction(const string& action, const T& elem) {
    cout << action << " " << elem << " on the stack ..." << endl;
}
// Write a dispAction function that displays the action being performed (1st parameter) and 
// the element (2nd parameter) putemplate <typename T, typename Container=Vector<T>>


int main() {
// Instantiate a stack S
Stack<int> S;
// Push the following elements one by one: 10, 16, 4, 12


    int elements[] = {10, 16, 4, 12};
    for (int elem : elements) {
        dispAction("Pushing", elem);
        S.push(elem);
        dispStack(S);
    }

    // Pop elements from the stack twice
    for (int i = 0; i < 2; i++) {
        dispAction("Popping from", S.top());
        S.pop();
        dispStack(S);
    }

	return 0 ;
}