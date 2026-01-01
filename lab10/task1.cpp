#include <iostream>
using namespace std;

// Node structure
struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

// Step 1: Inorder traversal to store sorted values in array
void inorderTraversal(Node* root, int arr[], int &index) {
    if (root == NULL) return;
    inorderTraversal(root->left, arr, index);
    arr[index++] = root->data;
    inorderTraversal(root->right, arr, index);
}

// Step 2: Fill tree nodes in level order using sorted array
void fillLevelOrder(Node* root, int arr[], int &index) {
    if (root == NULL) return;
    root->data = arr[index++];   // assign next smallest value
    fillLevelOrder(root->left, arr, index);
    fillLevelOrder(root->right, arr, index);
}

// Step 3: Print level order manually (using array as queue)
void printLevelOrder(Node* root) {
    if (root == NULL) return;

    // Manual queue using array
    Node* queue[100];   // assume max 100 nodes
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        Node* curr = queue[front++];
        cout << curr->data << " ";

        if (curr->left != NULL) queue[rear++] = curr->left;
        if (curr->right != NULL) queue[rear++] = curr->right;
    }
    cout << endl;
}

// Driver function
int main() {
    Node* root = new Node(4);
    root->left = new Node(2);
    root->right = new Node(6);
    root->left->left = new Node(1);
    root->left->right = new Node(3);
    root->right->left = new Node(5);
    root->right->right = new Node(7);
    printLevelOrder(root);

    // Step 1: Get inorder (sorted values)
    int arr[100];   // assume max 100 nodes
    int index = 0;
    inorderTraversal(root, arr, index);

    // Step 2: Fill nodes in level order
    int idx = 0;
    fillLevelOrder(root, arr, idx);

    // Step 3: Print level order of Min Heap
    cout << "Level Order Traversal of Min Heap: ";
    printLevelOrder(root);

    return 0;
}