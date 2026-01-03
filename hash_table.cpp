// hash_table.cpp
/*
 * @author: Kiara Reid
 * @file hash_table.cpp
 *
 * @brief Implementation file for the HashTable class.
 *
 * 12/17/2025 created file and implemented all methods.
 */

#include "hash_table.h"
#include <iostream>
#include <fstream>

extern std::ofstream& getOutFile();

HashTable::HashTable() : table(nullptr), numberOfItems(0), numberOfBuckets(0) {}

HashNode** HashTable::getTable() {
    return table;
}

int HashTable::getSize() {
    return numberOfBuckets;
}

int HashTable::calculateHashCode(int currentKey) {
    // Simple modulo hash, assuming positive keys
    if (numberOfBuckets == 0) return 0;
    int hash = currentKey % numberOfBuckets;
    if (hash < 0) hash += numberOfBuckets; // Handle negative keys
    return hash;
}

bool HashTable::isEmpty() {
    return numberOfItems == 0;
}

int HashTable::getNumberOfItems() {
    return numberOfItems;
}

bool HashTable::add(int curKey, HashNode* myNode) {
    if (myNode == nullptr) return false;
    int hash = calculateHashCode(curKey);
    myNode->hashCode = hash;
    myNode->key = curKey;
    myNode->next = nullptr;
    myNode->prev = nullptr;
    if (table[hash] == nullptr) {
        table[hash] = myNode;
    }
    else {
        // Add to front
        myNode->next = table[hash];
        table[hash]->prev = myNode;
        table[hash] = myNode;
    }
    ++numberOfItems;
    return true;
}

bool HashTable::remove(int curKey) {
    int hash = calculateHashCode(curKey);
    HashNode* current = table[hash];
    while (current != nullptr) {
        if (current->key == curKey) {
            if (current->prev != nullptr) {
                current->prev->next = current->next;
            }
            else {
                table[hash] = current->next;
            }
            if (current->next != nullptr) {
                current->next->prev = current->prev;
            }
            delete current;
            --numberOfItems;
            return true;
        }
        current = current->next;
    }
    return false;
}

void HashTable::clear() {
    for (int i = 0; i < numberOfBuckets; ++i) {
        HashNode* current = table[i];
        while (current != nullptr) {
            HashNode* next = current->next;
            delete current;
            current = next;
        }
        table[i] = nullptr;
    }
    numberOfItems = 0;
}

HashNode* HashTable::getItem(int curKey) {
    int hash = calculateHashCode(curKey);
    HashNode* current = table[hash];
    while (current != nullptr) {
        if (current->key == curKey) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool HashTable::contains(int curKey) {
    return getItem(curKey) != nullptr;
}

void HashTable::printTable() {
    std::ofstream& outFile = getOutFile();
    std::string start = "Here are the Hash Table contents (" + std::to_string(numberOfItems) + " entries):";
    std::cout << start << std::endl;
    outFile << start << std::endl;
    for (int i = 0; i < numberOfBuckets; ++i) {
        if (table[i] == nullptr) {
            std::string msg = "Bucket " + std::to_string(i) + ": Empty";
            std::cout << msg << std::endl;
            outFile << msg << std::endl;
        }
        else {
            std::string head = "Bucket " + std::to_string(i) + ":";
            std::cout << head << std::endl;
            outFile << head << std::endl;
            HashNode* node = table[i];
            while (node != nullptr) {
                std::string msg = "FIFO info from cacheManager:  Node key: " + std::to_string(node->key);
                std::cout << msg << std::endl;
                outFile << msg << std::endl;
                node = node->next;
            }
        }
    }
    std::string end = "End of table";
    std::cout << end << std::endl;
    outFile << end << std::endl;
}