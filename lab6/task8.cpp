#include <iostream>
using namespace std;

struct Node {
    string symbol;
    Node* next;
   
    Node(string name) : symbol(name), next(nullptr) {}
};

// Alternative recursive approach
void insertSortedRecursive(Node*& current, string newSymbol) {
    // Base case 1: empty list or end of list
    if (current == nullptr) {
        current = new Node(newSymbol);
        return;
    }
   
    // Base case 2: insert before current node
    if (newSymbol < current->symbol) {
        Node* newNode = new Node(newSymbol);
        newNode->next = current;
        current = newNode;
        return;
    }
   
    // Recursive case: continue searching
    insertSortedRecursive(current->next, newSymbol);
}

// Wrapper function
void insertSymbol(Node*& head, string symbol) {
    insertSortedRecursive(head, symbol);
}

void printList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        cout << current->symbol << " -> ";
        current = current->next;
    }
    cout << "NULL" << endl;
}

void deleteList(Node* head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* symbolTable = nullptr;
   
    // Simulating compiler declaring variables
    string variables[] = {"z", "a", "m", "b", "x"};
   
    for (string var : variables) {
        cout << "Declaring variable: " << var << endl;
        insertSymbol(symbolTable, var);
        cout << "Current symbol table: ";
        printList(symbolTable);
        cout << endl;
    }
   
    deleteList(symbolTable);
    return 0;
}
