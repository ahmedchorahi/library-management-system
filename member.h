// ============================================================
//  member.h  –  Library member (student) data structure
//  Library Management System | Data Structures Term Project
// ============================================================
#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <stack>
using namespace std;

// Maximum books a member can borrow at once
const int MAX_BORROW = 3;

// ── Member record ─────────────────────────────────────────────
struct Member {
    int    id;                  // Unique member ID
    string name;                // Full name
    string email;               // Contact email
    int    borrowedCount;       // How many books currently borrowed
    stack<string> history;      // Borrow history (Stack – LIFO)

    Member() : id(0), name(""), email(""), borrowedCount(0) {}

    Member(int id, string name, string email)
        : id(id), name(name), email(email), borrowedCount(0) {}
};

#endif // MEMBER_H
