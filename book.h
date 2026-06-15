// ============================================================
//  book.h  –  Book data structure
//  Library Management System | Data Structures Term Project
// ============================================================
#ifndef BOOK_H
#define BOOK_H

#include <string>
using namespace std;

// ── Book record stored in the system ─────────────────────────
struct Book {
    int    id;          // Unique book ID
    string title;       // Book title
    string author;      // Author name
    string genre;       // Genre / category
    bool   available;   // true = on shelf, false = borrowed

    // Default constructor
    Book() : id(0), title(""), author(""), genre(""), available(true) {}

    // Parameterised constructor
    Book(int id, string title, string author, string genre)
        : id(id), title(title), author(author), genre(genre), available(true) {}
};

#endif // BOOK_H
