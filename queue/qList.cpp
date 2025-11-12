/*	File:			qList.cpp
	By:				Dr. Hussain
	Last Modified:	31-Oct-2024
	Purpose:		To demonstrate implementation of Queue by adapting a list container type.
*/
#include <iostream>
#include <list>

using namespace std;

// Display the queue
void dispQ(queue<int> que)
{
    while (!que.empty()) {
        cout << que.front() << ' ' ;
        que.pop();
    }
    cout << endl ;
}

// A simplified version of the STL queue class                                                                  
template <typename T, typename Container=list<T>>
class queue {
  private:
    Container data;
  public:
    void push(const T& elem) { data.push_back(elem); }
    void pop() { data.pop_front(); }
    T& front() { return data.front(); }
    const T& front() const { return data.front(); }
    T& back() { return data.back(); }
    const T& back() const { return data.back(); }
    int size() const { return data.size(); }
    bool empty() const { return data.empty(); }
};
// Using STL queue methods (push, pop, size, front, back)
// Using STL queue methods (push, pop, size, front, back)
int main()
{
    queue<int> waitLine;
    waitLine.push(20);
    waitLine.push(15);
    waitLine.push(30);

    cout << "After pushing 20, 15, and then 30, the queue waitLine is : ";
    dispQ(waitLine);

    cout << "waitLine.size() : " << waitLine.size() << endl ;
    cout << "waitLine.front() : " << waitLine.front() << endl ;
    cout << "waitLine.back() : " << waitLine.back() << endl ;

    cout << "waitLine.pop() : " ;
    waitLine.pop() ;
    dispQ(waitLine) ;

    waitLine.push(18);

    cout << "After pushing 18, the queue waitLine is : ";
    dispQ(waitLine);

    return 0;
}
