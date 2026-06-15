// ============================================================
//  bst.h  –  Binary Search Tree for title-based book search
//  Library Management System | Data Structures Term Project
//
//  WHY: Allows O(log n) average-case searching by title.
//       BST keeps titles in sorted order so in-order traversal
//       prints an alphabetical catalog.
//  TIME COMPLEXITY:
//       Insert  → O(log n) avg, O(n) worst
//       Search  → O(log n) avg, O(n) worst
//       In-order→ O(n)
//  SPACE: O(n)
// ============================================================
#ifndef BST_H
#define BST_H

#include "book.h"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ── BST Node ──────────────────────────────────────────────────
struct BSTNode {
    string title;   // Key = book title (lower-case for easy compare)
    int    bookId;  // Reference back to the linked list book id
    BSTNode* left;
    BSTNode* right;

    BSTNode(string t, int id) : title(t), bookId(id), left(nullptr), right(nullptr) {}
};

// ── Helper: convert string to lower case ──────────────────────
inline string toLower(string s) {
    for (char& c : s) c = tolower(c);
    return s;
}

// ── Binary Search Tree class ──────────────────────────────────
class BST {
private:
    BSTNode* root;

    // Recursive insert
    BSTNode* insert(BSTNode* node, string title, int id) {
        if (!node) return new BSTNode(toLower(title), id);
        if (toLower(title) < node->title)
            node->left  = insert(node->left,  title, id);
        else
            node->right = insert(node->right, title, id);
        return node;
    }

    // Recursive search – returns book ID or -1
    int search(BSTNode* node, string title) {
        if (!node) return -1;
        string t = toLower(title);
        if (t == node->title)  return node->bookId;
        if (t <  node->title)  return search(node->left,  title);
        return search(node->right, title);
    }

    // In-order traversal (alphabetical)
    void inOrder(BSTNode* node, bool isFirst, bool isLast) const {
        if (!node) return;
        inOrder(node->left, false, false);
        cout << "  " << setw(4) << right << node->bookId << ". " << node->title << "\n";
        inOrder(node->right, false, false);
    }

    // Find minimum node (for deletion)
    BSTNode* minNode(BSTNode* node) {
        while (node->left) node = node->left;
        return node;
    }

    // Recursive delete
    BSTNode* deleteNode(BSTNode* node, string title) {
        if (!node) return nullptr;
        string t = toLower(title);
        if (t < node->title)
            node->left  = deleteNode(node->left,  title);
        else if (t > node->title)
            node->right = deleteNode(node->right, title);
        else {
            // Node found
            if (!node->left) {
                BSTNode* tmp = node->right;
                delete node;
                return tmp;
            }
            if (!node->right) {
                BSTNode* tmp = node->left;
                delete node;
                return tmp;
            }
            // Two children: replace with in-order successor
            BSTNode* successor = minNode(node->right);
            node->title  = successor->title;
            node->bookId = successor->bookId;
            node->right  = deleteNode(node->right, successor->title);
        }
        return node;
    }

    // Free all nodes
    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(string title, int id) {
        root = insert(root, title, id);
    }

    // Returns book ID if found, else -1
    int search(string title) {
        return search(root, title);
    }

    void remove(string title) {
        root = deleteNode(root, title);
    }

    // Print all titles alphabetically
    void printAlphabetical() const {
        if (!root) { cout << "  [Empty]\n"; return; }
        cout << "\n  " << string(80, '=') << "\n";
        cout << "  Books in Alphabetical Order by Title\n";
        cout << "  " << string(80, '=') << "\n";
        inOrder(root, true, false);
        cout << "  " << string(80, '=') << "\n\n";
    }
};

#endif // BST_H
