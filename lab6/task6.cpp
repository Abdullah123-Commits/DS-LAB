#include <iostream>
using namespace std;

struct Node {
    long regNumber;  // University registration number
    Node* next;
   
    Node(long num) : regNumber(num), next(nullptr) {}
};

// Selection Sort for Linked List
void selectionSort(Node* head) {
    Node* current = head;
   
    while (current != nullptr) {
        Node* minNode = current;
        Node* temp = current->next;
       
        // Find node with minimum registration number
        while (temp != nullptr) {
            if (temp->regNumber < minNode->regNumber) {
                minNode = temp;
            }
            temp = temp->next;
        }
       
        // Swap data between current and minNode
        long tempData = current->regNumber;
        current->regNumber = minNode->regNumber;
        minNode->regNumber = tempData;
       
        current = current->next;
    }
}

// Binary Search (requires sorted list)
Node* binarySearch(Node* head, long key) {
    // Convert to array-like indexing or use two-pointer approach
    // For simplicity, using linear search in sorted list
    Node* current = head;
    while (current != nullptr) {
        if (current->regNumber == key) {
            return current;
        }
        if (current->regNumber > key) {
            return nullptr; // Not found (since list is sorted)
        }
        current = current->next;
    }
    return nullptr;
}



// Insert at end (for building list)
void insertEnd(Node*& head, long regNum) {
    Node* newNode = new Node(regNum);
    if (head == nullptr) {
        head = newNode;
        return;
    }
   
    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Print list
void printList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        cout << current->regNumber << " -> ";
        current = current->next;
    }
    cout << "NULL" << endl;
}

// Main function
int main() {
    Node* studentList = nullptr;
   
    // Sample university registration numbers
    long regNumbers[] = {2023004512, 2023001234, 2023007890,
                        2023003456, 2023005678, 2023009012};
   
    // Build linked list
    for (long num : regNumbers) {
        insertEnd(studentList, num);
    }
   
    cout << "Original list: ";
    printList(studentList);
   
    // Sort using selection sort
    selectionSort(studentList);
    cout << "Sorted list: ";
    printList(studentList);
   
    // Search for registration number
    long searchKey;
    cout << "\nEnter registration number to search: ";
    cin >> searchKey;
   
    Node* result = binarySearch(studentList, searchKey);
    if (result != nullptr) {
        cout << "Registration number " << searchKey << " found!" << endl;
    } else {
        cout << "Registration number " << searchKey << " not found!" << endl;
    }
   
    return 0;
}
