/*
 * Library Management System
 * A simple console based C++ project.
 *
 * Features:
 *   1. Add a book
 *   2. Display all books
 *   3. Search a book (by id / title / author)
 *   4. Issue a book to a student
 *   5. Return a book
 *   6. Delete a book
 *   7. Exit
 *
 * Compile: g++ -std=c++17 -Wall -o library main.cpp
 * Run:     ./library        (Windows: library.exe)
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>

using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool issued;
    string issuedTo;

    Book(int id, const string &title, const string &author)
        : id(id), title(title), author(author), issued(false), issuedTo("") {}
};

class Library {
private:
    vector<Book> books;
    int nextId;

    static string lower(string text) {
        for (char &c : text) {
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        }
        return text;
    }

    Book *findById(int id) {
        for (Book &book : books) {
            if (book.id == id) return &book;
        }
        return nullptr;
    }

public:
    static int readInt(const string &prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static string readLine(const string &prompt) {
        string value;
        cout << prompt;
        getline(cin, value);
        return value;
    }

    Library() : nextId(1) {}

    void addBook() {
        cout << "\n--- Add Book ---\n";
        string title = readLine("Title  : ");
        string author = readLine("Author : ");

        if (title.empty() || author.empty()) {
            cout << "Title and author cannot be empty.\n";
            return;
        }

        books.push_back(Book(nextId++, title, author));
        cout << "Book added successfully with ID " << books.back().id << ".\n";
    }

    void displayBooks() const {
        cout << "\n--- All Books (" << books.size() << ") ---\n";

        if (books.empty()) {
            cout << "No books in the library yet.\n";
            return;
        }

        cout << left << setw(5) << "ID"
             << setw(30) << "Title"
             << setw(22) << "Author"
             << setw(10) << "Status" << "\n";
        cout << string(67, '-') << "\n";

        for (const Book &book : books) {
            string status = book.issued ? "Issued" : "Available";
            cout << left << setw(5) << book.id
                 << setw(30) << book.title
                 << setw(22) << book.author
                 << setw(10) << status << "\n";
        }
    }

    void searchBook() const {
        cout << "\n--- Search Book ---\n";
        string keyword = lower(readLine("Enter id, title or author: "));

        if (keyword.empty()) {
            cout << "Nothing to search.\n";
            return;
        }

        bool found = false;
        for (const Book &book : books) {
            string idText = to_string(book.id);
            if (idText == keyword ||
                lower(book.title).find(keyword) != string::npos ||
                lower(book.author).find(keyword) != string::npos) {

                cout << "\nID     : " << book.id
                     << "\nTitle  : " << book.title
                     << "\nAuthor : " << book.author
                     << "\nStatus : " << (book.issued ? "Issued to " + book.issuedTo : "Available")
                     << "\n";
                found = true;
            }
        }

        if (!found) cout << "No matching book found.\n";
    }

    void issueBook() {
        cout << "\n--- Issue Book ---\n";
        if (books.empty()) {
            cout << "No books in the library yet.\n";
            return;
        }
        displayBooks();

        int id = readInt("Enter book ID to issue: ");
        Book *book = findById(id);

        if (book == nullptr) {
            cout << "Book with ID " << id << " not found.\n";
            return;
        }
        if (book->issued) {
            cout << "This book is already issued to " << book->issuedTo << ".\n";
            return;
        }

        string student = readLine("Student name: ");
        if (student.empty()) {
            cout << "Student name cannot be empty.\n";
            return;
        }

        book->issued = true;
        book->issuedTo = student;
        cout << "\"" << book->title << "\" issued to " << student << ".\n";
    }

    void returnBook() {
        cout << "\n--- Return Book ---\n";
        int id = readInt("Enter book ID to return: ");
        Book *book = findById(id);

        if (book == nullptr) {
            cout << "Book with ID " << id << " not found.\n";
            return;
        }
        if (!book->issued) {
            cout << "This book is not issued.\n";
            return;
        }

        cout << "\"" << book->title << "\" returned by " << book->issuedTo << ".\n";
        book->issued = false;
        book->issuedTo.clear();
    }

    void deleteBook() {
        cout << "\n--- Delete Book ---\n";
        int id = readInt("Enter book ID to delete: ");

        for (size_t i = 0; i < books.size(); ++i) {
            if (books[i].id == id) {
                if (books[i].issued) {
                    cout << "Cannot delete an issued book.\n";
                    return;
                }
                cout << "\"" << books[i].title << "\" deleted.\n";
                books.erase(books.begin() + static_cast<long>(i));
                return;
            }
        }

        cout << "Book with ID " << id << " not found.\n";
    }
};

void showMenu() {
    cout << "\n=================================\n"
         << "   LIBRARY MANAGEMENT SYSTEM\n"
         << "=================================\n"
         << " 1. Add Book\n"
         << " 2. Display All Books\n"
         << " 3. Search Book\n"
         << " 4. Issue Book\n"
         << " 5. Return Book\n"
         << " 6. Delete Book\n"
         << " 7. Exit\n"
         << "=================================\n";
}

int main() {
    Library library;
    int choice = 0;

    cout << "Welcome to the Library Management System\n";

    while (choice != 7) {
        showMenu();
        choice = Library::readInt("Enter your choice: ");

        switch (choice) {
            case 1: library.addBook();     break;
            case 2: library.displayBooks(); break;
            case 3: library.searchBook();  break;
            case 4: library.issueBook();   break;
            case 5: library.returnBook();  break;
            case 6: library.deleteBook();  break;
            case 7: cout << "\nThank you for using the Library Management System.\n"; break;
            default:
                cout << "Invalid choice. Please enter a number from 1 to 7.\n";
        }
    }

    return 0;
}
