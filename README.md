# Library Management System (C++)

A beginner friendly console based **Library Management System** written in C++.
It is the kind of project used to practise classes, vectors, functions and the
standard input/output library.

## Features

| # | Feature | Description |
|---|---------|-------------|
| 1 | Add book | Add a new book with a title and an author |
| 2 | Display books | Show every book with its ID, title, author and status |
| 3 | Search book | Search by book ID, title or author |
| 4 | Issue book | Issue a book to a student |
| 5 | Return book | Mark an issued book as returned |
| 6 | Delete book | Remove a book that is not issued |
| 7 | Exit | Close the program |

## How it works

* `Book` stores the id, title, author, issue status and the student holding it.
* `Library` keeps all books in a `std::vector` and handles every operation.
* Books are stored in memory, so the list restarts empty each time the program runs.

## How to run

You only need a C++ compiler (g++, clang++ or MSVC).

```bash
# 1. Compile
g++ -std=c++17 -Wall -o library main.cpp

# 2. Run
./library
```

On Windows with MinGW: `g++ -std=c++17 -o library.exe main.cpp` then `library.exe`.

## Sample session

```
Enter your choice: 1
--- Add Book ---
Title  : Clean Code
Author : Robert C. Martin
Book added successfully with ID 1.

Enter your choice: 4
--- Issue Book ---
Enter book ID to issue: 1
Student name: Ravi
"Clean Code" issued to Ravi.

Enter your choice: 5
--- Return Book ---
Enter book ID to return: 1
"Clean Code" returned by Ravi.
```

## Ideas to extend

* Save books to a file so they survive a restart
* Fine calculation for late returns
* Separate student records and borrow history
* A login screen for librarian and student roles
