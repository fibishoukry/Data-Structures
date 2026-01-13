// AVL_Database.cpp
#include "AVL_Database.hpp"
#include <algorithm>
#include <cmath>

// Constructor for Record: initializes with key and value
Record::Record(const std::string& k, int v) : key(k), value(v) {}

// Constructor for AVLNode: wraps a Record pointer, sets children to nullptr and height to 1
AVLNode::AVLNode(Record* r) : record(r), left(nullptr), right(nullptr), height(1) {}

// Constructor for AVLTree: initializes root to nullptr, counters to 0
AVLTree::AVLTree() : root(nullptr), nodeCount(0), searchComparisonCount(0) {}

// Returns height of a node (0 if null)
int AVLTree::height(AVLNode* node) {
    return node ? node->height : 0;
}

// Updates the height of a given node based on its children
void AVLTree::updateHeight(AVLNode* node) {
    if (node) {
        node->height = 1 + std::max(height(node->left), height(node->right));
    }
}

// Returns balance factor of a node (left height - right height)
int AVLTree::getBalance(AVLNode* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

/*
Performs a right rotation:
        y                     x
       / \                   / \
      x   T3   -->         T1  y
     / \                       / \
    T1  T2                   T2  T3
*/
AVLNode* AVLTree::rotateRight(AVLNode* y) {
    if (!y || !y->left) return y;
    AVLNode* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

/*
Performs a left rotation:
      x                      y
     / \                    / \
    T1  y      -->         x  T3
       / \                / \
      T2 T3              T1 T2
*/
AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    if (!x || !x->right) return x;
    AVLNode* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

// Insert a new Record into the AVL tree while maintaining balance
void AVLTree::insert(Record* record) {
    AVLNode* stack[100]; // Stack to simulate recursive backtracking
    int top = -1;
    AVLNode** curr = &root;

    // Standard BST insert logic
    while (*curr) {
        stack[++top] = *curr;
        if (record->value < (*curr)->record->value) {
            curr = &((*curr)->left);
        } else if (record->value > (*curr)->record->value) {
            curr = &((*curr)->right);
        } else {
            return; // Duplicate value, do not insert
        }
    }

    *curr = new AVLNode(record);
    nodeCount++;

    // Backtrack to update heights and rebalance if necessary
    while (top >= 0) {
        AVLNode* node = stack[top--];
        updateHeight(node);
        int bal = getBalance(node);

        // Left-Left case
        if (bal > 1 && record->value < node->left->record->value) {
            if (top >= 0) {
                if (stack[top]->left == node) stack[top]->left = rotateRight(node);
                else stack[top]->right = rotateRight(node);
            } else root = rotateRight(node);
        }
        // Right-Right case
        else if (bal < -1 && record->value > node->right->record->value) {
            if (top >= 0) {
                if (stack[top]->left == node) stack[top]->left = rotateLeft(node);
                else stack[top]->right = rotateLeft(node);
            } else root = rotateLeft(node);
        }
        // Left-Right case
        else if (bal > 1 && record->value > node->left->record->value) {
            node->left = rotateLeft(node->left);
            if (top >= 0) {
                if (stack[top]->left == node) stack[top]->left = rotateRight(node);
                else stack[top]->right = rotateRight(node);
            } else root = rotateRight(node);
        }
        // Right-Left case
        else if (bal < -1 && record->value < node->right->record->value) {
            node->right = rotateRight(node->right);
            if (top >= 0) {
                if (stack[top]->left == node) stack[top]->left = rotateLeft(node);
                else stack[top]->right = rotateLeft(node);
            } else root = rotateLeft(node);
        }
    }
}

// Deletes a Record with matching key and value while maintaining AVL balance
void AVLTree::deleteNode(const std::string& key, int value) {
    AVLNode* stack[100];
    int top = -1;
    AVLNode** curr = &root;

    // Search for node to delete using key and value
    while (*curr && ((*curr)->record->value != value || (*curr)->record->key != key)) {
        stack[++top] = *curr;
        if (value < (*curr)->record->value)
            curr = &((*curr)->left);
        else
            curr = &((*curr)->right);
    }

    if (!*curr) return; // Not found

    AVLNode* nodeToDelete = *curr;

    // Node has 0 or 1 child
    if (!nodeToDelete->left || !nodeToDelete->right) {
        AVLNode* child = nodeToDelete->left ? nodeToDelete->left : nodeToDelete->right;
        delete nodeToDelete->record;
        delete nodeToDelete;
        *curr = child;
        nodeCount--;
    } else {
        // Node has 2 children: find in-order successor
        AVLNode** succ = &(nodeToDelete->right);
        stack[++top] = nodeToDelete;
        while ((*succ)->left) {
            stack[++top] = *succ;
            succ = &((*succ)->left);
        }
        std::swap((*succ)->record, nodeToDelete->record);
        AVLNode* toDelete = *succ;
        *succ = (*succ)->right;
        delete toDelete->record;
        delete toDelete;
        nodeCount--;
    }

    // Backtrack to rebalance
    while (top >= 0) {
        AVLNode* node = stack[top--];
        updateHeight(node);
        int bal = getBalance(node);

        // Rebalancing all four AVL imbalance cases
        if (bal > 1 && getBalance(node->left) >= 0) {
            if (top >= 0) {
                if (stack[top]->left == node) stack[top]->left = rotateRight(node);
                else stack[top]->right = rotateRight(node);
            } else root = rotateRight(node);
        }
        else if (bal > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            if (top >= 0) {
                if (stack[top]->left == node) stack[top]->left = rotateRight(node);
                else stack[top]->right = rotateRight(node);
            } else root = rotateRight(node);
        }
        else if (bal < -1 && getBalance(node->right) <= 0) {
            if (top >= 0) {
                if (stack[top]->left == node) stack[top]->left = rotateLeft(node);
                else stack[top]->right = rotateLeft(node);
            } else root = rotateLeft(node);
        }
        else if (bal < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            if (top >= 0) {
                if (stack[top]->left == node) stack[top]->left = rotateLeft(node);
                else stack[top]->right = rotateLeft(node);
            } else root = rotateLeft(node);
        }
    }
}

// Searches for a record by key and value. Tracks comparison count.
Record* AVLTree::search(const std::string& key, int value) {
    AVLNode* curr = root;
    searchComparisonCount = 0;

    while (curr) {
        searchComparisonCount++;
        if (value == curr->record->value && key == curr->record->key)
            return curr->record;
        else if (value < curr->record->value)
            curr = curr->left;
        else
            curr = curr->right;
    }
    return new Record("", 0); // Not found
}

// ========== IndexedDatabase Class ==========

// Inserts a record into the AVL tree
void IndexedDatabase::insert(Record* record) {
    index.insert(record);
}

// Searches AVL tree for a matching record
Record* IndexedDatabase::search(const std::string& key, int value) {
    return index.search(key, value);
}

// Deletes a record from the AVL tree
void IndexedDatabase::deleteRecord(const std::string& key, int value) {
    index.deleteNode(key, value);
}

/* RangeQuery Hints
1. Base: if (!node) return
2. Key Traversal Logic:
   - If value >= start: check left subtree
   - If start <= value <= end: add to result
   - If value <= end: check right subtree
*/

/*
Performs an in-order traversal to find records within a value range.
*/
std::vector<Record*> IndexedDatabase::rangeQuery(int start, int end) {
    std::vector<Record*> result;
    AVLNode* stack[100];
    int top = -1;
    AVLNode* curr = index.root;

    while (curr || top != -1) {
        while (curr) {
            stack[++top] = curr;
            curr = curr->left;
        }

        curr = stack[top--];

        if (curr->record->value >= start && curr->record->value <= end)
            result.push_back(curr->record);

        if (curr->record->value > end)
            break;

        curr = curr->right;
    }

    return result;
}

// Recursively deletes all nodes and records from tree
void IndexedDatabase::clearHelper(AVLNode* node) {
    if (!node) return;
    clearHelper(node->left);
    clearHelper(node->right);
    delete node->record;
    delete node;
}

// Clears the entire database tree
void IndexedDatabase::clearDatabase() {
    clearHelper(index.root);
    index.root = nullptr;
}

// Computes height of the tree recursively
int IndexedDatabase::calculateHeight(AVLNode* node) const {
    if (!node) return 0;
    return 1 + std::max(calculateHeight(node->left), calculateHeight(node->right));
}

// Returns height of the AVL tree
int IndexedDatabase::getTreeHeight() const {
    return calculateHeight(index.root);
}

// Returns number of comparisons made during search
int IndexedDatabase::getSearchComparisons(const std::string& key, int value) {
    search(key, value);
    return index.getLastSearchComparisons();
}