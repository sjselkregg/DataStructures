#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

void reverseWords(ifstream &x);

int main() {
    ifstream x("dataForMe.txt");
    if (!x.is_open()) {
        cerr << "Error opening file!" << endl;
        return 1;
    }
    reverseWords(x);
    x.close();

    return 0;
}

void reverseWords(ifstream &x) {
    vector<string> words;
    string token;

    // Read all the words from the file
    while (x >> token) {
        words.push_back(token); // Add each word to the vector
    }

    // Print words in reverse order
    for (int i = words.size() - 1; i >= 0; i--) {
        cout << words[i] << " ";
    }
    cout << endl; // Print a newline at the end
}
