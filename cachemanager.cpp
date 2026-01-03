// cache_manager.cpp
/*
 * @author: Kiara Reid
 * @file cache_manager.cpp
 *
 * @brief file for the CacheManager class.
 *
 * 12/02/2025 created file and implemented all methods for Milestone 5.
 * 12/17/2025 updated for Milestone 6 to use SelfBalancingTree.
 */

#include <iostream>
#include <sstream>    // Needed because cachemanager indirectly includes hash_table.h
#include "cache_manager.h"
#include <fstream>

 // getOutFile() is declared in milestone6.cpp
extern std::ofstream& getOutFile();

/*
 * @brief Constructor for CacheManager.
 *
 * Initializes the hash table, doubly linked list, and self-balancing tree.
 * Adjusts max cache size if necessary to match or exceed hash table size.
 *
 * @param myMaxCacheSize The intended maximum cache size.
 * @param myHashTableSize The size of the hash table.
 */
CacheManager::CacheManager(int myMaxCacheSize, int myHashTableSize) {
    if (myHashTableSize > myMaxCacheSize) {
        int old = myMaxCacheSize;
        myMaxCacheSize = myHashTableSize;
        std::cout << "Resetting MaxCacheSize from " << old << " to match myHashTableSize of : " << myHashTableSize << "!  Reconsider your life choices!!!" << std::endl;
    }

    hashTable = new HashTable(myHashTableSize);
    doublyLinkedList = new DoublyLinkedList();
    avlTree = new SelfBalancingTree();

    maxCacheSize = myMaxCacheSize;
}

/**
 * @brief Return the hash table pointer.
 *
 * @return HashTable*
 */
HashTable* CacheManager::getTable() {
    return hashTable;
}

/**
 * @brief Return the FIFO list pointer.
 *
 * @return DoublyLinkedList*
 */
DoublyLinkedList* CacheManager::getList() {
    return doublyLinkedList;
}

/**
 * @brief Return the self-balancing tree pointer.
 *
 * @return SelfBalancingTree*
 */
SelfBalancingTree* CacheManager::getBst() {
    return avlTree;
}

/*
  @brief Return the number of items in the cache.
 
  @return int number of items
 */
int CacheManager::getSize() {
    return doublyLinkedList->getSize();
}

/*
  @brief Return true if cache is empty.
 
  @return bool
 */
bool CacheManager::isEmpty() {
    return (getSize() == 0);
}

/*
 * @brief Get the max cache size.
 
  @return max size
 */
int CacheManager::getMaxCacheSize() {
    return maxCacheSize;
}

/*
 * @brief Returns true if a given key exists in the cache.
 
  @param curKey
  @return bool
 */
bool CacheManager::contains(int curKey) {
    return hashTable->contains(curKey);
}

/*
  @brief Gets item from cache by key.
 
  @param curKey
  @return DllNode*
 */
DllNode* CacheManager::getItem(int curKey) {
    HashNode* found = hashTable->getItem(curKey);
    if (found == nullptr) {
        return nullptr;
    }
    return found->getFifoNode();
}

/*
  @brief Add a new node to the cache.
 
  Steps:
   1. If key exists, do nothing (no duplicates)
   2. Insert node into FIFO list 
   3. Insert into hash table
   4. Insert into BST
   5. If over capacity, remove oldest entry (head of FIFO)
 
  @param curKey the key
  @param myNode pointer to the DllNode
 
  @return true if successful
 */
bool CacheManager::add(int curKey, DllNode* myNode) {
    if (myNode == nullptr) {
        return false;
    }

    // If key already exists, reject
    if (contains(curKey)) {
        return false;
    }

    // Insert into FIFO list (at tail)
    doublyLinkedList->insertAtTail(curKey, myNode);

    // Insert into hash table
    HashNode* hnode = new HashNode(curKey, myNode);
    bool ok = hashTable->add(curKey, hnode);
    if (!ok) {
        // rollback FIFO insert
        doublyLinkedList->remove(curKey);
        delete hnode;
        return false;
    }

    // Insert into AVL
    avlTree->addToTree(curKey, myNode);

    // Evict oldest if over capacity
    if (doublyLinkedList->getSize() > maxCacheSize) {
        int oldestKey = doublyLinkedList->head->key;

        // remove from FIFO
        doublyLinkedList->removeHeaderNode();

        // remove from hash
        hashTable->remove(oldestKey);

        // remove from AVL
        avlTree->removeNode(oldestKey);
    }

    return true;
}

/*
  @brief Remove node with curKey
 
  @param curKey key of node to remove
 
  @return true if success, false otherwise
 */
bool CacheManager::remove(int curKey) {
    if (!contains(curKey)) return false;

    // Get from hash
    HashNode* hnode = hashTable->getItem(curKey);
    if (hnode) {
        // remove from FIFO
        doublyLinkedList->remove(curKey);

        // remove from AVL
        avlTree->removeNode(curKey);

        // remove from hash
        hashTable->remove(curKey);
    }

    return true;
}

/*
  @brief Remove all entries from the CacheManager
 */
void CacheManager::clear() {
    hashTable->clear();
    doublyLinkedList->clear();
    avlTree->clear();
}

/*
  @brief Print out the cache contents.
 
  */
void CacheManager::printCache() {
    std::ofstream& outFile = getOutFile();

    // Overall cache heading
    std::cout << "\nPrinting out the cache contents\n" << std::endl;
    outFile << "\nPrinting out the cache contents\n" << std::endl;

    // FIFO section
    std::cout << "Here are the FIFO List contents: " << std::endl;
    outFile << "Here are the FIFO List contents: " << std::endl;

    DllNode* cur = doublyLinkedList->head;
    while (cur != nullptr) {
        std::string msg = "FIFO Node key: " + std::to_string(cur->key);
        std::cout << msg << std::endl;
        outFile << msg << std::endl;
        cur = cur->next;
    }

    std::cout << "End of FIFO List\n" << std::endl;
    outFile << "End of FIFO List\n" << std::endl;

    // Hash table section
    std::cout << "Here are the Hash Table contents ("
        << hashTable->getNumberOfItems() << " entries):" << std::endl;
    outFile << "Here are the Hash Table contents ("
        << hashTable->getNumberOfItems() << " entries):" << std::endl;

    int tableSize = hashTable->getSize();
    HashNode** tablePtr = hashTable->getTable();

    for (int i = 0; i < tableSize; ++i) {
        HashNode* node = tablePtr[i];

        if (node == nullptr) {
            std::string msg = "Bucket " + std::to_string(i) + ": Empty";
            std::cout << msg << std::endl;
            outFile << msg << std::endl;
        }
        else {
            std::string head = "Bucket " + std::to_string(i) + ": ";
            std::cout << head << std::endl;
            outFile << head << std::endl;

            while (node != nullptr) {
                std::string msg = "FIFO info from cacheManager:  Node key: " + std::to_string(node->key);
                std::cout << msg << std::endl;
                outFile << msg << std::endl;
                node = node->next;
            }
        }
    }

    std::cout << "End of table\n" << std::endl;
    outFile << "End of table\n" << std::endl;

    // Tree traversals as in expected output
    avlTree->printInOrder();
    avlTree->printReverseOrder();

    std::cout << "\nEnd of cache contents\n" << std::endl;
    outFile << "\nEnd of cache contents\n" << std::endl;
}

/*
  @brief Print key range (low, high) using the tree.
 
  @param low lower bound
  @param high upper bound
 */
void CacheManager::printRange(int low, int high) {
    avlTree->printRange(low, high);
}

/*
  @brief Print sorted cache contents.
 
 If ascending, tree print inorder.
  If descending, tree reverse order.
 
 @param ascending true = ASC, false = DESC
 */
void CacheManager::printSort(bool ascending) {
    if (ascending) {
        avlTree->printInOrder();
    }
    else {
        avlTree->printReverseOrder();
    }
}