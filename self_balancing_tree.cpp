// self_balancing_tree.cpp
/**
 * @author:Kiara Reid
 * @file self_balancing_tree.cpp
 *
 * @brief Implementation file for the SelfBalancingTree class (AVL tree).
 *
 * 12/17/2025 implemented as AVL tree for Milestone 6.
 */

#include <iostream>
#include <queue>
#include "self_balancing_tree.h"
#include <fstream>
#include <algorithm>  // for std::max

extern std::ofstream& getOutFile();

/**
 * @brief Default constructor.
 */
SelfBalancingTree::SelfBalancingTree() : root(nullptr) {}

/**
 * @brief Destructor.
 */
SelfBalancingTree::~SelfBalancingTree() {
    clear();
}

/**
 * @brief Returns true if the tree is empty.
 */
bool SelfBalancingTree::isEmpty() const {
    return (root == nullptr);
}

/**
 * @brief Return root pointer.
 */
TreeNode* SelfBalancingTree::getRoot() const {
    return root;
}

/**
 * @brief Clear the tree.
 */
void SelfBalancingTree::clear() {
    deleteTree(root);
    root = nullptr;
}

/**
 * @brief Delete a tree recursively.
 */
void SelfBalancingTree::deleteTree(TreeNode* node) {
    if (node == nullptr) return;

    deleteTree(node->left);
    deleteTree(node->right);

    delete node;
}

/**
 * @brief Add a node to the tree.
 *
 * This stores the key and the FIFO node pointer, and balances the tree.
 */
void SelfBalancingTree::addToTree(int key, DllNode* dllNode) {
    root = insertHelper(root, key, dllNode);
}

/**
 * @brief Recursive insert helper with balancing.
 */
TreeNode* SelfBalancingTree::insertHelper(TreeNode* node, int key, DllNode* dllNode) {
    if (node == nullptr) {
        return new TreeNode(key, dllNode);
    }

    if (key < node->key) {
        node->left = insertHelper(node->left, key, dllNode);
    }
    else if (key > node->key) {
        node->right = insertHelper(node->right, key, dllNode);
    }
    else {
        // Duplicate key, ignore
        return node;
    }

    updateHeightAndSize(node);

    int balance = getBalance(node);

    // Left Left Case
    if (balance > 1 && key < node->left->key) {
        return rotateRight(node);
    }

    // Right Right Case
    if (balance < -1 && key > node->right->key) {
        return rotateLeft(node);
    }

    // Left Right Case
    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right Left Case
    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

/**
 * @brief Return true if tree contains key.
 */
bool SelfBalancingTree::contains(int key) const {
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
bool SelfBalancingTree::removeNode(int key) {
    if (!contains(key)) return false;
    root = removeHelper(root, key);
    return true;
}

/**
 * @brief Recursive remove helper with balancing.
 */
TreeNode* SelfBalancingTree::removeHelper(TreeNode* node, int key) {
    if (node == nullptr) return node;

    if (key < node->key) {
        node->left = removeHelper(node->left, key);
    }
    else if (key > node->key) {
        node->right = removeHelper(node->right, key);
    }
    else {
        // Node to be deleted found
        // Case 1: Node with no child or one child
        if (node->left == nullptr || node->right == nullptr) {
            TreeNode* temp = node->left ? node->left : node->right;
            if (temp == nullptr) {
                // No child
                delete node;
                node = nullptr;
            }
            else {
                // One child
                *node = *temp;  // Copy contents of the non-empty child
                delete temp;
            }
        }
        else {
            // Case 2: Node with two children
            TreeNode* temp = minValueNode(node->right);
            node->key = temp->key;
            node->fifoNode = temp->fifoNode;
            node->right = removeHelper(node->right, temp->key);
        }
    }

    // If the tree had only one node, return
    if (node == nullptr) return node;

    updateHeightAndSize(node);

    int balance = getBalance(node);

    // Left Left Case
    if (balance > 1 && getBalance(node->left) >= 0) {
        return rotateRight(node);
    }

    // Left Right Case
    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right Right Case
    if (balance < -1 && getBalance(node->right) <= 0) {
        return rotateLeft(node);
    }

    // Right Left Case
    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

/**
 * @brief Find min value node in subtree.
 */
TreeNode* SelfBalancingTree::minValueNode(TreeNode* node) {
    TreeNode* current = node;
    while (current->left != nullptr) {
        current = current->left;
    }
    return current;
}

/**
 * @brief Get height of node.
 */
int SelfBalancingTree::getHeight(TreeNode* node) const {
    return node ? node->height : -1;
}

/**
 * @brief Get balance factor.
 */
int SelfBalancingTree::getBalance(TreeNode* node) const {
    return getHeight(node->left) - getHeight(node->right);
}

/**
 * @brief Update height and size.
 */
void SelfBalancingTree::updateHeightAndSize(TreeNode* node) {
    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    node->numberOfNodes = 1 + (node->left ? node->left->numberOfNodes : 0) + (node->right ? node->right->numberOfNodes : 0);
}

/**
 * @brief Right rotation.
 */
TreeNode* SelfBalancingTree::rotateRight(TreeNode* y) {
    TreeNode* x = y->left;
    TreeNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeightAndSize(y);
    updateHeightAndSize(x);
    return x;
}

/**
 * @brief Left rotation.
 */
TreeNode* SelfBalancingTree::rotateLeft(TreeNode* x) {
    TreeNode* y = x->right;
    TreeNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeightAndSize(x);
    updateHeightAndSize(y);
    return y;
}

/**
 * @brief Get height of tree.
 */
int SelfBalancingTree::getHeightOfTree() const {
    return getHeight(root);
}

/**
 * @brief Get number of nodes.
 */
int SelfBalancingTree::getNumberOfTreeNodes() const {
    return root ? root->numberOfNodes : 0;
}

/**
 * @brief Print node data.
 */
void SelfBalancingTree::printNodeFromTree(TreeNode* node) const {
    if (node == nullptr) return;
    std::ofstream& outFile = getOutFile();
    std::string msg = "Key: " + std::to_string(node->key) + ", Subtree nodes: " + std::to_string(node->numberOfNodes) + ", Height: " + std::to_string(node->height);
    std::cout << msg << std::endl;
    outFile << msg << std::endl;
}

/**
 * @brief In-order traversal.
 */
void SelfBalancingTree::printInOrder() const {
    std::ofstream& outFile = getOutFile();
    std::string msg = "Performing InOrder traversal";
    std::cout << msg << std::endl;
    outFile << msg << std::endl;
    printInOrderHelper(root);
}

/**
 * @brief Reverse order traversal.
 */
void SelfBalancingTree::printReverseOrder() const {
    std::ofstream& outFile = getOutFile();
    std::string msg = "Performing ReverseOrder traversal";
    std::cout << msg << std::endl;
    outFile << msg << std::endl;
    printReverseOrderHelper(root);
}

/**
 * @brief Pre-order traversal.
 */
void SelfBalancingTree::printPreOrder() const {
    std::ofstream& outFile = getOutFile();
    std::string msg = "Performing PreOrder traversal";
    std::cout << msg << std::endl;
    outFile << msg << std::endl;
    printPreOrderHelper(root);
}

/**
 * @brief Post-order traversal.
 */
void SelfBalancingTree::printPostOrder() const {
    std::ofstream& outFile = getOutFile();
    std::string msg = "Performing PostOrder traversal";
    std::cout << msg << std::endl;
    outFile << msg << std::endl;
    printPostOrderHelper(root);
}

/**
 * @brief Depth-first (pre-order).
 */
void SelfBalancingTree::printDepthFirst() const {
    std::ofstream& outFile = getOutFile();
    std::string msg = "Performing Depth First via PreOrder traversal";
    std::cout << msg << std::endl;
    outFile << msg << std::endl;
    printPreOrderHelper(root);
}

/**
 * @brief Breadth-first traversal.
 */
void SelfBalancingTree::printBreadthFirst() const {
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
 * @brief Print range.
 */
void SelfBalancingTree::printRange(int low, int high) {
    printRangeHelper(root, low, high);
}

/**
 * @brief In-order helper.
 */
void SelfBalancingTree::printInOrderHelper(TreeNode* node) const {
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
void SelfBalancingTree::printReverseOrderHelper(TreeNode* node) const {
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
void SelfBalancingTree::printPreOrderHelper(TreeNode* node) const {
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
void SelfBalancingTree::printPostOrderHelper(TreeNode* node) const {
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
void SelfBalancingTree::printRangeHelper(TreeNode* node, int low, int high) {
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