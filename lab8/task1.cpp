#include <iostream>
using namespace std;

class TreeNode {
    public:
        int value;
        TreeNode* left;
        TreeNode* right;
        // methods
        TreeNode(int val) {
            value = val;
            left = right = NULL;
        }
};

class BST {
    public:
        TreeNode* root;
        // methods
        BST(int val) {
            root = new TreeNode(val);
        }
        TreeNode* insert(TreeNode* root, int val) {
        // # inserts a new entry wrt BST rules recursively ; places it in correct place and return root
        // if there was no root of the tree so initiate a new one
        if (!root) {
            return new TreeNode(val);
        }
        if (val < root->value) {
            root->left = insert(root->left, val);
        }
        if (val > root->value) {
            root->right = insert(root->right, val);
        }
        return root;
    }
    void insert(int key) {
        // # acts as interface to user
        root = insert(root, key);
        return;
    }
    TreeNode* getAbsoluteRoot() {
        return this->root;
    }
    int getMax() {
        if (!root) return -1;
        TreeNode* temp = root;
        while(temp->right) {
            temp = temp->right;
        }
        return temp->value;
    }
};
void in_order_value_storage(TreeNode* root, int arr[]) {
    // # assumption : the arr should be initialized with zeros and size of arr should be MAX + 1 ; where max is the maximum element of the tree
    // left -> Node -> right
    if (!root) return;
    if (root->left) {
        in_order_value_storage(root->left, arr);
    }
    arr[root->value] += 1;
    if (root->right) {
        in_order_value_storage(root->right, arr);
    }
}

bool equalityCheck(int arr1[], int arr2[], int size1, int size2) {
    if (size1 != size2) return false; // both array must be tthe same size as they are frequency arrays and as they are representing same set of numbers ideally
    for (int i=0; i<size1; i++) {
        if (arr1[i]!=arr2[i]) return false;
    }
    return true;
}

int main() {
    BST tree(50);
    TreeNode* absRoot = tree.getAbsoluteRoot();
    tree.insert(40);
    tree.insert(60);
    tree.insert(35);
    tree.insert(64);
    tree.insert(55);
    tree.insert(45);
    // find max element of tree
    int maxOftree = tree.getMax();
    int arr1[maxOftree+1] = {0};
    int sizeOfArr1 = maxOftree+1;
    in_order_value_storage(absRoot, arr1);
    // another tree
    BST t1(50);
    TreeNode* absRoot1 = t1.getAbsoluteRoot();
    t1.insert(40);
    t1.insert(60);
    t1.insert(35);
    t1.insert(64);
    t1.insert(55);
    t1.insert(45);
    // t1.insert(70);
    // find max element of t1
    int maxOft1 = t1.getMax();
    int arr2[maxOft1+1] = {0};
    int sizeOfArr2 = maxOft1+1;
    in_order_value_storage(absRoot1, arr2);

    // final test
    if (equalityCheck(arr1, arr2, sizeOfArr1, sizeOfArr2)) {
        cout << "BST_1 AND BST_2 ARE CONTAINING THE SAME SET OF ELEMENTS!" << endl;
    } else {
        cout << "BST_1 AND BST_2 ARE "  << "NOT" << " CONTAINING THE SAME SET OF ELEMENTS!" << endl;
    }

    return 0;
}