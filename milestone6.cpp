// milestone6.cpp
/**
*
* milestone6.cpp : This file contains the 'main' function. Program execution begins and ends there.
*
* 09/23/24 - Created by ChatGPT with prompt "write C++ program reads and parses the file: milestone5_config.json"
*            The file: "milestones5_config.json" is in the following format:
*
                {
                    "Milestone5": [
                        {
                            "files": [
                                {
                                    "inputFile": "milestone5.json",
                                    "outputFile": "generatedOutputFile.txt",
                                    "errorLogFile":"logFile.txt"
                                }
                            ],
                            "defaultVariables": [
                                {
                                    "FIFOListSize": 5,
                                    "hashTableSize": 101
                                }
                            ]
                        }
                    ]
                }
            and where the inputFile has the following format:
                {
                    "hashTable": [
                        {
                            "testCase1": [
                                {
                            "isEmpty": {}
                        },
                        {
                            "add": {"key" : 20, "fullName" : "John Doe2", "address" : "1234 Log St", "city" : "Oakland", "state" : "CA", "zip" : "12345"}
                        },
                          ...
                        ]
                      }
                    ]
                }

1/10/2025 - modified by H. Hui; added separate files, DEFINE and comments
1/13/2025 - modified by H. Hui; moved DoublyLinkedList print methods to main as functions; added code to remove oldest nodes from hash table and FIFO list, if FIFOSize limit was exceeded
1/14/2025 - modified by H. Hui; modified print functions, so that it would print name, address, city, state and zip fields from the FIFO list
6/9/2025  - modified by H. Hui; modified processTestCase to execute tree commands: height, traversals, etc.
12/17/2025 - modified by H. Hui; updated for Milestone 6, using SelfBalancingTree instead of BinarySearchTree

*/
#define _CRT_SECURE_NO_WARNINGS
#define CONFIG_FILE "milestone6_config.json"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

// #include "json.hpp"  // Removed to avoid dependency
#include "cache_manager.h"

// using json = nlohmann::json;  // Removed

// Global variable to be used for logging output
std::ofstream _outFile;

/*
*
* getOutFile
*
* function to return pointer to outFile
*
* @param        none
*
* @return       pointer to output file
*/
std::ofstream& getOutFile() {
    return _outFile;
}


/*
*
* setOutFile
*
* function to set path and open output file
*
* @param filePath       the path to output file
*
* @return               nothing
*/
void setOutFile(const std::string& filePath) {
    // Close the current file if it's already open
    if (_outFile.is_open()) {
        _outFile.close();
    }

    // Open the new file
    _outFile.open(filePath);
    if (!_outFile.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
    }
}

/*
 * @brief Logs a message to both the console and the output file.
 *
 * This helper function prints a message to the console and writes the same
 * message to the output file.
 *
 * @param message The message to log
 */
void logToFileAndConsole(std::string message) {
    // Get the output file
    std::ofstream& outFile = getOutFile();

    std::cout << message << std::endl;  // Print to console 
    outFile << message << std::endl;  // Write to file
}

// Hardcoded structure for test cases from milestone6.json
struct Action {
    std::string name;
    std::map<std::string, std::string> details;
};

struct TestCase {
    std::string name;
    std::vector<Action> actions;
};

std::vector<TestCase> getHardcodedTestCases() {
    std::vector<TestCase> testCases;

    // testCase1
    TestCase tc1;
    tc1.name = "testCase1";
    tc1.actions = {
        {"isEmpty", {}},
        {"add", {{"key", "20"}, {"fullName", "John Doe2"}, {"address", "1234 Log St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "30"}, {"fullName", "John Doe3"}, {"address", "1234 School St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"printSort", {{"ascending", "true"}}},
        {"printSort", {{"ascending", "false"}}},
        {"clear", {}},
        {"isEmpty", {}},
        {"add", {{"key", "40"}, {"fullName", "John Doe4"}, {"address", "1234 Home St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "50"}, {"fullName", "John Doe5"}, {"address", "1234 State St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"remove", {{"key", "106"}}},
        {"getHeightOfTree", {}},
        {"printBreadthFirst", {}},
        {"printDepthFirst", {}},
        {"printInOrder", {}},
        {"printPostOrder", {}},
        {"printPreOrder", {}},
        {"printCache", {}},
        {"isEmpty", {}}
    };
    testCases.push_back(tc1);

    // testCase2
    TestCase tc2;
    tc2.name = "testCase2";
    tc2.actions = {
        {"add", {{"key", "101"}, {"fullName", "John Smith"}, {"address", "123 Main St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "102"}, {"fullName", "John Doe1"}, {"address", "1234 Main St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "202"}, {"fullName", "John Doe2"}, {"address", "1234 Oak St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"getSize", {}},
        {"add", {{"key", "303"}, {"fullName", "John Doe3"}, {"address", "1234 Elm St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "402"}, {"fullName", "John Doe4"}, {"address", "1234 Brown St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "502"}, {"fullName", "John Doe5"}, {"address", "1234 Jack St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"remove", {{"key", "101"}}},
        {"getSize", {}},
        {"add", {{"key", "603"}, {"fullName", "John Doe6"}, {"address", "1234 Flower St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "702"}, {"fullName", "John Doe7"}, {"address", "1234 Flower St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"getSize", {}},
        {"getHeightOfTree", {}},
        {"printBreadthFirst", {}},
        {"printDepthFirst", {}},
        {"printInOrder", {}},
        {"printPostOrder", {}},
        {"printPreOrder", {}},
        {"printCache", {}},
        {"getSize", {}}
    };
    testCases.push_back(tc2);

    // testCase5
    TestCase tc5;
    tc5.name = "testCase5";
    tc5.actions = {
        {"add", {{"key", "53"}, {"fullName", "John Smith"}, {"address", "123 Main St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "42"}, {"fullName", "John Doe1"}, {"address", "1234 Main St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "80"}, {"fullName", "John Doe2"}, {"address", "1234 Oak St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"getSize", {}},
        {"add", {{"key", "23"}, {"fullName", "John Doe3"}, {"address", "1234 Elm St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "34"}, {"fullName", "John Doe4"}, {"address", "1234 Brown St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "86"}, {"fullName", "John Doe5"}, {"address", "1234 Jack St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"remove", {{"key", "101"}}},
        {"getSize", {}},
        {"add", {{"key", "67"}, {"fullName", "John Doe6"}, {"address", "1234 Flower St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"add", {{"key", "9"}, {"fullName", "John Doe7"}, {"address", "1234 Flower St"}, {"city", "Oakland"}, {"state", "CA"}, {"zip", "12345"}}},
        {"getSize", {}},
        {"getHeightOfTree", {}},
        {"printBreadthFirst", {}},
        {"printDepthFirst", {}},
        {"printInOrder", {}},
        {"printPostOrder", {}},
        {"printPreOrder", {}},
        {"printCache", {}},
        {"printRange", {{"low", "9"}, {"high", "35"}}}
    };
    testCases.push_back(tc5);

    return testCases;
}

/**
*
* processTestCase
*
* function to process test case from hardcoded data
*
* @param cacheManager   pointer to cache manager
* @param testCaseName   name of test case
* @param testCaseActions  vector of actions
*
* @return               nothing, but output is written to console and files
*/
void processTestCase(CacheManager* cacheManager, const std::string& testCaseName, const std::vector<Action>& testCaseActions) {
    logToFileAndConsole("\n\nStarting testcase: " + testCaseName + "\n\n");

    for (const auto& action : testCaseActions) {
        std::string actionName = action.name;
        auto details = action.details;

        if (actionName == "isEmpty") {
            bool empty = cacheManager->isEmpty();
            logToFileAndConsole("CacheManager is empty: " + std::string(empty ? "true" : "false"));
        }
        else if (actionName == "add") {
            int key = std::stoi(details.at("key"));
            std::string fullName = details.at("fullName");
            std::string address = details.at("address");
            std::string city = details.at("city");
            std::string state = details.at("state");
            std::string zip = details.at("zip");

            DllNode* newNode = new DllNode(key, fullName, address, city, state, zip);

            bool success = cacheManager->add(key, newNode);
            logToFileAndConsole("Added key " + std::to_string(key) + ": " + std::string(success ? "success" : "failure"));
        }
        else if (actionName == "remove") {
            int key = std::stoi(details.at("key"));
            bool success = cacheManager->remove(key);
            logToFileAndConsole("Removed key " + std::to_string(key) + ": " + std::string(success ? "success" : "failure"));
        }
        else if (actionName == "contains") {
            int key = std::stoi(details.at("key"));
            bool exists = cacheManager->contains(key);
            logToFileAndConsole("Contains key " + std::to_string(key) + ": " + std::string(exists ? "true" : "false"));
        }
        else if (actionName == "getSize") {
            int size = cacheManager->getSize();
            logToFileAndConsole("Cache size: " + std::to_string(size));
        }
        else if (actionName == "clear") {
            cacheManager->clear();
            logToFileAndConsole("Cache cleared.");
        }
        else if (actionName == "printCache") {
            logToFileAndConsole("Calling printCache");
            cacheManager->printCache();
            logToFileAndConsole("Successfully printed cache\n");
        }
        else if (actionName == "getHeightOfTree") {
            int height = cacheManager->getBst()->getHeightOfTree();
            logToFileAndConsole("Tree height: " + std::to_string(height));
        }
        else if (actionName == "numberOfNodes") {
            int num = cacheManager->getBst()->getNumberOfTreeNodes();
            logToFileAndConsole("Number of tree nodes: " + std::to_string(num));
        }
        else if (actionName == "printInOrder") {
            logToFileAndConsole("Calling printInOrder");
            cacheManager->getBst()->printInOrder();
            logToFileAndConsole("Successfully called printInOrder.");
        }
        else if (actionName == "printReverseOrder") {
            logToFileAndConsole("Calling printReverseOrder");
            cacheManager->getBst()->printReverseOrder();
            logToFileAndConsole("Successfully called printReverseOrder.");
        }
        else if (actionName == "printPreOrder") {
            logToFileAndConsole("Calling printPreOrder");
            cacheManager->getBst()->printPreOrder();
            logToFileAndConsole("Successfully called printPreOrder.");
        }
        else if (actionName == "printPostOrder") {
            logToFileAndConsole("Calling printPostOrder");
            cacheManager->getBst()->printPostOrder();
            logToFileAndConsole("Successfully called printPostOrder.");
        }
        else if (actionName == "printDepthFirst") {
            logToFileAndConsole("Calling printDepthFirst");
            cacheManager->getBst()->printDepthFirst();
            logToFileAndConsole("Successfully called printDepthFirst.");
        }
        else if (actionName == "printBreadthFirst") {
            logToFileAndConsole("Calling printBreadthFirst");
            cacheManager->getBst()->printBreadthFirst();
            logToFileAndConsole("Successfully called printBreadthFirst.");
        }
        else if (actionName == "printSort") {
            bool ascending = (details.at("ascending") == "true");
            logToFileAndConsole("Calling printSort(" + std::string(ascending ? "true" : "false") + ")");
            cacheManager->printSort(ascending);
            logToFileAndConsole("Successfully called printSort.");
        }
        else if (actionName == "printRange") {
            int lowValue = std::stoi(details.at("low"));
            int highValue = std::stoi(details.at("high"));

            logToFileAndConsole("Calling printRange(" + std::to_string(lowValue) + ", " + std::to_string(highValue) + ")");
            cacheManager->printRange(lowValue, highValue);
            logToFileAndConsole("Successfully called printRange.");
        }
        else {
            // default - don't know this command
            logToFileAndConsole("Encountered unknown command:" + actionName + ".  Check commands in json file");
        }
    }
    logToFileAndConsole("\n\nFinished processing testcase: " + testCaseName + ".\n\n");
}

/**
*
* main
*
* main function which does the following:
*   read config file for input file, output file, error file, hash table size and FIFO size
*   create a hash table
*   for each of the test case
*       process test cases - display results to console and write to output file
*       print out the hash table
*       clear out hash table
*
* @param    none
*
* @return   nothing, but output is written to console and files
*/

int main() {
    // Hardcoded config values (since no JSON parser)
    std::string inputFilePath = "milestone6.json";
    std::string outputFilePath = "generatedOutputFile.txt";
    std::string errorFilePath = "logFile.txt";
    int HASH_SIZE = 11;
    int FIFO_SIZE = 10;

    // create the cache manager
    CacheManager* cacheManager = new CacheManager(FIFO_SIZE, HASH_SIZE);

    // Set output file
    setOutFile(outputFilePath);

    // Get hardcoded test cases
    auto testCases = getHardcodedTestCases();

    // Process the test cases
    for (const auto& testCase : testCases) {
        processTestCase(cacheManager, testCase.name, testCase.actions);

        // clear cache manager out for the next test case
        cacheManager->clear();
    }

    // Close files
    getOutFile().close();

    logToFileAndConsole("\n\nEnd of unit tests");
    return 0;
}