#include <iostream>
#include <string.h>
using namespace std;

void dispAction(string action, int elem=0);

template <typename T>
class SinglyLinkedList {
  private:
    //---------------- nested Node class ----------------
    class Node {
      public:
        T elem;                                   // stored element
        Node* next;                               // pointer to next node

        Node(const T& element, Node* nxt = nullptr) : elem{element}, next{nxt} {}
    };  //------------ end of nested Node class ------------

    // SinglyLinkedList instance variables
    int sz{0};                                    // number of entries in the list
    Node* head{nullptr};                          // raw pointer to first node of list
    Node* tail{nullptr};                          // raw pointer to last node of list

  public:
    SinglyLinkedList() {}                         // Constructs an empty list

    // ---------- Accessor functions ----------
    int size() const { return sz; }               // Returns the number of elements stored
    bool empty() const { return sz == 0; }        // Tests whether the list is empty
    T& front() { return head->elem; }             // Live reference to first element
    const T& front() const { return head->elem; } // Const reference to first element
    T& back() { return tail->elem; }              // Live reference to last element
    const T& back() const { return tail->elem; }  // Const reference to last element

    // ---------- Update functions ----------

    // Inserts element at the beginning of the list
    void push_front(const T& elem) {
        head = new Node(elem, head);              // new head uses old head (possibly null) as next
        if (sz == 0)
            tail = head;                          // special case: newest node is also the tail
        sz++;
    }

    // Inserts element at the end of the list
    void push_back(const T& elem) {
        Node* newest{new Node(elem)};
        if (sz == 0)
            head = newest;                        // newest node becomes head
        else
            tail->next = newest;                  // new node follows old tail
        tail = newest;                            // in either case, newest node becomes the tail
        sz++;
    }

    // Removes the first element of the list; behavior is undefined if list is empty
    void pop_front() {
        Node* old{head};
        head = head->next;
        delete old;
        sz--;
        if (sz == 0)
            tail = nullptr;                       // special case as list is now empty
    }
	
	//display list functions
	void dispList(){
		Node* current{head};
		while(current!=nullptr){
			cout << current->elem << " ";
			current = current->next;
		}
		cout << "EOL";
		cout << endl;
		
	}
};


int main(){
	
	SinglyLinkedList <int> gravy;
	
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
    }
}