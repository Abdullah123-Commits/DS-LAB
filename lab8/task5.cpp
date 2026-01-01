#include <iostream>
#include <climits>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

class BinarySearchTree {
private:
    Node* root;

    Node* insertRec(Node* node, int val) {
        if (node == nullptr)
            return new Node(val);
        if (val < node->data)
            node->left = insertRec(node->left, val);
        else if (val > node->data)
            node->right = insertRec(node->right, val);
        return node;
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    void insert(int val) {
        root = insertRec(root, val);
    }

    Node* getRoot() { return root; }
};


/// ---------------------------------------------------------------
/// Helper #1: Global Partial BST Checker
/// ---------------------------------------------------------------
/// Checks all nodes relative to the absolute root value.
/// All nodes in left subtree < absolute root.
/// All nodes in right subtree > absolute root.
/// ---------------------------------------------------------------
bool globalPartialBSTCheckerHelper(Node* node, int absRootVal, bool isLeftSide) {
    if (node == nullptr) return true;

    // Global rule check
    if (isLeftSide && node->data > absRootVal) return false;
    if (!isLeftSide && node->data < absRootVal) return false;

    // Recurse left and right
    return globalPartialBSTCheckerHelper(node->left, absRootVal, isLeftSide) && globalPartialBSTCheckerHelper(node->right, absRootVal, isLeftSide);
}

/// ---------------------------------------------------------------
/// Helper #2: Local Parent–Child Relationship Checker
/// ---------------------------------------------------------------
/// Ensures each node’s immediate left and right child obeys BST rule.
/// ---------------------------------------------------------------
bool localParentChildCheckerHelper(BinarySearchTree& tree, Node* root) {
    if (root == NULL) return true;

    if ((root->left != NULL) && (root->left->data > root->data)) return false;
    if ((root->right != NULL) && (root->right->data < root->data)) return false;

    // check both subtrees fully
    return localParentChildCheckerHelper(tree, root->left) && localParentChildCheckerHelper(tree, root->right);
}


/// ---------------------------------------------------------------
/// Main Checker: Combines both helpers
/// ---------------------------------------------------------------
bool BSTCheckerMain(BinarySearchTree& tree) {
    Node* root = tree.getRoot();
    if (root == nullptr) return true;  // empty tree is BST

    bool leftOK  = globalPartialBSTCheckerHelper(root->left,  root->data, true);
    bool rightOK = globalPartialBSTCheckerHelper(root->right, root->data, false);
    bool localOK = localParentChildCheckerHelper(tree, root);

    return (leftOK && rightOK && localOK);
}



// TESTING PHASE
// Tree Class - Same structure as BST but different insertion
class Tree {
private:
    Node* root;

public:
    Tree() {
        root = nullptr;
    }

    // Simple insertion without BST rules
    void insert(int val) {
        if (root == nullptr) {
            root = new Node(val);
            return;
        }
        // Simple level-order like insertion
        if (root->left == nullptr) {
            root->left = new Node(val);
        } else if (root->right == nullptr) {
            root->right = new Node(val);
        } else if (root->left->left == nullptr) {
            root->left->left = new Node(val);
        } else {
            root->left->right = new Node(val);
        }
    }

    // Method to manually build specific test trees
    /*
                10
        5               15
            12
    
    
    
    
    */
    void buildTestTree1() {
        root = new Node(10);
        root->left = new Node(5);
        root->right = new Node(15);
        root->left->right = new Node(12); // 12 > 10 but in left subtree
    }

    void buildTestTree2() {
        root = new Node(20);
        root->left = new Node(15);
        root->right = new Node(25);
        root->left->left = new Node(10);
        root->left->right = new Node(18);
        root->left->left->right = new Node(22); // 22 > 20 but in left subtree
    }

    Node* getRoot() { return root; }
};


bool localParentChildCheckerHelpers(Tree& tree, Node* root) {
    if (root == NULL) return true;

    if ((root->left != NULL) && (root->left->data > root->data)) return false;
    if ((root->right != NULL) && (root->right->data < root->data)) return false;

    // check both subtrees fully
    return localParentChildCheckerHelpers(tree, root->left) && localParentChildCheckerHelpers(tree, root->right);
}

bool BSTCheckerMains(Tree& tree) {
    Node* root = tree.getRoot();
    if (root == nullptr) return true;  // empty tree is BST

    bool leftOK  = globalPartialBSTCheckerHelper(root->left,  root->data, true);
    bool rightOK = globalPartialBSTCheckerHelper(root->right, root->data, false);
    bool localOK = localParentChildCheckerHelpers(tree, root);

    return (leftOK && rightOK && localOK);
}


// END OF TESTING PHASE

int main() {
    BinarySearchTree bst;
    bst.insert(20);
    bst.insert(10);
    bst.insert(30);
    bst.insert(5);
    bst.insert(15);
    bst.insert(3);
    bst.insert(7);
    if (BSTCheckerMain(bst)) {
        cout << "Tree is BST"<<endl;
    } else {
        cout << "Tree is not a BST"<<endl;
    }
    Tree non_binarySearch;
    non_binarySearch.buildTestTree1();
    if (BSTCheckerMains(non_binarySearch)) {
        cout << "deep seek tree 1 is BST"<<endl;
    } else {
        cout << "deep seek tree 1 is not BST"<<endl;
    }

    Tree non_binarySearch2;
    non_binarySearch2.buildTestTree2();
    if (BSTCheckerMains(non_binarySearch2)) {
        cout << "deep seek tree 2 is BST"<<endl;
    } else {
        cout << "deep seek tree 2 is not BST"<<endl;
    }
    
    return 0;
}
