#include <iostream>
using namespace std;

class Stack {
private:
    char *arr;
    int top;
    int capacity;

public:
    Stack(int size) {
        capacity = size;
        arr = new char[capacity];
        top = -1;
    }

    ~Stack() {
        delete[] arr;
    }

    void push(char x) {
        if (top == capacity - 1) {
            cout << "Stack overflow\n";
            return;
        }
        arr[++top] = x;
    }

    char pop() {
        if (top == -1) {
            return '\0';
        }
        return arr[top--];
    }

    char peek() {
        if (top == -1) {
            return '\0';
        }
        return arr[top];
    }

    bool isEmpty() {
        return top == -1;
    }
};

bool isMatchingPair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

bool checkParenthesis(string input) {
    Stack stack(input.length());

    for (char ch : input) {
        // Push opening brackets
        if (ch == '(' || ch == '[' || ch == '{') {
            stack.push(ch);
        }
        // Process closing brackets
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (stack.isEmpty()) {
                return false; // No matching opening bracket
            }
            char top = stack.pop();
            if (!isMatchingPair(top, ch)) {
                return false; // Mismatch found
            }
        }
        // Ignore non-bracket characters (optional)
    }

    return stack.isEmpty(); // Should be empty if balanced
}

int main() {
    string input;
    cout << "Enter any string to check for valid/invalid parentheses: ";
    cin >> input;

    if (checkParenthesis(input)) {
        cout << "The entered string is valid!" << endl;
    } else {
        cout << "The entered string is Invalid!" << endl;
    }
    return 0;
}
