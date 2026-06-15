// ============================================================
//  hash_table.h  –  Hash Table for O(1) member lookup
//  Library Management System | Data Structures Term Project
//
//  WHY: Members are looked up very frequently (every borrow /
//       return). A hash table gives O(1) average lookup.
//  COLLISION RESOLUTION: Chaining (each slot is a linked list).
//  TIME COMPLEXITY:
//       Insert / Search / Delete → O(1) average, O(n) worst
//  SPACE: O(n)
// ============================================================
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "member.h"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int TABLE_SIZE = 101; // Prime number reduces collisions

// ── Hash-chain node ───────────────────────────────────────────
struct HNode {
    Member  data;
    HNode*  next;
    HNode(Member m) : data(m), next(nullptr) {}
};

// ── Hash Table class ──────────────────────────────────────────
class HashTable {
private:
    HNode* table[TABLE_SIZE]; // Array of chain heads

    // Hash function: member ID mod TABLE_SIZE
    int hash(int id) const {
        return id % TABLE_SIZE;
    }

public:
    // Constructor – initialise all slots to null
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = nullptr;
    }

    // Destructor – free all chains
    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HNode* cur = table[i];
            while (cur) {
                HNode* tmp = cur->next;
                delete cur;
                cur = tmp;
            }
        }
    }

    // ── Insert a new member ───────────────────────────────────
    bool insert(Member m) {
        int idx = hash(m.id);
        // Check for duplicate ID
        HNode* cur = table[idx];
        while (cur) {
            if (cur->data.id == m.id) return false; // Duplicate
            cur = cur->next;
        }
        // Prepend to chain
        HNode* newNode  = new HNode(m);
        newNode->next   = table[idx];
        table[idx]      = newNode;
        return true;
    }

    // ── Search by member ID; returns pointer or nullptr ───────
    Member* findById(int id) {
        int idx = hash(id);
        HNode* cur = table[idx];
        while (cur) {
            if (cur->data.id == id) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    // ── Remove member by ID ───────────────────────────────────
    bool remove(int id) {
        int idx  = hash(id);
        HNode* cur  = table[idx];
        HNode* prev = nullptr;
        while (cur) {
            if (cur->data.id == id) {
                if (prev) prev->next = cur->next;
                else      table[idx] = cur->next;
                delete cur;
                return true;
            }
            prev = cur;
            cur  = cur->next;
        }
        return false;
    }

    // ── Display all members ───────────────────────────────────
    void displayAll() const {
        bool found = false;
        cout << "\n  " << string(80, '=') << "\n";
        cout << "  |" << setw(4) << "ID" 
             << " | " << setw(25) << left << "Name"
             << " | " << setw(30) << left << "Email"
             << " | " << setw(12) << left << "Borrowed"
             << " |\n";
        cout << "  " << string(80, '=') << "\n";
        
        for (int i = 0; i < TABLE_SIZE; i++) {
            HNode* cur = table[i];
            while (cur) {
                Member& m = cur->data;
                string borrowed = to_string(m.borrowedCount) + "/" + to_string(MAX_BORROW);
                cout << "  |" << setw(4) << right << m.id
                     << " | " << setw(25) << left << (m.name.length() > 23 ? m.name.substr(0, 20) + "..." : m.name)
                     << " | " << setw(30) << left << (m.email.length() > 28 ? m.email.substr(0, 25) + "..." : m.email)
                     << " | " << setw(12) << left << borrowed
                     << " |\n";
                found = true;
                cur = cur->next;
            }
        }
        if (!found) {
            cout << "  [No members registered]\n";
        } else {
            cout << "  " << string(80, '=') << "\n";
        }
        cout << "\n";
    }
};

#endif // HASH_TABLE_H
