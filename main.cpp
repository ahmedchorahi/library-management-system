// ============================================================
//  main.cpp  –  Terminal Menu Driver
//  Library Management System | Data Structures Term Project
//  Course  : Data Structures & Algorithms (3rd Semester)
//  Date    : June 2026
// ============================================================

#include <iostream>
#include <limits>
#include <string>
#include <cstdlib>
#include "library.h"
using namespace std;

// ── Helper: clear input buffer after bad input ────────────────
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ── Helper: read integer safely ───────────────────────────────
int readInt(const string& prompt) {
    int val;
    cout << prompt;
    while (!(cin >> val)) {
        cout << "  [Invalid] Enter a number: ";
        clearInput();
    }
    clearInput();
    return val;
}

// ── Helper: read whole line ───────────────────────────────────
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

// ── Display main menu ─────────────────────────────────────────
void showMenu() {
    cout << "\n";
    cout << "  +================================================+\n";
    cout << "  |    LIBRARY MANAGEMENT SYSTEM v1.0             |\n";
    cout << "  +================================================+\n";
    cout << "  |  BOOK OPERATIONS                             |\n";
    cout << "  |  1.  Add Book                                |\n";
    cout << "  |  2.  Remove Book                             |\n";
    cout << "  |  3.  Search Book by Title                    |\n";
    cout << "  |  4.  Display All Books                       |\n";
    cout << "  |  5.  Display Books Alphabetically (BST)      |\n";
    cout << "  +================================================+\n";
    cout << "  |  MEMBER OPERATIONS                           |\n";
    cout << "  |  6.  Register Member                         |\n";
    cout << "  |  7.  Display All Members                     |\n";
    cout << "  +================================================+\n";
    cout << "  |  BORROW / RETURN                             |\n";
    cout << "  |  8.  Borrow Book                             |\n";
    cout << "  |  9.  Return Book                             |\n";
    cout << "  |  10. View Borrow History (Stack)             |\n";
    cout << "  +================================================+\n";
    cout << "  |  0.  Exit                                    |\n";
    cout << "  +================================================+\n";
    cout << "  Choice: ";
}

// ── Preload sample data ───────────────────────────────────────
void loadSampleData(Library& lib) {
    cout << "\n  [INFO] Loading sample data...\n";

    // Add books
    lib.addBook("The C++ Programming Language", "Bjarne Stroustrup", "Programming");
    lib.addBook("Introduction to Algorithms",   "Cormen et al.",     "Computer Science");
    lib.addBook("Clean Code",                   "Robert C. Martin",  "Software Engineering");
    lib.addBook("Design Patterns",              "Gang of Four",      "Software Engineering");
    lib.addBook("The Pragmatic Programmer",     "Hunt & Thomas",     "Programming");
    lib.addBook("Atomic Habits",                "James Clear",       "Self Help");
    lib.addBook("Thinking Fast and Slow",       "Daniel Kahneman",   "Psychology");

    // Register members
    lib.addMember("Ali Hassan",  "ali@uni.edu");
    lib.addMember("Sara Ahmed",  "sara@uni.edu");
    lib.addMember("Omar Sheikh", "omar@uni.edu");

    cout << "  [INFO] Sample data loaded.\n";
}

// ═════════════════════════════════════════════════════════════
int main() {
    Library lib;

    cout << "\n  ============================================\n";
    cout << "  Welcome to Library Management System\n";
    cout << "  ============================================\n";

    char loadChoice;
    cout << "\n  Load sample data? (y/n): ";
    cin  >> loadChoice;
    clearInput();
    if (loadChoice == 'y' || loadChoice == 'Y')
        loadSampleData(lib);

    system("cls");
    int choice;
    do {
        showMenu();
        cin >> choice;
        clearInput();
        cout << "\n";

        switch (choice) {
            // ── 1. Add Book ───────────────────────────────────
            case 1: {
                string title  = readLine("  Title  : ");
                string author = readLine("  Author : ");
                string genre  = readLine("  Genre  : ");
                lib.addBook(title, author, genre);
                system("cls");
                break;
            }

            // ── 2. Remove Book ────────────────────────────────
            case 2: {
                int id = readInt("  Enter Book ID to remove: ");
                lib.removeBook(id);
                system("cls");
                break;
            }

            // ── 3. Search by Title ────────────────────────────
            case 3: {
                string title = readLine("  Enter title to search: ");
                lib.searchByTitle(title);
                cout << "  \n  Press Enter to continue...";
                cin.get();
                system("cls");
                break;
            }

            // ── 4. Display All Books ──────────────────────────
            case 4:
                lib.displayAllBooks();
                cout << "  \n  Press Enter to continue...";
                cin.get();
                system("cls");
                break;

            // ── 5. Alphabetical (BST) ─────────────────────────
            case 5:
                lib.displayAlphabetical();
                cout << "  Press Enter to continue...";
                cin.get();
                system("cls");
                break;

            // ── 6. Register Member ────────────────────────────
            case 6: {
                string name  = readLine("  Full Name : ");
                string email = readLine("  Email     : ");
                lib.addMember(name, email);
                system("cls");
                break;
            }

            // ── 7. Display All Members ────────────────────────
            case 7:
                lib.displayAllMembers();
                cout << "  Press Enter to continue...";
                cin.get();
                system("cls");
                break;

            // ── 8. Borrow Book ────────────────────────────────
            case 8: {
                int mid = readInt("  Member ID : ");
                int bid = readInt("  Book ID   : ");
                lib.borrowBook(mid, bid);
                system("cls");
                break;
            }

            // ── 9. Return Book ────────────────────────────────
            case 9: {
                int mid = readInt("  Member ID : ");
                int bid = readInt("  Book ID   : ");
                lib.returnBook(mid, bid);
                system("cls");
                break;
            }

            // ── 10. Borrow History (Stack) ────────────────────
            case 10: {
                int mid = readInt("  Member ID : ");
                lib.showHistory(mid);
                cout << "  Press Enter to continue...";
                cin.get();
                system("cls");
                break;
            }

            case 0:
                cout << "  Goodbye! Thank you for using Library MS.\n\n";
                break;

            default:
                cout << "  [Invalid] Please choose 0-10.\n";
        }

    } while (choice != 0);

    return 0;
}
