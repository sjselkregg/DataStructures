#include <iostream>


using namespace std;

void dispAction(string action, int elem=0);

template <typename T>
class CircularlyLinkedList {
  private:
    // supply the node class
    //---------------- nested Node class ----------------
    class Node {
      public:
        T elem;                                   // stored element
        Node* next;                               // pointer to next node

        Node(const T& element, Node* nxt = nullptr) : elem{element}, next{nxt} {}
    };  //------------ end of nested Node class ------------
    // instance variables of the CircularlyLinkedList
    int sz{0};                                           // number of entries in the list
    Node* tail{nullptr};                                 // the node storing last element of the list

  public:
    CircularlyLinkedList() {}                            // Constructs an empty list

    // ---------- access functions ----------
    int size() const { return sz; }                      // Returns the number of elements stored
    bool empty() const { return sz == 0; }               // Tests whether the list is empty.
    T& front() { return tail->next->elem; }              // Live reference to first element
    const T& front() const { return tail->next->elem; }  // Const reference to first element
    T& back() { return tail->elem; }                     // Live reference to last element
    const T& back() const { return tail->elem; }         // Const reference to last element

    // ---------- update functions ----------

    // Inserts element at the beginning of the list
    void push_front(const T& elem) {
        if (sz == 0) {
            tail = new Node(elem);
            tail->next = tail;                           // link to itself circularly
        } else {
            tail->next = new Node(elem, tail->next);     // splice new node after the tail
        }
        sz++;
    }

    // Inserts element at the end of the list
    void push_back(const T& elem) {
        push_front(elem);                                // start by inserting at front of list
        tail = tail->next;                               // then rotate newest node to be tail
    }

    // Removes the first element of the list
    void pop_front() {
        Node* head = tail->next;
        if (head == tail)
            tail = nullptr;                              // must be the only node left
        else
            tail->next = head->next;
        delete head;
        sz--;
    }

    // Rotates the first element to the back of the list
    void rotate() {
        if (tail != nullptr)                             // if empty, do nothing
            tail = tail->next;                           // otherwise, the old head becomes the new tail
    }
	
	void dispList(){
		Node* current{tail->next};  // start from the head (tail->next)

        // Traverse the list and print elements
        do {
            cout << current->elem << " ";
            current = current->next;
        } while (current != tail->next);  // stop when we reach the head again (circular condition)

        cout << "EOL" << endl;
	}
};



int main(){
	
	
	CircularlyLinkedList <int> gravy;
	
	dispAction("PF", 20);
	gravy.push_front(20);
	gravy.dispList();
	
	dispAction("PF", 10);
	gravy.push_front(10);
	gravy.dispList();
	
	dispAction("PB", 16);
	gravy.push_back(16);
	gravy.dispList();
	
	dispAction("PB", 40);
	gravy.push_back(40);
	gravy.dispList();
	
	
	dispAction("PB", 30);
	gravy.push_back(30);
	gravy.dispList();

    dispAction("ROT");
    gravy.rotate();
    gravy.dispList();
	
	dispAction("POP");
	gravy.pop_front();
	gravy.dispList();
	
	dispAction("POP");
	gravy.pop_front();
	gravy.dispList();
	
	
	return 0;
}


void dispAction(string action, int elem){
	if (action == "PF") {
        cout << endl << "Inserting " << elem;
        cout << " at the front of the list ..." << endl;
    } 
    else if (action == "PB") {
        cout << endl << "Inserting " << elem << " at the back of the list ..." << endl;
    } 
    else if (action == "POP") {
        cout << endl << "Removing element from front of the list ..." << endl;
    }else if(action == "ROT") {
        cout << endl << "ROTATING LIST! ... " << endl;
    }
}