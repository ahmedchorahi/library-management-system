// ============================================================
//  library.h  –  Core Library class tying all DS together
//  Library Management System | Data Structures Term Project
// ============================================================
#ifndef LIBRARY_H
#define LIBRARY_H

#include "linked_list.h"
#include "bst.h"
#include "hash_table.h"
#include <iostream>
#include <string>
using namespace std;

class Library {
private:
    LinkedList catalog;       // All books (Linked List)
    BST        titleIndex;    // Title → ID index (BST)
    HashTable  members;       // Member lookup (Hash Table)
    int        nextBookId;    // Auto-increment book ID
    int        nextMemberId;  // Auto-increment member ID

    // ── Pretty separator ─────────────────────────────────────
    void sep() const {
        cout << "  " << string(50, '-') << "\n";
    }

public:
    Library() : nextBookId(1), nextMemberId(1) {}

    // ==========================================================
    // BOOK OPERATIONS
    // ==========================================================

    // ── Add a new book ────────────────────────────────────────
    void addBook(string title, string author, string genre) {
        Book b(nextBookId, title, author, genre);
        catalog.insert(b);           // O(1) – prepend to linked list
        titleIndex.insert(title, nextBookId); // O(log n) – BST insert
        cout << "  [OK] Book added: \"" << title << "\" (ID=" << nextBookId << ")\n";
        nextBookId++;
    }

    // ── Remove a book by ID ───────────────────────────────────
    void removeBook(int id) {
        Book* b = catalog.findById(id);
        if (!b) {
            cout << "  [ERROR] Book ID " << id << " not found.\n";
            return;
        }
        if (!b->available) {
            cout << "  [ERROR] Cannot remove a borrowed book (ID=" << id << ").\n";
            return;
        }
        titleIndex.remove(b->title);  // Remove from BST
        catalog.deleteById(id);       // Remove from linked list
        cout << "  [OK] Book ID " << id << " removed.\n";
    }

    // ── Search book by title (BST) ────────────────────────────
    void searchByTitle(string title) {
        int id = titleIndex.search(title); // O(log n)
        if (id == -1) {
            cout << "  [NOT FOUND] No book titled \"" << title << "\".\n";
            return;
        }
        Book* b = catalog.findById(id);
        if (b) {
            cout << "  Found → ID: " << b->id
                 << "  Author: "     << b->author
                 << "  Genre: "      << b->genre
                 << "  Status: "     << (b->available ? "Available" : "Borrowed")
                 << "\n";
        }
    }

    // ── Display all books ─────────────────────────────────────
    void displayAllBooks() {
        cout << "  === Book Catalog ===\n";
        catalog.displayAll();
    }

    // ── Display books alphabetically by title (BST in-order) ──
    void displayAlphabetical() {
        cout << "  === Books (Alphabetical by Title) ===\n";
        titleIndex.printAlphabetical();
    }

    // ==========================================================
    // MEMBER OPERATIONS
    // ==========================================================

    // ── Register a new member ─────────────────────────────────
    void addMember(string name, string email) {
        Member m(nextMemberId, name, email);
        if (!members.insert(m)) {           // O(1) – hash insert
            cout << "  [ERROR] Member already exists.\n";
            return;
        }
        cout << "  [OK] Member registered: " << name << " (ID=" << nextMemberId << ")\n";
        nextMemberId++;
    }

    // ── Display all members ───────────────────────────────────
    void displayAllMembers() {
        cout << "  === Registered Members ===\n";
        members.displayAll();
    }

    // ==========================================================
    // BORROW / RETURN OPERATIONS
    // ==========================================================

    // ── Borrow a book ─────────────────────────────────────────
    void borrowBook(int memberId, int bookId) {
        Member* m = members.findById(memberId);  // O(1)
        if (!m) {
            cout << "  [ERROR] Member ID " << memberId << " not found.\n";
            return;
        }
        if (m->borrowedCount >= MAX_BORROW) {
            cout << "  [ERROR] " << m->name << " has reached the borrow limit ("
                 << MAX_BORROW << " books).\n";
            return;
        }

        Book* b = catalog.findById(bookId);       // O(n)
        if (!b) {
            cout << "  [ERROR] Book ID " << bookId << " not found.\n";
            return;
        }
        if (!b->available) {
            cout << "  [ERROR] Book \"" << b->title << "\" is already borrowed.\n";
            return;
        }

        // Mark as borrowed
        b->available = false;
        m->borrowedCount++;

        // Push onto borrow history stack (LIFO)
        // Format: "Title (BookID)"
        m->history.push(b->title + " (ID:" + to_string(bookId) + ")");

        cout << "  [OK] \"" << b->title << "\" borrowed by " << m->name << ".\n";
    }

    // ── Return a book ─────────────────────────────────────────
    void returnBook(int memberId, int bookId) {
        Member* m = members.findById(memberId);
        if (!m) {
            cout << "  [ERROR] Member ID " << memberId << " not found.\n";
            return;
        }

        Book* b = catalog.findById(bookId);
        if (!b) {
            cout << "  [ERROR] Book ID " << bookId << " not found.\n";
            return;
        }
        if (b->available) {
            cout << "  [ERROR] Book is not currently borrowed.\n";
            return;
        }

        // Mark as available
        b->available = true;
        m->borrowedCount--;
        cout << "  [OK] \"" << b->title << "\" returned by " << m->name << ".\n";
    }

    // ── Show borrow history of a member (Stack) ───────────────
    void showHistory(int memberId) {
        Member* m = members.findById(memberId);
        if (!m) {
            cout << "  [ERROR] Member ID " << memberId << " not found.\n";
            return;
        }
        cout << "  === Borrow History for " << m->name << " ===\n";
        if (m->history.empty()) {
            cout << "  [No history]\n";
            return;
        }
        // Copy stack so we don't destroy the original
        stack<string> tmp = m->history;
        int num = 1;
        while (!tmp.empty()) {
            cout << "  " << num++ << ". " << tmp.top() << "\n";
            tmp.pop();
        }
    }
};

#endif // LIBRARY_H
