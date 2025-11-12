#include <iostream>

using namespace std;

void dispAction(string a, int b=0);

template <typename T>
class stack{

    private:
        T arr[20];  //holds stack
        int t;      //top pointer
    public:
        stack() {t = -1;}   //initialize empty stack
        T top(){  
            return arr[t];      //return element at the top
        }

        void push(T elem){
            arr[t+1] = elem;    //add an element above the top
            t++;                //set the new top
        }

        void pop(){
            t--;                //set the new top, other data is non accessible anymore
        }

        bool empty(){       //check if the stack is empty
            if(t==-1){      //empty if t=-1
                return true;
            }else{
                return false;
            }
        }

        void dispStack(){
            int temp = t;
            cout << endl;
            do{
                cout << arr[t] << endl;
                t--;
            }while(t>-1);
            t = temp;
            cout << endl;
        }

};


int main(){
    stack<int> gravy;
    int x = 69;
    dispAction("PUSH", x);  gravy.push(x); gravy.dispStack();
    x=7;
    dispAction("PUSH", x);  gravy.push(x); gravy.dispStack();
    x=12;
    dispAction("PUSH", x);  gravy.push(x); gravy.dispStack();
    x=33;
    dispAction("PUSH", x);  gravy.push(x); gravy.dispStack();
    x=420;
    dispAction("PUSH", x);  gravy.push(x); gravy.dispStack();

    dispAction("POP");      gravy.pop();   gravy.dispStack();
    dispAction("POP");      gravy.pop();   gravy.dispStack();
    dispAction("POP");      gravy.pop();   gravy.dispStack();
    dispAction("POP");      gravy.pop();   gravy.dispStack();

    return 0;
}


void dispAction(string a, int b){
    if(a=="PUSH"){
        cout << "Pushing " << b << " onto the stack ...";
    }else if(a=="POP"){
        cout << "Removing an element from the stack ...";
    }
}