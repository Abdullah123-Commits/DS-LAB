/*
    Write a recursive function that counts how many times a specific character appears in a given string.
*/

#include <iostream>
#include <cctype>
using namespace std;

int alphabetCounter(const string& input, char key, int index = 0) {
    if (index >= input.length()) return 0;

    char current = input[index];
    bool match = (current == key || current == toupper(key) || current == tolower(key));

    return (match ? 1 : 0) + alphabetCounter(input, key, index + 1);
}

int main() {
    // test 1
    string name = "aBDULLaH";
    char key = 'A';
    // test 2
    string name1 = "Sarim";
    char key1 = 'z';
    cout << "Output of test 1 :\t";
    cout << alphabetCounter(name, key) << endl;
    cout << endl;
    cout << "Output of test 2 :\t";
    cout << alphabetCounter(name1, key1) << endl;
    
    return 0;
}

