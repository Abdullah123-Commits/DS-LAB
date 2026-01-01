#include <iostream>
#include <vector>
using namespace std;

class TreeNode {
    public:
        int key;
        // TreeNode* parent;
        TreeNode* right;
        TreeNode* left;
    // methods
    TreeNode(int key) {
        this->key = key;
        left = right = NULL;
    }
};

class BST {
    public:
        TreeNode* root;
    // methods
    BST(int val) {
        root = new TreeNode(val);
        // root->parent = NULL;
    }
    TreeNode* insert(TreeNode* root, int val) {
        // # inserts a new entry wrt BST rules recursively
        // if there was no root of the tree so initiate a new one
        if (!root) {
            return new TreeNode(val);
        }
        if (val < root->key) {
            root->left = insert(root->left, val);
        }
        if (val > root->key) {
            root->right = insert(root->right, val);
        }
        return root;
    }
    void insert(int key) {
        root = insert(root, key);
        return;
    }
    void in_order_traversal(TreeNode* root) {
        if (!root) return;
        // left subtree - node - right subtree
        if (root->left) {
            in_order_traversal(root->left);
        }
        cout << root->key;
        if (root->right) {
            in_order_traversal(root->right);
        }
        return;
    }
    vector<int> rangeSearch(TreeNode* root, int n1, int n2, vector<int> &answer) {
        if (!root) return answer;
        if (root->key > n1) {
            rangeSearch(root->left, n1, n2, answer);
        }
        if (root->key >= n1 && root->key <= n2) {
            answer.push_back(root->key);
        }
        if (root->key < n2) {
            rangeSearch(root->right, n1, n2, answer);
        }
        
        return answer;
    }
    TreeNode* getRoot() {
        return this->root;
    }
};

int main() {
    BST tree(50);
    TreeNode* absRoot = tree.getRoot();
    tree.insert(40);
    tree.insert(60);
    tree.insert(35);
    tree.insert(64);
    tree.insert(55);
    tree.insert(45);
    int n1=35;
    int n2=50;
    vector<int> ans;
    ans = tree.rangeSearch(absRoot, n1,n2,ans);
    for (int i=0; i<ans.size(); i++) {
        cout << ans[i] << " ";
    }
    return 0;
}