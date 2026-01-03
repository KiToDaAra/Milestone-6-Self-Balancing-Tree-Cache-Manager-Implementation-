// doubly_linked_list.cpp
/*
 * @author: Kiara Reid
 * @file doubly_linked_list.cpp
 *
 * @brief Implementation file for the DoublyLinkedList class.
 *
 * 12/02/2025 created file and implemented all methods for Milestone 5.
 */

#include <iostream>
#include <sstream>
#include "doubly_linked_list.h"
#include <fstream>

extern std::ofstream& getOutFile();

/*
 * @brief Default constructor: initializes an empty list.
 */
DoublyLinkedList::DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

/*
 * @brief Destructor: frees all nodes.
 */
DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

/*
 * @brief Get the number of entries in the list.
 *
 * @return number of entries in the list
 */
int DoublyLinkedList::getSize() {
    return size;
}

/*
 * @brief Check if the list is empty.
 *
 * @return true if head is nullptr, otherwise false
 */
bool DoublyLinkedList::isEmpty() {
    return head == nullptr;
}

/*
 * @brief Insert a new node at the head of the list.
 *
 * @param key     the key for the new node
 * @param newNode pointer to the new dll node
 *
 * Updates the doubly linked list pointers and size.
 */
void DoublyLinkedList::insertAtHead(int key, DllNode* newNode) {
    if (newNode == nullptr) {
        return;
    }

    // Ensure node's key matches the key parameter
    newNode->key = key;

    newNode->prev = nullptr;
    newNode->next = head;

    if (head != nullptr) {
        head->prev = newNode;
    }
    head = newNode;

    // If the list was empty, tail should also point to the new node
    if (tail == nullptr) {
        tail = newNode;
    }

    ++size;
}

/*
 * @brief Insert a new node at the tail of the list.
 *
 * @param key     the int key for the new node
 * @param newNode pointer to the new dll node
 *
 * Updates the doubly linked list pointers and size.
 */
void DoublyLinkedList::insertAtTail(int key, DllNode* newNode) {
    if (newNode == nullptr) {
        return;
    }

    // Ensure node's key matches the key parameter
    newNode->key = key;

    newNode->next = nullptr;
    newNode->prev = tail;

    if (tail != nullptr) {
        tail->next = newNode;
    }
    tail = newNode;

    // If the list was empty, the head should also point to the new node
    if (head == nullptr) {
        head = newNode;
    }

    ++size;
}

/*
 * @brief Remove the first node found with the specified key.
 *
 * @param key key of node to remove
 *
 * Updates the doubly linked list and size. If key not found, list is unchanged.
 */
void DoublyLinkedList::remove(int key) {
    if (isEmpty()) {
        return;
    }

    DllNode* current = head;

    // Find node with the given key
    while (current != nullptr && current->key != key) {
        current = current->next;
    }

    // If not found, nothing to remove
    if (current == nullptr) {
        return;
    }

    // If this is the head node
    if (current == head) {
        removeHeaderNode();
        return;
    }

    // If this is the tail node
    if (current == tail) {
        removeTailNode();
        return;
    }

    // Node is somewhere in the middle
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    }
    if (current->next != nullptr) {
        current->next->prev = current->prev;
    }
    delete current;
    --size;
}

/*
 * @brief Remove the header node (first node)
 *
 * Updates the doubly linked list
 */
void DoublyLinkedList::removeHeaderNode() {
    if (head == nullptr) return;
    DllNode* temp = head;
    head = head->next;
    if (head != nullptr) head->prev = nullptr;
    if (temp == tail) tail = nullptr;
    delete temp;
    --size;
}

/*
 * @brief Remove the tail node (last node)
 *
 * Updates the doubly linked list
 */
void DoublyLinkedList::removeTailNode() {
    if (tail == nullptr) return;
    DllNode* temp = tail;
    tail = tail->prev;
    if (tail != nullptr) tail->next = nullptr;
    if (temp == head) head = nullptr;
    delete temp;
    --size;
}

/*
 * @brief Move a specific node to the head of the list
 *
 * Updates the doubly linked list
 */
void DoublyLinkedList::moveNodeToHead(int key) {
    if (isEmpty() || head->key == key) return;
    DllNode* current = head;
    while (current != nullptr && current->key != key) {
        current = current->next;
    }
    if (current == nullptr || current == head) return;
    // Detach current
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    }
    if (current->next != nullptr) {
        current->next->prev = current->prev;
    }
    if (current == tail) {
        tail = current->prev;
    }
    // Insert at head
    current->prev = nullptr;
    current->next = head;
    if (head != nullptr) {
        head->prev = current;
    }
    head = current;
    if (tail == nullptr) {
        tail = current;
    }
}

/**
 * @brief Move a specific node to the tail 
 *
 * Updates the doubly linked list
 */
void DoublyLinkedList::moveNodeToTail(int key) {
    if (isEmpty() || tail->key == key) {
        return;
    }

    DllNode* current = head;

    while (current != nullptr && current->key != key) {
        current = current->next;
    }

    if (current == nullptr || current == tail) {
        return;
    }

    // Detach current from its position
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    }
    if (current->next != nullptr) {
        current->next->prev = current->prev;
    }

    // If we removed the head, update head
    if (current == head) {
        head = current->next;
    }

    // Insert at tail
    current->next = nullptr;
    current->prev = tail;
    if (tail != nullptr) {
        tail->next = current;
    }
    tail = current;

    if (head == nullptr) {
        head = current;
    }
}

/*
 * @brief Clear the list by deleting all nodes.
 *
 * Resets head, tail to nullptr and size to 0.
 */
void DoublyLinkedList::clear() {
    DllNode* current = head;
    while (current != nullptr) {
        DllNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

/*
 * @brief Print the doubly linked list from head to tail to console and output file.
 *
 * Format: one node per line, including key and address info.
 */
void DoublyLinkedList::printList() {
    std::ofstream& outFile = getOutFile();

    if (head == nullptr) {
        std::string msg = "FIFO list is empty.";
        std::cout << msg << std::endl;
        outFile << msg << std::endl;
        return;
    }

    DllNode* current = head;
    while (current != nullptr) {
        std::string line =
            "Key: " + std::to_string(current->key) +
            ", Name: " + current->fullName +
            ", Address: " + current->address +
            ", City: " + current->city +
            ", State: " + current->state +
            ", Zip: " + current->zip;

        std::cout << line << std::endl;
        outFile << line << std::endl;

        current = current->next;
    }
}

/*
 * @brief Print the doubly linked list from tail to head to console and output file.
 *
 * Format: one node per line, including key and address info.
 */
void DoublyLinkedList::reversePrintList() {
    std::ofstream& outFile = getOutFile();

    if (tail == nullptr) {
        std::string msg = "FIFO list is empty (reverse).";
        std::cout << msg << std::endl;
        outFile << msg << std::endl;
        return;
    }

    DllNode* current = tail;
    while (current != nullptr) {
        std::string line =
            "Key: " + std::to_string(current->key) +
            ", Name: " + current->fullName +
            ", Address: " + current->address +
            ", City: " + current->city +
            ", State: " + current->state +
            ", Zip: " + current->zip;

        std::cout << line << std::endl;
        outFile << line << std::endl;

        current = current->prev;
    }
}