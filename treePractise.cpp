#include <iostream>
#include <vector>
using namespace std;

class TreeNode {
    public:
        int val;
        TreeNode* parent;
        TreeNode* left;
        TreeNode* right;
    // methods
    TreeNode(int val) {
        this->val = val;
        parent = left = right = NULL;
    }
    bool copyValueFrom(TreeNode* node) {
        // # simply copies into the caller's node val with the ref's node's val
        if (this!=node) {
            // ensuring no copy occurs of a node from itself
            this->val = node->val;
            return true;
        }
        return false;
    }
};

class Tree {
    public:
        TreeNode* root;
    // methods 
    Tree(TreeNode* root) {
        this->root = root;
    }
    void BFT() {
        // # this function travels the tree in breadth first order [ level order ]
        if (root == NULL) return;
        vector<TreeNode*> nodes; // here i tried to use vector as a queue
        nodes.push_back(root);
        while(nodes.empty() != 1) {
            cout << nodes[0]->val << " ";
            if (nodes[0]->left != NULL) {
                nodes.push_back(nodes[0]->left);
            }
            if (nodes[0]->right != NULL) {
                nodes.push_back(nodes[0]->right);
            }
            nodes.erase(nodes.begin());
        }
        return;
    }
    bool levelBasedInsertion(int val) {
        // # this function inserts entries based on level order
        TreeNode* newNode =  new TreeNode(val);
        if (root == NULL) {
            root = newNode;
            return true;
        }
        vector<TreeNode*> nodes;    // using this as a queue
        nodes.push_back(root);
        while(nodes.empty() != 1) {
            if (nodes[0]->left == NULL) {
                nodes[0]->left = newNode;
                newNode->parent = nodes[0];
                return true;
            }
            if (nodes[0]->right == NULL) {
                nodes[0]->right = newNode;
                newNode->parent = nodes[0];
                return true;
            }
            if (nodes[0]->left != NULL) {
                nodes.push_back(nodes[0]->left);
            }
            if (nodes[0]->right != NULL) {
                nodes.push_back(nodes[0]->right);
            }
            nodes.erase(nodes.begin());
        }
        return false;
    }
    bool search_BFT(int key) {
        // # this function travels the tree in breadth first order [ level order ] and searches for the given key and return true / False
        if (root == NULL) return false;
        vector<TreeNode*> nodes; // here i tried to use vector as a queue
        nodes.push_back(root);
        while(nodes.empty() != 1) {
            if (nodes[0]->val == key) return true;
            if (nodes[0]->left != NULL) {
                nodes.push_back(nodes[0]->left);
            }
            if (nodes[0]->right != NULL) {
                nodes.push_back(nodes[0]->right);
            }
            nodes.erase(nodes.begin());
        }
        return false;
    }
    void insert(int val) {
        // # helper funciton to provide interface to user
        if (levelBasedInsertion(val)) {
            cout << " Value" << val << "inserted successfully " << endl;
            return;
        } else {
            cout << " some unknown error occured while insertion " << endl;
            return;
        }
    }
    TreeNode* getAbsoluteRoot(TreeNode* node) {
        // # recursive function to find the absolute root of the tree
        if (node == NULL) return NULL;
        if (node->parent == NULL) return node;  // means the node passed as argument is the abs root
        return getAbsoluteRoot(node->parent);
    }
    TreeNode* getMostRecentlyInsertedItem() {
        // # returns the most recently inserted item of the tree
        TreeNode* temp = NULL;
        // if (root == NULL) return temp;
        vector<TreeNode*> nodes; // here i tried to use vector as a queue
        nodes.push_back(root);
        while(nodes.empty() != 1) {
            temp = nodes[0];
            if (nodes[0]->left != NULL) {
                nodes.push_back(nodes[0]->left);
            }
            if (nodes[0]->right != NULL) {
                nodes.push_back(nodes[0]->right);
            }
            nodes.erase(nodes.begin());
        }
        return temp;
    }
    bool deleteTreeNode(int key) {
        // # function looks for the key in BFT order and deletes it while keeping the tree complete
        if (root == NULL) return false;
        vector<TreeNode*> nodes; // here i tried to use vector as a queue
        nodes.push_back(root);
        while(nodes.empty() != 1) {
            if (nodes[0]->val == key) {
                // key found ; now have to delete based on number of children for that node
                if ((nodes[0]->left == NULL) && (nodes[0]->right == NULL)) {
                    // means the node which is to be deleted is the leaf;    simply delete it
                    if(deleteLeaf(nodes[0])) return true;
                    
                }
                if ((nodes[0]->left != NULL) && (nodes[0]->right == NULL)) {
                    if(deleteNodeWithOneOrTwoChildren(nodes[0])) return true;
                }
                if ((nodes[0]->left == NULL) && (nodes[0]->right != NULL)) {
                    if(deleteNodeWithOneOrTwoChildren(nodes[0])) return true;
                }
                if ((nodes[0]->left != NULL) && (nodes[0]->right != NULL)) {
                    if (deleteLeaf(nodes[0])) return true;
                }
            }
            if (nodes[0]->left != NULL) {
                nodes.push_back(nodes[0]->left);
            }
            if (nodes[0]->right != NULL) {
                nodes.push_back(nodes[0]->right);
            }
            nodes.erase(nodes.begin());
        }
        return false;
    }
    
    // void set_for_Parent(TreeNode* reference) {
    //     // # recieves a reference and sets it in the place of caller's parent
    //     this->parent = reference;
    //     return;
    // }
    // void set_for_Child(TreeNode* reference, bool left) {
    //     // # recieves a reference and choice of left / right and sets it in the place of caller's child accordingly
    //     if (left) {
    //         this->left = reference;
    //     } else {
    //         this->right = reference;
    //     }
    //     return;
    // }
    bool deleteLeaf(TreeNode* leaf) {
        if (leaf == NULL) return false;
        // if (root == NULL) return false;

        TreeNode* mostRecentEntry = this->getMostRecentlyInsertedItem();
        if (mostRecentEntry == NULL) return false;

        // Case 1: if the target is actually the most recent node (a real leaf)
        if (leaf == mostRecentEntry) {
            if (leaf->parent != NULL) {
                if (leaf->parent->left == leaf)
                    leaf->parent->left = NULL;
                else if (leaf->parent->right == leaf)
                    leaf->parent->right = NULL;
            }// } else {
            //     // If it's the only node (root)
            //     root = NULL;
            // }

            delete leaf;
            return true;
        }

        // Case 2: otherwise, copy the last node’s value into the target
        // and delete that last node instead
        if (leaf != mostRecentEntry) {
            leaf->copyValueFrom(mostRecentEntry);
            return deleteLeaf(mostRecentEntry);
        }
        return false;  // should never reach here
    }
    
    bool deleteNodeWithOneOrTwoChildren(TreeNode* target) {
        // # recieves a ek bacchey wala node and deletes it and sigle child ko dada k hawaley kardeta ha
        if (target == NULL) return false;
        TreeNode* child = (target->left != NULL) ? target->left : target->right;

        if (child == NULL) {
            // This case shouldn’t be handled here — it’s a leaf
            // aisa target yahan nahi ana chahiye ; delete leaf k pas jana chahiye
            return false;
        }

        // Reconnect the parent
        if (target->parent != NULL) {
            if (target->parent->left == target)
                target->parent->left = child;
            else
                target->parent->right = child;
            child->parent = target->parent;
        } else {
            // Target is root
            root = child;
            child->parent = NULL;
        }
        delete target;
        return true;
    }
    
};

int main() {
    TreeNode* root = new TreeNode(1);
    Tree tree1(root);
    tree1.insert(2);
    tree1.insert(3);
    tree1.insert(4);
    tree1.insert(5);
    tree1.insert(6);
    cout << endl;
    tree1.BFT();

    // if (tree1.search_BFT(4)) cout << "\nvalue found" << endl;

    // TreeNode* temp = tree1.getMostRecentlyInsertedItem();
    // cout << temp->val;
    // if(tree1.deleteLeaf(temp)) {
    //     cout << "deletion succuess"<< endl;
    // }
    // tree1.BFT();
    if (tree1.deleteTreeNode(2)) {
        cout << "element deletion succeeded " << endl;
    }
    cout << endl;
    tree1.BFT();



    // temp = tree1.getMostRecentlyInsertedItem();
    // cout << "\nmost latest entred item is: " << temp->val << endl;

    // temp = tree1.getAbsoluteRoot(temp);
    // cout << "abs root is: " << temp->val << endl;

    // temp = tree1.getMostRecentlyInsertedItem();
    // cout << "most latest entred item is: " << temp->val << endl;

    // temp->copyValueFrom(root);
    // cout << "temp after copying the value of root is changed from 6 to:" << temp->val << endl;
    // cout << endl;
    // tree1.BFT();

    return 0;
}
