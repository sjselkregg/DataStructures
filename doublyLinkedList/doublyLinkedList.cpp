/*  File:                doublyLinkedList.cpp
    Imported From:       zyBook 6.3 code fragment
    Modified By:         Sam Selkregg
    Purpose:             Tests the functionality of the DoublyLinkedList class
*/
#include <iostream>
#include <string>

using namespace std; 

template <typename T>
class DoublyLinkedList {
  private:
    //---------------- nested Node class ----------------
    class Node {
      public:
        T elem;                                            // stored element
        Node* prev{nullptr};                               // pointer to previous node
        Node* next{nullptr};                               // pointer to next node

        Node() {}
        Node(const T& element, Node* prv, Node* nxt) : elem{element}, prev{prv}, next{nxt} {}
    };  //------------ end of nested Node class ------------

    // DoublyLinkedList instance variables
    int sz{0};                                             // number of actual user entries in list
    Node* header;                                          // sentinel node at beginning of list
    Node* trailer;                                         // sentinel node at end of list

    // utility to configure an empty list
    void create_sentinels() {
        header = new Node();
        trailer = new Node();
        header->next = trailer;
        trailer->prev = header;
    }

  public:
    DoublyLinkedList() { create_sentinels(); }             // Constructs an empty list

    // ---------- access functions ----------
    int size() const { return sz; }                        // Returns the number of elements stored
    bool empty() const { return sz == 0; }                 // Tests whether the list is empty.
    T& front() { return header->next->elem; }              // Live reference to the first element
    const T& front() const { return header->next->elem; }  // Const reference to the first element
    T& back() { return trailer->prev->elem; }              // Live reference to the last element
    const T& back() const { return trailer->prev->elem; }  // Const reference to the last element

  private:
    // ---------- private update functions ----------

    // Inserts new element immediately before the given node and returns pointer to the new node
    Node* insert_before(T elem, Node* successor) {
        Node* predecessor = successor->prev;
        Node* newest = new Node(elem, predecessor, successor);
        predecessor->next = newest;
        successor->prev = newest;
        sz++;
        return newest;
    }

    // Removes the given node from the list
    void erase(Node* node) {
        Node* predecessor = node->prev;
        Node* successor = node->next;
        delete node;
        predecessor->next = successor;                     // relink neighbors of removed node
        successor->prev = predecessor;
        sz--;
    }

  public:
    // ---------- public update functions ----------

    // Inserts element at the beginning of the list (between header and header->next)
    void push_front(const T& elem) { insert_before(elem, header->next); }

    // Inserts element at the end of the list (between trailer->prev and trailer)
    void push_back(const T& elem) { insert_before(elem, trailer); }

    // Removes the first element of the list
    void pop_front() { erase(header->next); }

    // Removes the last element of the list
    void pop_back() { erase(trailer->prev); }

    // Added by Sam Selkregg: Displays the list to the user.
    void dispList(){
        cout << endl;
        Node* current{header->next};
        while((current->next)!=trailer){
            cout << current->elem << " ";
            current = current->next;
        }
        cout << "EOL" << endl;
    }

};  //----------- end of DoublyLinkedList class -----------

void dispAction(string action, int elem=0);

int main() {

    DoublyLinkedList <int> gerard;

    gerard.push_front(10);
    dispAction("PF", 10);
    gerard.dispList();

    gerard.push_front(69);
    dispAction("PF", 69);
    gerard.dispList();
    
    gerard.push_back(420);
    dispAction("PB", 420);
    gerard.dispList();

    gerard.push_back(316);
    dispAction("PB", 316);
    gerard.dispList();

    gerard.pop_front();
    dispAction("POPF");
    gerard.dispList();

    gerard.pop_back();
    dispAction("POPB");
    gerard.dispList();

    return 0;
}


void dispAction(string action, int elem){
	if (action == "PF") {
        cout << endl << "Inserting " << elem;
        cout << " at the front of the list ..." << endl;
    }else if (action == "PB") {
        cout << endl << "Inserting " << elem << " at the back of the list ..." << endl;
    }else if (action == "POPF") {
        cout << endl << "Removing element from front of the list ..." << endl;
    }else if(action == "POPB") {
        cout << endl << "Removing element from the back of the list ... " << endl;
    }
}