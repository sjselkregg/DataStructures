#include <list>
#include <vector>
#include <iostream>
#include <random>

using namespace std;

template <typename T>
bool compareFunc(T x, T y){
    return x < y;
}

template <typename T>
void print_list(const list<T>& S){
    for (const T& num : S) {
        cout << num << " ";
    }
    cout << endl;
}

// Sorts the contents of vector S using the given comparator to define the element ordering
template <typename T, typename Compare>
void quick_sort(list<T>& S, Compare comp) {
    int n(S.size());
    if (n < 2) return;                                   // list is trivially sorted

    // divide
    T pivot = S.back();
    list<T> L,E,G;                                       // three empty lists
    for (T element : S) {
        if (comp(element, pivot))                        // element strictly less than pivot
            L.push_back(element);
        else if (comp(pivot, element))                   // element strictly greater than pivot
            G.push_back(element);
        else                                             // element is equal to pivot
            E.push_back(element);
    }

    //print the lists
    cout << "Left List: ";
    print_list(L);
    cout << "Equal List: ";
    print_list(E);
    cout << "Greater List: ";
    print_list(G);
    cout << endl << endl;

    // conquer
    quick_sort(L, comp);
    quick_sort(G, comp);

    // concatenate results back into S
    S.clear();
    for (T elem : L)
        S.push_back(elem);
    for (T elem : E)
        S.push_back(elem);
    for (T elem : G)
        S.push_back(elem);
}


int main() {

    random_device rd;
    default_random_engine generator(rd());
    uniform_int_distribution<int> distribution(1,1000);

    list<int> larry;
    for(int i = 0; i<12; i++){
        int rand = distribution(generator);
        larry.push_back(rand);
    }

    quick_sort(larry, compareFunc<int>);

    cout << endl;
    cout << "Final List: ";
    for (int num : larry) {
        cout << num << " ";
    }
    cout << endl;


    return 0;
}