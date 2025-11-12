#include<iostream>
#include<stack>

using namespace std;

void dispStack(stack<int> &x);
void dispAction(string a, int b=0);

int main(){
    int elem;
    stack <int> guy;
    elem = 20;
    dispAction("PUSH", elem);   guy.push(elem); dispStack(guy);

    elem = 16;
    dispAction("PUSH", elem);   guy.push(elem); dispStack(guy);

    elem = 24;
    dispAction("PUSH", elem);   guy.push(elem); dispStack(guy);

    elem = 15;
    dispAction("PUSH", elem);   guy.push(elem); dispStack(guy);

    dispAction("POP", elem);    guy.pop();      dispStack(guy);

    dispAction("POP", elem);    guy.pop();      dispStack(guy);

    dispAction("POP", elem);    guy.pop();      dispStack(guy);

    return 0;

}


void dispAction(string a, int b){
    if(a=="PUSH"){
        cout << "Pushing " << b << " onto the stack ...";
    }else if(a=="POP"){
        cout << "Removing an element from the stack ...";
    }
}

void dispStack(stack<int>& x){
    cout << endl;
    cout << x.size() << " elements in the stack. The element at the top is " << x.top() << endl;
    cout << endl;

}