// self_balancing_tree.h
#ifndef SELF_BALANCING_TREE_H
#define SELF_BALANCING_TREE_H

#include "tree_node.h"

/**
 * @class SelfBalancingTree
 * @brief A class representing a self-balancing tree (AVL Tree).
 *
 * This class provides methods to manipulate and traverse a self-balancing tree.
 * It supports operations like adding and removing nodes, checking if a key exists,
 * calculating the height of the tree, and printing the tree in various traversal orders.
 */
class SelfBalancingTree {
public:
    /**
     * @brief Default constructor for SelfBalancingTree.
     *
     * Initializes an empty self-balancing tree.
     */
    SelfBalancingTree();

    /**
     * @brief Destructor for SelfBalancingTree.
     *
     * Frees the dynamically allocated memory by deleting all nodes in the tree.
     */
    ~SelfBalancingTree();

    /**
     * @brief Adds a node with the specified key to the tree.
     *
     * @param key The key to be added to the tree.
     */
    void addToTree(int key, DllNode* dllNode);

    /**
     * @brief Removes a node with the specified key from the tree.
     *
     * @param key The key of the node to remove.
     * @return True if the node was removed, false if the key wasn't found.
     */
    bool removeNode(int key);

    /**
     * @brief Gets the height of the tree.
     *
     * The height of the tree is defined as the length of the longest path from
     * the root to a leaf node.
     *
     * @return The height of the tree.
     */
    int getHeightOfTree() const;

    /**
     * @brief Gets the number of nodes in the tree.
     *
     * @return The number of nodes in the tree.
     */
    int getNumberOfTreeNodes() const;

    /**
     * @brief Checks if the tree contains a node with the specified key.
     *
     * @param key The key to search for in the tree.
     * @return True if the key exists in the tree, false otherwise.
     */
    bool contains(int key) const;

    /**
     * @brief Gets the root node of the tree.
     *
     * @return A pointer to the root node of the tree.
     */
    TreeNode* getRoot() const;

    /**
     * @brief Checks if the tree is empty.
     *
     * @return True if the tree is empty, false otherwise.
     */
    bool isEmpty() const;

    /**
     * @brief Clears the entire tree.
     *
     * Deletes all the nodes in the tree, freeing up memory.
     */
    void clear();

    /**
     * @brief Prints the data of a specific node.
     *
     * This function prints the key, number of nodes in the subtree, and height of the given node.
     *
     * @param node A pointer to the node whose data is to be printed.
     */
    void printNodeFromTree(TreeNode* node) const;

    /**
     * @brief Performs an in-order traversal of the tree and prints the nodes.
     *
     * In-order traversal visits the left subtree, the node, and then the right subtree.
     */
    void printInOrder() const;

    /**
     * @brief Performs a reverse traversal of the tree and prints the nodes.
     *
     * Reverse traversal visits the right subtree, the node, and then the left subtree.
     */
    void printReverseOrder() const;

    /**
     * @brief Performs a pre-order traversal of the tree and prints the nodes.
     *
     * Pre-order traversal visits the node, the left subtree, and then the right subtree.
     */
    void printPreOrder() const;

    /**
     * @brief Performs a post-order traversal of the tree and prints the nodes.
     *
     * Post-order traversal visits the left subtree, the right subtree, and then the node.
     */
    void printPostOrder() const;

    /**
     * @brief Performs a depth-first traversal (same as pre-order traversal) and prints the nodes.
     *
     * Depth-first traversal visits the node first, then the left subtree, and then the right subtree.
     */
    void printDepthFirst() const;

    /**
     * @brief Performs a breadth-first traversal of the tree and prints the nodes.
     *
     * Breadth-first traversal visits nodes level by level, from left to right.
     */
    void printBreadthFirst() const;

    /**
     * @brief Traverses and prints the keys in the given range [low, high].
     *
     * @param low The lower bound (inclusive) of the range to print.
     * @param high The higher bound (inclusive) of the range to print.
     */
    void printRange(int low, int high);

private:
    TreeNode* root; /**< Pointer to the root node of the tree */

    /**
     * @brief Deletes the tree starting from the specified node.
     *
     * Recursively deletes all nodes in the tree.
     *
     * @param node The starting node to begin deleting the tree.
     */
    void deleteTree(TreeNode* node);

    /**
     * @brief Helper function to calculate the height of a node.
     *
     * @param node A pointer to the node whose height is to be calculated.
     * @return The height of the given node.
     */
    int getHeight(TreeNode* node) const;

    /**
     * @brief Gets the balance factor of a node.
     *
     * @param node The node to get the balance factor for.
     * @return The balance factor (height left - height right).
     */
    int getBalance(TreeNode* node) const;

    /**
     * @brief Updates the height and subtree size of a node.
     *
     * @param node The node to update.
     */
    void updateHeightAndSize(TreeNode* node);

    /**
     * @brief Performs a right rotation on the given node.
     *
     * @param y The node to rotate.
     * @return The new root after rotation.
     */
    TreeNode* rotateRight(TreeNode* y);

    /**
     * @brief Performs a left rotation on the given node.
     *
     * @param x The node to rotate.
     * @return The new root after rotation.
     */
    TreeNode* rotateLeft(TreeNode* x);

    /**
     * @brief Recursive helper for inserting a node.
     *
     * @param node Current subtree root.
     * @param key Key to insert.
     * @param dllNode Associated DLL node.
     * @return Updated subtree root.
     */
    TreeNode* insertHelper(TreeNode* node, int key, DllNode* dllNode);

    /**
     * @brief Recursive helper for removing a node.
     *
     * @param node Current subtree root.
     * @param key Key to remove.
     * @return Updated subtree root.
     */
    TreeNode* removeHelper(TreeNode* node, int key);

    /**
     * @brief Finds the node with the minimum key in a subtree.
     *
     * @param node Subtree root.
     * @return Node with minimum key.
     */
    TreeNode* minValueNode(TreeNode* node);

    /**
     * @brief Helper function for recursive in-order traversal.
     *
     * @param node A pointer to the node from which to begin the in-order traversal.
     */
    void printInOrderHelper(TreeNode* node) const;

    /**
     * @brief Helper function for recursive reverse in-order traversal.
     *
     * @param node A pointer to the node from which to begin the reverse in-order traversal.
     */
    void printReverseOrderHelper(TreeNode* node) const;

    /**
     * @brief Helper function for recursive pre-order traversal.
     *
     * @param node A pointer to the node from which to begin the pre-order traversal.
     */
    void printPreOrderHelper(TreeNode* node) const;

    /**
     * @brief Helper function for recursive post-order traversal.
     *
     * @param node A pointer to the node from which to begin the post-order traversal.
     */
    void printPostOrderHelper(TreeNode* node) const;

    /**
     * @brief Helper function to print keys in a given range.
     *
     * @param node Current node.
     * @param low Lower bound.
     * @param high Upper bound.
     */
    void printRangeHelper(TreeNode* node, int low, int high);
};

#endif // SELF_BALANCING_TREE_H