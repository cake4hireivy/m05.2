#include <iostream>
#include <algorithm>
#include <initializer_list>
#include <string>

using namespace std;

// Node structure for the binary tree
template <class T>
struct binaryNode
{
    T info;
    binaryNode<T> *left;
    binaryNode<T> *right;

    // Constructor
    binaryNode(const T& item) : info(item), left(nullptr), right(nullptr) {}
};

// =================================================================
// 1. BASE CLASS: binaryTreeType
// =================================================================
template <class T>
class binaryTreeType
{
protected:
    binaryNode<T> *root;

    // Recursive helper to destroy the tree
    void destroy(binaryNode<T>* &p);

    // ***************************************************************
    // EXERCISE 2 (Helper): Recursive Leaves Count
    // ***************************************************************
    /**
     * @brief Recursively counts the number of leaves (nodes with no children) in the tree.
     * @param p Pointer to the current node.
     * @return The number of leaf nodes in the subtree rooted at p.
     */
    int leavesCount_recursive(binaryNode<T>* p) const
    {
        if (p == nullptr) {
            return 0; // Base Case 1: Empty tree/subtree has 0 leaves
        }

        // Base Case 2: Node is a leaf (no left AND no right child)
        if (p->left == nullptr && p->right == nullptr) {
            return 1;
        }

        // Recursive Case: Sum of leaves in left and right subtrees
        return leavesCount_recursive(p->left) + leavesCount_recursive(p->right);
    }

    // ***************************************************************
    // EXERCISE 4 (Helper): Recursive Single Parent Count
    // ***************************************************************
    /**
     * @brief Recursively counts the number of nodes with exactly one child.
     * @param p Pointer to the current node.
     * @return The number of single parent nodes in the subtree rooted at p.
     */
    int singleParent_recursive(binaryNode<T>* p) const
    {
        if (p == nullptr) {
            return 0; // Base Case: Empty tree/subtree
        }

        // Check if the current node is a "single parent"
        // XOR logic: True if one is null and the other is not null.
        bool isSingle = (p->left != nullptr) ^ (p->right != nullptr);

        // Add 1 if the current node is a single parent, plus recursive counts
        return (isSingle ? 1 : 0) + 
               singleParent_recursive(p->left) + 
               singleParent_recursive(p->right);
    }

public:
    // Constructor and Destructor
    binaryTreeType() : root(nullptr) {}
    ~binaryTreeType() { destroy(root); }

    // Public Interfaces for the assigned functions
    int leavesCount() const { return leavesCount_recursive(root); }
    int singleParent() const { return singleParent_recursive(root); }
};

// =================================================================
// 2. DERIVED CLASS: bSearchTreeType (for testing)
// =================================================================
template <class T>
class bSearchTreeType : public binaryTreeType<T>
{
protected:
    // Recursive helper for insertion
    void insert_recursive(binaryNode<T>* &p, const T& insertItem)
    {
        if (p == nullptr) {
            p = new binaryNode<T>(insertItem); // Base Case: Insert new node here
        }
        else if (insertItem < p->info) {
            insert_recursive(p->left, insertItem); // Traverse Left
        }
        else if (insertItem > p->info) {
            insert_recursive(p->right, insertItem); // Traverse Right
        }
        // Ignores duplicates (standard BST behavior)
    }

public:
    // Constructor (uses base class default constructor)
    bSearchTreeType() : binaryTreeType<T>() {}
    
    // Public interface for insertion
    void insert(const T& insertItem) { insert_recursive(this->root, insertItem); }
    
    // Utility to build the tree from an initializer list
    void buildTree(initializer_list<T> items) {
        for (const T& item : items) {
            insert(item);
        }
    }
};

// =================================================================
// MAIN DRIVER PROGRAM
// =================================================================
void testTree(const string& testName, initializer_list<int> data) {
    bSearchTreeType<int> tree;
    tree.buildTree(data);

    cout << "\n--- " << testName << " Test Case ---" << endl;
    
    // Create string representation of data for output
    string dataStr = "";
    for(int item : data) {
        dataStr += to_string(item) + ", ";
    }
    if (!dataStr.empty()) {
        dataStr = dataStr.substr(0, dataStr.length() - 2); // Remove trailing comma and space
    }
    
    cout << "Tree Data (Insertion Order): [" << dataStr << "]" << endl;
    cout << "1. Leaves Count: " << tree.leavesCount() << endl;
    cout << "2. Single Parent Count: " << tree.singleParent() << endl;
}


int main() {
    cout << "=================================================" << endl;
    cout << " M05.2 Binary Tree Operations: Leaves & Single Parents" << endl;
    cout << "=================================================" << endl;

    // --- Use Case 1: Empty Tree (Edge Case) ---
    testTree("Use Case 1: Empty Tree", {});
    
    // --- Use Case 2: Balanced Tree (Standard Case) ---
    // Tree Structure (Level Order): 50, 25, 75, 10, 30, 60, 80
    //     50
    //    /  \
    //   25   75
    //  / \  / \
    // 10 30 60 80
    // Leaves: 10, 30, 60, 80 (4) | Single Parents: 0
    testTree("Use Case 2: Balanced Tree (Full)", {50, 25, 75, 10, 30, 60, 80});

    // --- Use Case 3: Skewed Tree (Edge Case) ---
    // Tree Structure (Right Skewed): 10 -> 20 -> 30 -> 40 -> 50
    // 10 (Single Parent)
    //  \
    //   20 (Single Parent)
    //    \
    //     30 (Single Parent)
    //      \
    //       40 (Single Parent)
    //        \
    //         50 (Leaf)
    // Leaves: 50 (1) | Single Parents: 10, 20, 30, 40 (4)
    testTree("Use Case 3: Skewed Tree (Worst Case)", {10, 20, 30, 40, 50});
    
    cout << "\n=================================================" << endl;

    return 0;
}

// Dummy implementation for destroy (not strictly required for assignment, but good practice)
template <class T>
void binaryTreeType<T>::destroy(binaryNode<T>* &p) {
    if (p != nullptr) {
        destroy(p->left);
        destroy(p->right);
        delete p;
        p = nullptr;
    }
}