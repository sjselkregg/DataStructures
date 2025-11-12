/*	File:			q.cpp
	By:				Dr. Hussain
	Last Modified:	31-Oct-2024
	Purpose:		To demonstrate use of C++ STL Queue
*/
#include <iostream>
#include <queue>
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
