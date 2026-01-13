#ifndef AVL_DATABASE_HPP
#define AVL_DATABASE_HPP

#include <string>
#include <vector>
#include <queue>

// ==============================
// Record Class
// ==============================
// Represents a key-value pair to store in the database.
class Record {
public:
    std::string key;  // Identifier for the record
    int value;        // Value associated with the key

    Record(const std::string& k, int v);
};

// ==============================
// AVLNode Class
// ==============================
// A node in the AVL tree containing a Record, height, and child pointers.
class AVLNode {
public:
    Record* record;    // Pointer to the stored record
    AVLNode* left;     // Left child
    AVLNode* right;    // Right child
    int height;        // Height of the node (used for balancing)

    AVLNode(Record* r);
};

// ==============================
// AVLTree Class
// ==============================
// Self-balancing binary search tree (AVL tree) used for indexing records.
class AVLTree {
private:
    AVLNode* root;                    // Root node of the tree
    int nodeCount;                   // Tracks number of nodes in the tree
    mutable int searchComparisonCount;  // Used to record search comparisons

    // === Helper Methods ===
    int height(AVLNode* node);                         // Returns the height of a node
    int getBalance(AVLNode* node);                     // Computes the balance factor
    void updateHeight(AVLNode* node);                  // Recalculates a node's height

    AVLNode* rotateRight(AVLNode* y);                  // Performs right rotation
    AVLNode* rotateLeft(AVLNode* x);                   // Performs left rotation

    AVLNode* insertHelper(AVLNode* node, Record* record);  // (Unused) Recursive insert
    AVLNode* deleteHelper(AVLNode* node, const std::string& key, int value); // (Unused) Recursive delete
    AVLNode* searchHelper(AVLNode* node, const std::string& key, int value) const; // (Unused) Recursive search
    AVLNode* minValueNode(AVLNode* node);              // (Unused) Gets node with min value in subtree

    friend class IndexedDatabase;  // Grants access to IndexedDatabase for private members

public:
    AVLTree();

    // === Public Operations ===
    void insert(Record* record);                        // Inserts a record into the tree
    Record* search(const std::string& key, int value);  // Searches for a record
    void deleteNode(const std::string& key, int value); // Deletes a record by key & value

    int getNodeCount() const { return nodeCount; }      // Returns total number of nodes
    int getLastSearchComparisons() const { return searchComparisonCount; } // Last search comparisons
};

// ==============================
// IndexedDatabase Class
// ==============================
// Provides higher-level database features using AVLTree for indexing.
class IndexedDatabase {
private:
    AVLTree index;  // Underlying AVL tree for storage and indexing

    // === Helper Functions ===
    void inorderHelper(AVLNode* node, std::vector<Record*>& result) const;  // In-order traversal
    void rangeQueryHelper(AVLNode* node, int start, int end, std::vector<Record*>& result) const; // Range query traversal
    void clearHelper(AVLNode* node);  // Recursively deallocates all nodes
    int calculateHeight(AVLNode* node) const; // Recursively calculates tree height

public:
    // === Public Interface ===
    void insert(Record* record);                          // Insert a record
    Record* search(const std::string& key, int value);    // Search for a record
    void deleteRecord(const std::string& key, int value); // Delete a record

    std::vector<Record*> rangeQuery(int start, int end);  // Retrieve records in a value range
    std::vector<Record*> findKNearestKeys(int key, int k); // Not implemented: find k nearest values
    std::vector<Record*> inorderTraversal();              // Not implemented: return in-order records
    void clearDatabase();                                 // Delete all records
    int countRecords() { return index.getNodeCount(); }   // Count total records

    // === Utilities ===
    int getSearchComparisons(const std::string& key, int value); // Return comparison count for a search
    int getTreeHeight() const;                                   // Return tree height
};

#endif // AVL_DATABASE_HPP