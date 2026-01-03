/**
 * @author Kiara Reid
 * @file binary_search_tree.cpp
 *
 * @brief Implementation file for the BinarySearchTree class.
 *
 * 12/02/2025 created file and implemented all required BST functions.
 */

#include <iostream>
#include <sstream>    
#include "binary_search_tree.h"
#include <queue>
#include <fstream>

extern std::ofstream& getOutFile();

/**
 * @brief Default constructor.
 */
BinarySearchTree::BinarySearchTree() : root(nullptr) {}

/**
 * @brief Destructor.
 */
BinarySearchTree::~BinarySearchTree() {
    clear();
}

/**
 * @brief Returns true if the tree is empty.
 */
bool BinarySearchTree::isEmpty() const {
    return (root == nullptr);
}

/**
 * @brief Return root pointer.
 */
TreeNode* BinarySearchTree::getRoot() const {
    return root;
}

/**
 * @brief Clear the tree.
 */
void BinarySearchTree::clear() {
    deleteTree(root);
    root = nullptr;
}

/**
 * @brief Delete a tree recursively.
 */
void BinarySearchTree::deleteTree(TreeNode* node) {
    if (node == nullptr) return;

    deleteTree(node->left);
    deleteTree(node->right);

    delete node;
}

/**
 * @brief Add a node to the BST.
 *
 * This stores the key and the FIFO node pointer.
 */
void BinarySearchTree::addToTree(int key, DllNode* dllNode) {
    TreeNode* newNode = new TreeNode(key, dllNode);

    if (root == nullptr) {
        root = newNode;
        return;
    }

    TreeNode* current = root;
    TreeNode* parent = nullptr;

    while (current != nullptr) {
        parent = current;
        if (key < current->key) {
            current = current->left;
        }
        else if (key > current->key) {
            current = current->right;
        }
        else {
            // duplicate key should not happen
            delete newNode;
            return;
        }
    }

    if (key < parent->key) parent->left = newNode;
    else parent->right = newNode;
}

/**
 * @brief Return true if tree contains key.
 */
bool BinarySearchTree::contains(int key) const {
    TreeNode* current = root;
    while (current != nullptr) {
        if (key < current->key)
            current = current->left;
        else if (key > current->key)
            current = current->right;
        else
            return true;
    }
    return false;
}

/**
 * @brief Remove node with key from tree.
 *
 * @return true if removed.
 */
bool BinarySearchTree::removeNode(int key) {
    TreeNode* current = root;
    TreeNode* parent = nullptr;

    while (current != nullptr && current->key != key) {
        parent = current;
        if (key < current->key) current = current->left;
        else current = current->right;
    }

    if (current == nullptr) {
        return false; // not found
    }

    // Case 1: two children
    if (current->left != nullptr && current->right != nullptr) {
        TreeNode* successorParent = current;
        TreeNode* successor = current->right;

        while (successor->left != nullptr) {
            successorParent = successor;
            successor = successor->left;
        }

        current->key = successor->key;
        current->fifoNode = successor->fifoNode;

        current = successor;
        parent = successorParent;
    }

    // Case 2: one or zero children
    TreeNode* child =
        (current->left != nullptr ? current->left : current->right);

    if (parent == nullptr) {
        root = child;
    }
    else if (parent->left == current) {
        parent->left = child;
    }
    else {
        parent->right = child;
    }

    delete current;
    return true;
}

/**
 * @brief Compute height of tree.
 */
int BinarySearchTree::getHeightOfTree() const {
    return getHeight(root);
}

/**
 * @brief Returns height of node.
 *
 * Height is 1-based for non-empty trees, 0 for empty tree.
 */
int BinarySearchTree::getHeight(TreeNode* node) const {
    if (node == nullptr) return 0;

    int lh = getHeight(node->left);
    int rh = getHeight(node->right);
    return 1 + (lh > rh ? lh : rh);
}

/**
 * @brief Count nodes in tree.
 */
int BinarySearchTree::getNumberOfTreeNodes() const {
    std::queue<TreeNode*> q;
    if (root != nullptr) q.push(root);

    int count = 0;
    while (!q.empty()) {
        TreeNode* n = q.front();
        q.pop();
        count++;

        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
    }

    return count;
}

/**
 * @brief Print a node.
 */
void BinarySearchTree::printNodeFromTree(TreeNode* node) const {
    if (node == nullptr) return;

    std::ofstream& outFile = getOutFile();
    std::string msg =
        "Key: " + std::to_string(node->key) +
        ", Height: " + std::to_string(getHeight(node)) +
        ", SubtreeNodes: " + std::to_string(1);
    std::cout << msg << std::endl;
    outFile << msg << std::endl;
}

/**
 * @brief In-order print.
 */
void BinarySearchTree::printInOrder() const {
    std::ofstream& outFile = getOutFile();
    std::string start = "Performing in-order traversal";
    std::cout << start << std::endl;
    outFile << start << std::endl;

    printInOrderHelper(root);

    std::string end = "End of binary search tree";
    std::cout << end << std::endl;
    outFile << end << std::endl;
}

/**
 * @brief Reverse in-order print.
 */
void BinarySearchTree::printReverseOrder() const {
    std::ofstream& outFile = getOutFile();
    std::string start = "Performing reverse-order traversal";
    std::cout << start << std::endl;
    outFile << start << std::endl;

    printReverseOrderHelper(root);

    std::string end = "End of binary search tree";
    std::cout << end << std::endl;
    outFile << end << std::endl;
}

/**
 * @brief Pre-order print.
 */
void BinarySearchTree::printPreOrder() const {
    std::ofstream& outFile = getOutFile();
    std::string start = "Performing Pre-order traversal";
    std::cout << start << std::endl;
    outFile << start << std::endl;

    printPreOrderHelper(root);
}

/**
 * @brief Post-order print.
 */
void BinarySearchTree::printPostOrder() const {
    std::ofstream& outFile = getOutFile();
    std::string start = "Performing Post-order traversal";
    std::cout << start << std::endl;
    outFile << start << std::endl;

    printPostOrderHelper(root);
}

/**
 * @brief Depth-first pre-order.
 */
void BinarySearchTree::printDepthFirst() const {
    std::ofstream& outFile = getOutFile();
    std::string msg = "Performing Depth First via PreOrder traversal";
    std::cout << msg << std::endl;
    outFile << msg << std::endl;

    printPreOrder();
}

/**
 * @brief Breadth-first traversal
 */
void BinarySearchTree::printBreadthFirst() const {
    if (root == nullptr) return;

    std::ofstream& outFile = getOutFile();

    std::string start = "Performing Breadth First traversal";
    std::cout << start << std::endl;
    outFile << start << std::endl;

    std::queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* n = q.front();
        q.pop();

        std::string msg = "Node key: " + std::to_string(n->key);
        std::cout << msg << std::endl;
        outFile << msg << std::endl;

        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
    }
}

/**
 * @brief Print range of values (low, high) using recursion.
 */
void BinarySearchTree::printRange(int low, int high) {
    printRangeHelper(root, low, high);
}

/**
 * @brief Inorder helper.
 */
void BinarySearchTree::printInOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;

    printInOrderHelper(node->left);

    std::ofstream& outFile = getOutFile();
    std::string msg = "Node key: " + std::to_string(node->key);
    std::cout << msg << std::endl;
    outFile << msg << std::endl;

    printInOrderHelper(node->right);
}

/**
 * @brief Reverse-order helper.
 */
void BinarySearchTree::printReverseOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;

    printReverseOrderHelper(node->right);

    std::ofstream& outFile = getOutFile();
    std::string msg = "Node key: " + std::to_string(node->key);
    std::cout << msg << std::endl;
    outFile << msg << std::endl;

    printReverseOrderHelper(node->left);
}

/**
 * @brief Pre-order helper.
 */
void BinarySearchTree::printPreOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;

    std::ofstream& outFile = getOutFile();
    std::string msg = "Node key: " + std::to_string(node->key);
    std::cout << msg << std::endl;
    outFile << msg << std::endl;

    printPreOrderHelper(node->left);
    printPreOrderHelper(node->right);
}

/**
 * @brief Post-order helper.
 */
void BinarySearchTree::printPostOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;

    printPostOrderHelper(node->left);
    printPostOrderHelper(node->right);

    std::ofstream& outFile = getOutFile();
    std::string msg = "Node key: " + std::to_string(node->key);
    std::cout << msg << std::endl;
    outFile << msg << std::endl;
}

/**
 * @brief Range print helper.
 */
void BinarySearchTree::printRangeHelper(TreeNode* node, int low, int high) {
    if (node == nullptr) return;

    if (node->key > low)
        printRangeHelper(node->left, low, high);

    if (node->key >= low && node->key <= high) {
        std::ofstream& outFile = getOutFile();
        std::string msg = "Node key: " + std::to_string(node->key);
        std::cout << msg << std::endl;
        outFile << msg << std::endl;
    }

    if (node->key < high)
        printRangeHelper(node->right, low, high);
}
