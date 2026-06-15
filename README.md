# Library Management System 📚

A **terminal-based Library Management System** built in **C++** demonstrating practical implementation of core **Data Structures and Algorithms** including Linked Lists, Binary Search Trees, Hash Tables, and Stacks.

## Features ✨

### Book Management
- ✅ **Add Books** - Dynamically add new books to the catalog
- ✅ **Remove Books** - Delete books from the system
- ✅ **Search by Title** - O(log n) fast search using BST
- ✅ **Display All Books** - View complete catalog with details
- ✅ **Alphabetical Display** - Sort books by title using in-order BST traversal

### Member Management
- ✅ **Register Members** - Add new library members
- ✅ **Display All Members** - View all registered members and their borrow status
- ✅ **Borrow Limits** - Enforce maximum books per member (max 3)

### Borrowing & Returns
- ✅ **Borrow Books** - Members can borrow available books
- ✅ **Return Books** - Process book returns
- ✅ **Borrow History** - Track member's borrowing history using Stack (LIFO)

## Data Structures Used 🏗️

| Data Structure | Purpose | Time Complexity |
|---|---|---|
| **Singly Linked List** | Dynamic book catalog storage | O(1) insert, O(n) search |
| **Binary Search Tree (BST)** | Title-based indexing & alphabetical display | O(log n) avg search |
| **Hash Table** | Fast member lookup by ID | O(1) avg lookup |
| **Stack** | Member borrow history (LIFO) | O(1) push/pop |

## Screenshots 📸

### Main Menu
![Main Menu](images/1.png)

### Add Book
![Add Book](images/2.png)

### Display All Books
![Display All Books](images/3.png)

### Search by Title
![Search by Title](images/4.png)

### Display Alphabetically (BST)
![Alphabetical Display](images/5.png)

### Register Member
![Register Member](images/6.png)

### Display Members
![Display Members](images/7.png)

### Borrow Book
![Borrow Book](images/8.png)

### Return Book
![Return Book](images/9.png)

### View Borrow History
![Borrow History](images/10.png)

## Installation & Usage 🚀

### Prerequisites
- **C++ Compiler** (GCC, Clang, or MSVC)
- **Windows** (uses `system("cls")` for terminal clearing)

### Compilation

```bash
# Navigate to project directory
cd LibraryMS

# Compile using G++
g++ main.cpp -o main

# Run the program
./main
```

### Quick Start

1. Run the compiled executable: `./main`
2. Choose to load sample data (y/n)
3. Use the menu to:
   - Add/Remove books
   - Search for books
   - Register members
   - Borrow and return books
   - View borrowing history

## Project Structure 📁

```
LibraryMS/
├── README.md                 # Project documentation
├── LICENSE                   # MIT License
├── main.cpp                  # Main menu driver & logic
├── library.h                 # Core Library class
├── book.h                    # Book struct definition
├── member.h                  # Member struct definition
├── linked_list.h             # Linked List implementation
├── bst.h                     # Binary Search Tree implementation
├── hash_table.h              # Hash Table implementation
├── images/                   # Screenshots folder
│   ├── 1.png - 10.png       # Feature screenshots
└── .gitignore               # Git ignore file
```

## Key Implementation Details 🔧

### Book Storage (Linked List)
- Books prepended to list for O(1) insertion
- Dynamic memory allocation for flexibility
- Full deallocation in destructor

### Title Indexing (BST)
- Maintains alphabetical order of book titles
- Enables O(log n) title-based searching
- In-order traversal for sorted display

### Member Lookup (Hash Table)
- Hash function: `id % TABLE_SIZE`
- Collision resolution: Chaining
- O(1) average lookup for member queries

### Borrow History (Stack)
- LIFO (Last In First Out) structure
- Tracks complete borrowing history per member
- Maintains temporal order of borrowed books

## Sample Data 📊

The system comes with pre-loaded sample data:

**Books:**
- The C++ Programming Language
- Introduction to Algorithms
- Clean Code
- Design Patterns
- The Pragmatic Programmer
- Atomic Habits
- Thinking Fast and Slow

**Members:**
- Ali Hassan
- Sara Ahmed
- Omar Sheikh

## Time & Space Complexity Analysis ⏱️

| Operation | Data Structure | Complexity |
|---|---|---|
| Add Book | Linked List | O(1) |
| Remove Book | Linked List | O(n) |
| Search by Title | BST | O(log n) avg, O(n) worst |
| Display All (Sorted) | BST In-order | O(n) |
| Member Lookup | Hash Table | O(1) avg |
| Borrow History | Stack | O(n) where n = borrowed count |

## Features Highlights 💡

✨ **Clean Terminal UI** - Professional ASCII-based menu with clear formatting
✨ **Error Handling** - Validates all user inputs and edge cases
✨ **Borrowing Limits** - Enforces maximum books per member
✨ **Real-time Status** - Shows book availability and member borrow counts
✨ **User-Friendly** - Pause prompts before clearing screen for better readability

## Lessons Learned 🎓

- **Linked Lists** for dynamic, flexible data storage
- **BST** for maintaining sorted data with efficient search
- **Hash Tables** for constant-time lookups
- **Stacks** for temporal data like history tracking
- **Memory Management** in C++ (new, delete, destructors)
- **Terminal I/O** and user interaction design

## Future Enhancements 🔮

- 📌 File persistence (save/load data to disk)
- 📌 Due date tracking for borrowed books
- 📌 Fine calculation for overdue returns
- 📌 Book categories and advanced filtering
- 📌 GUI interface (Qt/wxWidgets)
- 📌 Database backend (SQLite)
- 📌 User authentication system

## Technical Specifications 🛠️

- **Language:** C++ (C++11 standard)
- **Paradigm:** Object-Oriented Programming
- **Platform:** Windows (portable to Linux/Mac with minor changes)
- **Compilation:** Header-only library design for simplicity

## License 📜

This project is licensed under the **MIT License** - see [LICENSE](LICENSE) file for details.

## Author 👨‍💻

**Muhammad Hassan**  
Data Structures & Algorithms - Term Project  
June 2026

## Contributing 🤝

Feel free to fork, enhance, and submit pull requests to improve this project!

## Support 💬

If you have questions or find issues, please open an issue in the GitHub repository.

---

**⭐ If you find this project helpful, please give it a star!**

