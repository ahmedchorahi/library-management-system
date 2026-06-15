// ============================================================
//  linked_list.h  –  Singly Linked List for the book catalog
//  Library Management System | Data Structures Term Project
//
//  WHY: Dynamic insertion/deletion of books without wasting
//       memory (no fixed-size array needed).
//  TIME COMPLEXITY:
//       Insert  → O(1)  (prepend)
//       Delete  → O(n)  (linear scan for id)
//       Search  → O(n)
//  SPACE: O(n)
// ============================================================
#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "book.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ── Node of the singly linked list ───────────────────────────
struct Node {
    Book  data;   // Book stored in this node
    Node* next;   // Pointer to next node

    Node(Book b) : data(b), next(nullptr) {}
};

// ── Linked List (book catalog) ────────────────────────────────
class LinkedList {
private:
    Node* head;     // Head pointer
    int   count;    // Total books

public:
    // Constructor
    LinkedList() : head(nullptr), count(0) {}

    // Destructor – free all nodes
    ~LinkedList() {
        Node* cur = head;
        while (cur) {
            Node* tmp = cur->next;
            delete cur;
            cur = tmp;
        }
    }

    // ── Insert a book at the front ────────────────────────────
    void insert(Book b) {
        Node* newNode = new Node(b);
        newNode->next = head;
        head = newNode;
        count++;
    }

    // ── Delete a book by ID ───────────────────────────────────
    bool deleteById(int id) {
        Node* cur  = head;
        Node* prev = nullptr;

        while (cur) {
            if (cur->data.id == id) {
                if (prev) prev->next = cur->next;
                else       head      = cur->next;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur  = cur->next;
        }
        return false; // Not found
    }

    // ── Search book by ID; returns pointer or nullptr ─────────
    Book* findById(int id) {
        Node* cur = head;
        while (cur) {
            if (cur->data.id == id) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    // ── Display all books ─────────────────────────────────────
    void displayAll() const {
        if (!head) {
            cout << "  [No books in catalog]\n";
            return;
        }
        cout << "\n  " << string(100, '=') << "\n";
        cout << "  |" << setw(3) << "ID" 
             << " | " << setw(30) << left << "Title"
             << " | " << setw(25) << left << "Author"
             << " | " << setw(20) << left << "Genre"
             << " | " << setw(12) << left << "Status"
             << " |\n";
        cout << "  " << string(100, '=') << "\n";
        
        Node* cur = head;
        while (cur) {
            Book& b = cur->data;
            cout << "  |" << setw(3) << right << b.id
                 << " | " << setw(30) << left << (b.title.length() > 28 ? b.title.substr(0, 25) + "..." : b.title)
                 << " | " << setw(25) << left << (b.author.length() > 23 ? b.author.substr(0, 20) + "..." : b.author)
                 << " | " << setw(20) << left << (b.genre.length() > 18 ? b.genre.substr(0, 15) + "..." : b.genre)
                 << " | " << setw(12) << left << (b.available ? "Available" : "Borrowed")
                 << " |\n";
            cur = cur->next;
        }
    }

    int size() const { return count; }
    Node* getHead() const { return head; }
};

#endif // LINKED_LIST_H
