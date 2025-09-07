//============================================================================
// Name        : HashTable.cpp
// Author      : Shekhar Chaudhary
// Version     : 1.0
// Copyright   : Copyright © 2017 SNHU COCE
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <algorithm>
#include <climits>
#include <iostream>
#include <string> // atoi
#include <time.h>

#include "CSVparser.hpp"

using namespace std;

//============================================================================
// Global definitions visible to all methods and classes
//============================================================================

const unsigned int DEFAULT_SIZE = 179;

// forward declarations
double strToDouble(string str, char ch);

// define a structure to hold bid information
struct Bid {
	string bidId; // unique identifier
	string title;
	string fund;
	double amount;
	Bid() {
		amount = 0.0;
	}
};

//============================================================================
// Hash Table class definition
//============================================================================

/**
 * Define a class containing data members and methods to
 * implement a hash table with chaining.
 */
class HashTable {

private:
	// Define structures to hold bids
	struct Node {
		Bid bid;
		unsigned int key;
		Node *next;

		// default constructor
		Node() :
				key(UINT_MAX), next(nullptr) {
		}

		// initialize with a bid
		Node(Bid aBid) :
				bid(aBid), key(UINT_MAX), next(nullptr) {
		}

		// initialize with a bid and a key
		Node(Bid aBid, unsigned int aKey) :
				bid(aBid), key(aKey), next(nullptr) {
		}
	};

	vector<Node> nodes;

	unsigned int tableSize = DEFAULT_SIZE;

	unsigned int hash(int key);

public:
	HashTable();
	HashTable(unsigned int size);
	virtual ~HashTable();
	void Insert(Bid bid);
	void PrintAll();
	void Remove(string bidId);
	Bid Search(string bidId);
};

/**
 * Default constructor
 */
HashTable::HashTable() {
	// Initalize node structure by resizing tableSize
	nodes.resize(tableSize);
}

/**
 * Constructor for specifying size of the table
 * Use to improve efficiency of hashing algorithm
 * by reducing collisions without wasting memory.
 */
HashTable::HashTable(unsigned int size) {
	// invoke local tableSize to size with this->
	// resize nodes size
}

/**
 * Destructor
 */
HashTable::~HashTable() {
	// Iterate through the entire table to look for non-empty nodes
	for (int i = 0; i < tableSize; ++i) {
		// Pointer to the first node in the list
		Node *node = &(nodes[i]);

		// If the node has not been used, no need to free
		if (node->key == UINT_MAX) {
			continue;
		}

		// There might be a chain in case of collision that needs to be deleted
		while (node != nullptr) {
			Node *prev = node;
			node = node->next;
			if (prev != &(nodes[i])) {
				// If the node is not part of the initial vector, delete it
				delete prev;
			}
		}
	}
}

/**
 * Calculate the hash value of a given key.
 * Note that key is specifically defined as
 * unsigned int to prevent undefined results
 * of a negative list index.
 *
 * @param key The key to hash
 * @return The calculated hash
 */
unsigned int HashTable::hash(int key) {
	// return key tableSize
	return key % tableSize;
}

/**
 * Insert a bid
 *
 * @param bid The bid to insert
 */
void HashTable::Insert(Bid bid) {
	// create the key for the given bid
	unsigned int key = hash(stoi(bid.bidId));
	// retrieve node using key
	Node *oldNode = &(nodes.at(key));
	// if no entry found for the key
	// assign this node to the key position
	// else if node is not used
	if (oldNode == nullptr || oldNode->key == UINT_MAX) {
		Node newNode = Node(bid, key);
		nodes.at(key) = newNode;
	} else {
		// Node was found, so chain this bid to the existing node
		while (oldNode->next != nullptr) {
			oldNode = oldNode->next;
		}
		oldNode->next = new Node(bid, key);
	}
}

/**
 * Print all bids
 */
void HashTable::PrintAll() {
	// for node begin to end iterate
	//   if key not equal to UINT_MAx
	// Iterate over the entire table
	for (auto &node : nodes) {
		if (node.key != UINT_MAX) {
			// There's a bid at this node
			cout << "Key " << node.key << ": " << node.bid.bidId << " | "
					<< node.bid.title << " | " << node.bid.amount << " | "
					<< node.bid.fund << endl;

			// If there's a collision, print the chained nodes
			Node *current = node.next;
			while (current != nullptr) {
				cout << " -> Key " << current->key << ": " << current->bid.bidId
						<< " | " << current->bid.title << " | "
						<< current->bid.amount << " | " << current->bid.fund
						<< endl;
				current = current->next;
			}
		}
	}
}

/**
 * Remove a bid
 *
 * @param bidId The bid id to search for
 */
void HashTable::Remove(string bidId) {
	// set key equal to hash atoi bidID cstring
	unsigned int key = hash(stoi(bidId));
	// erase node begin and key
	Node *node = &(nodes.at(key));
	if (node != nullptr && node->key != UINT_MAX
			&& node->bid.bidId.compare(bidId) == 0) {
		// If the first node is the one to be deleted
		if (node->next == nullptr) {
			node->key = UINT_MAX;
		} else {
			// If the node has a collision chain, re-link the chain without this node
			*node = *(node->next);
		}
	} else {

		// Search for the node in the collision chain
		while (node->next != nullptr) {
			if (node->next->bid.bidId.compare(bidId) == 0) {
				node->next = node->next->next;
				break;
			}
			node = node->next;
		}
	}
}

/**
 * Search for the specified bidId
 *
 * @param bidId The bid id to search for
 */
Bid HashTable::Search(string bidId) {
	Bid bid;
	// create the key for the given bid
	unsigned int key = hash(stoi(bidId));

	// Retrieve the node using the key
	Node *node = &(nodes.at(key));
	if (node != nullptr && node->key != UINT_MAX
			&& node->bid.bidId.compare(bidId) == 0) {
		return node->bid;
	}

	// Traverse the linked list at this node
	while (node != nullptr) {
		if (node->bid.bidId.compare(bidId) == 0) {
			return node->bid;
		}
		node = node->next;
	}

	// If the bid was not found, return an empty bid
	return bid;
}

//============================================================================
// Static methods used for testing
//============================================================================

/**
 * Display the bid information to the console (std::out)
 *
 * @param bid struct containing the bid info
 */
void displayBid(Bid bid) {
	cout << bid.bidId << ": " << bid.title << " | " << bid.amount << " | "
			<< bid.fund << endl;
	return;
}

/**
 * Load a CSV file containing bids into a container
 *
 * @param csvPath the path to the CSV file to load
 * @return a container holding all the bids read
 */
void loadBids(string csvPath, HashTable *hashTable) {
	cout << "Loading CSV file " << csvPath << endl;

	// initialize the CSV Parser using the given path
	csv::Parser file = csv::Parser(csvPath);

	// read and display header row - optional
	vector<string> header = file.getHeader();
	for (auto const &c : header) {
		cout << c << " | ";
	}
	cout << "" << endl;

	try {
		// loop to read rows of a CSV file
		for (unsigned int i = 0; i < file.rowCount(); i++) {

			// Create a data structure and add to the collection of bids
			Bid bid;
			bid.bidId = file[i][1];
			bid.title = file[i][0];
			bid.fund = file[i][8];
			bid.amount = strToDouble(file[i][4], '$');

			//cout << "Item: " << bid.title << ", Fund: " << bid.fund << ", Amount: " << bid.amount << endl;

			// push this bid to the end
			hashTable->Insert(bid);
		}
	} catch (csv::Error &e) {
		std::cerr << e.what() << std::endl;
	}
}

/**
 * Simple C function to convert a string to a double
 * after stripping out unwanted char
 *
 * credit: http://stackoverflow.com/a/24875936
 *
 * @param ch The character to strip out
 */
double strToDouble(string str, char ch) {
	str.erase(remove(str.begin(), str.end(), ch), str.end());
	return atof(str.c_str());
}

/**
 * The one and only main() method
 */
int main(int argc, char *argv[]) {

	// process command line arguments
	string csvPath, bidKey;
	switch (argc) {
	case 2:
		csvPath = argv[1];
		bidKey = "98109";
		break;
	case 3:
		csvPath = argv[1];
		bidKey = argv[2];
		break;
	default:
		csvPath = "eBid_Monthly_Sales_Dec_2016.csv";
		bidKey = "98109";
	}

	// Define a timer variable
	clock_t ticks;

	// Define a hash table to hold all the bids
	HashTable *bidTable;

	Bid bid;
	bidTable = new HashTable();

	int choice = 0;
	while (choice != 9) {
		cout << "Menu:" << endl;
		cout << "  1. Load Bids" << endl;
		cout << "  2. Display All Bids" << endl;
		cout << "  3. Find Bid" << endl;
		cout << "  4. Remove Bid" << endl;
		cout << "  9. Exit" << endl;
		cout << "Enter choice: ";
		cin >> choice;

		switch (choice) {

		case 1:

			// Initialize a timer variable before loading bids
			ticks = clock();

			// Complete the method call to load the bids
			loadBids(csvPath, bidTable);

			// Calculate elapsed time and display result
			ticks = clock() - ticks; // current clock ticks minus starting clock ticks
			cout << "time: " << ticks << " clock ticks" << endl;
			cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds"
					<< endl;
			break;

		case 2:
			bidTable->PrintAll();
			break;

		case 3:
			ticks = clock();

			bid = bidTable->Search(bidKey);

			ticks = clock() - ticks; // current clock ticks minus starting clock ticks

			if (!bid.bidId.empty()) {
				displayBid(bid);
			} else {
				cout << "Bid Id " << bidKey << " not found." << endl;
			}

			cout << "time: " << ticks << " clock ticks" << endl;
			cout << "time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds"
					<< endl;
			break;

		case 4:
			bidTable->Remove(bidKey);
			break;
		}
	}

	cout << "Good bye." << endl;

	return 0;
}
