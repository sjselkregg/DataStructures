#include <iostream>
#include <vector>

using namespace std;

void printVec(vector <int> v);

int main(){
	
	vector <int> v;
	v.assign(5,0);
	cout << endl;
	printVec(v);
	cout << endl << "Size: " << v.size() << endl;
	cout << "Capacity: " << v.capacity() << endl;
	
	v.push_back(20);
	cout << "Add 20..." << endl;
	printVec(v);
	
	v.push_back(10);
	cout << "Add 10..." << endl;
	printVec(v);
	
	v.push_back(30);
	cout << "Add 30..." << endl;
	printVec(v);
	
	v.push_back(15);
	cout << "Add 15..." << endl;
	printVec(v);
	
	cout << endl << "Displaying vector, size & capacity..." << endl;
	cout << "Size: " << v.size() <<endl;
	cout << "Capacity: " << v.capacity() << endl;
	
	
	cout << "Remove the last element from the vector: " << endl;
	v.pop_back();
	printVec(v);
	
	cout << "Remove the first element from the vector: " << endl;
	v.erase(v.begin());
	printVec(v);
	
	cout << "Remove the 6th element from the vector: " << endl;
	v.erase(v.begin()+5);
	printVec(v);
	
	cout << "Insert 12 at the beginning of the vector: " << endl;
	v.insert(v.begin(),12);
	printVec(v);
	
	cout << endl << "Displaying vector, size & capacity..." << endl;
	cout << "Size: " << v.size() <<endl;
	cout << "Capacity: " << v.capacity() << endl;
	
	return 0;
}

void printVec(vector <int> v){
	for(int i=0; i<v.size(); i++){
		cout << v[i] << " ";
	}
	cout << endl;
}