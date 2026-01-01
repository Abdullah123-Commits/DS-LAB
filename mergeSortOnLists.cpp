#include <iostream>
using namespace std;

// Definition for singly-linked list node
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

// Function to merge two sorted linked lists
Node* merge(Node* left, Node* right) {
    if (!left) return right;
    if (!right) return left;

    Node* result = nullptr;

    if (left->data <= right->data) {
        result = left;
        result->next = merge(left->next, right);
    } else {
        result = right;
        result->next = merge(left, right->next);
    }

    return result;
}

// Function to find the middle of the linked list
Node* getMiddle(Node* head) {
    if (!head) return head;

    Node* slow = head;
    Node* fast = head->next;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

// Main merge sort function for linked list
Node* mergeSort(Node* head) {
    if (!head || !head->next)
        return head;

    // Get the middle node
    Node* middle = getMiddle(head);
    Node* nextToMiddle = middle->next;

    // Split the list into two halves
    middle->next = nullptr;

    // Recursively sort both halves
    Node* left = mergeSort(head);
    Node* right = mergeSort(nextToMiddle);

    // Merge the sorted halves
    Node* sortedList = merge(left, right);

    return sortedList;
}

// Helper function to print the linked list
void printList(Node* head) {
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

// Helper function to push elements at the front
void push(Node*& head, int new_data) {
    Node* new_node = new Node(new_data);
    new_node->next = head;
    head = new_node;
}

// Driver code
int main() {
    Node* head = nullptr;

    // Creating an unsorted linked list
    push(head, 15);
    push(head, 10);
    push(head, 5);
    push(head, 20);
    push(head, 3);
    // push(head, 2);

    cout << "Unsorted Linked List:\n";
    printList(head);

    head = mergeSort(head);

    cout << "\nSorted Linked List:\n";
    printList(head);

    return 0;
}
