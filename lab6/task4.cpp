#include <iostream>
#include <string>
using namespace std;

void backtrack(string &str, int start, int end) {
    if (start == end) {
        cout << str << endl;
        return;
    }

    for (int i = start; i <= end; ++i) {
        swap(str[start], str[i]);              // Choose
        backtrack(str, start + 1, end);        // Explore
        swap(str[start], str[i]);              // Un-choose (backtrack)
    }
}

int main() {
    string input;
    cout << "Enter a string: ";
    cin >> input;

    cout << "Permutations:\n";
    backtrack(input, 0, input.length() - 1);

    return 0;
}

