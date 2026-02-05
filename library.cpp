#include <iostream>
#include <vector>
#include <string>
#include <limits> // Used for clearing input buffer

using namespace std;

// --- CLASS DEFINITIONS ---
// (These are the same as before, just solid logic)

class Book {
public:
    string title;
    string author;
    string isbn;
    bool isAvailable;

    Book(string t, string a, string i) {
        title = t;
        author = a;
        isbn = i;
        isAvailable = true; 
    }

    void displayBook() {
        cout << "   [ISBN: " << isbn << "] " << title << " by " << author;
        if (isAvailable) cout << " (Available)" << endl;
        else cout << " (Checked Out)" << endl;
    }
};

class User {
public:
    string name;
    int userId;
    vector<string> borrowedBooks;

    User(string n, int id) : name(n), userId(id) {}

    void showUser() {
        cout << "   [ID: " << userId << "] " << name << endl;
    }
};

class Library {
private:
    vector<Book> books;
    vector<User> users;

public:
    void addBook() {
        string t, a, i;
        cout << "Enter Book Title: ";
        cin.ignore(); 
        getline(cin, t); // getline allows spaces in names
        cout << "Enter Author: ";
        getline(cin, a);
        cout << "Enter ISBN: ";
        cin >> i;

        Book newBook(t, a, i);
        books.push_back(newBook);
        cout << "-> Book added successfully!" << endl;
    }

    void addUser() {
        string n;
        int id;
        cout << "Enter User Name: ";
        cin.ignore();
        getline(cin, n);
        cout << "Enter User ID (number): ";
        cin >> id;

        User newUser(n, id);
        users.push_back(newUser);
        cout << "-> User added successfully!" << endl;
    }

    void searchBook() {
        string query;
        cout << "Enter Title or ISBN to search: ";
        cin.ignore();
        getline(cin, query);

        bool found = false;
        for (auto &b : books) {
            if (b.title == query || b.isbn == query) {
                b.displayBook();
                found = true;
            }
        }
        if (!found) cout << "-> No books found." << endl;
    }

    void borrowBook() {
        int uid;
        string isbn;
        cout << "Enter User ID: ";
        cin >> uid;
        cout << "Enter Book ISBN: ";
        cin >> isbn;

        // Find User
        int userIdx = -1;
        for(int i=0; i<users.size(); i++) {
            if(users[i].userId == uid) { userIdx = i; break; }
        }
        if(userIdx == -1) { cout << "-> Error: User not found." << endl; return; }

        // Find Book
        for(auto &b : books) {
            if(b.isbn == isbn) {
                if(b.isAvailable) {
                    b.isAvailable = false;
                    users[userIdx].borrowedBooks.push_back(isbn);
                    cout << "-> Success: Book borrowed!" << endl;
                    return;
                } else {
                    cout << "-> Error: Book is already borrowed." << endl;
                    return;
                }
            }
        }
        cout << "-> Error: Book not found." << endl;
    }

    void returnBook() {
        string isbn;
        cout << "Enter Book ISBN to return: ";
        cin >> isbn;

        for(auto &b : books) {
            if(b.isbn == isbn) {
                b.isAvailable = true;
                cout << "-> Success: Book returned." << endl;
                return;
            }
        }
        cout << "-> Error: Book not found." << endl;
    }
    
    // Helper to see all data (useful for testing)
    void showAll() {
        cout << "\n--- ALL BOOKS ---" << endl;
        if(books.empty()) cout << "No books." << endl;
        for(auto &b : books) b.displayBook();
        
        cout << "\n--- ALL USERS ---" << endl;
        if(users.empty()) cout << "No users." << endl;
        for(auto &u : users) u.showUser();
    }
};

// --- MAIN MENU ---
int main() {
    Library myLib;
    int choice;

    // Pre-loading some data so you don't have to type it every time you test
    // You can remove these 3 lines if you want it totally empty at start.
    // myLib.addBook(); // (We commented this out to keep it fully dynamic)

    while(true) {
        cout << "\n=== LIBRARY MENU ===" << endl;
        cout << "1. Add New Book" << endl;
        cout << "2. Add New User" << endl;
        cout << "3. Search for Book" << endl;
        cout << "4. Borrow Book" << endl;
        cout << "5. Return Book" << endl;
        cout << "6. Show All Data" << endl;
        cout << "7. Exit" << endl;
        cout << "Select option: ";
        cin >> choice;

        // Validation for bad input (like typing a letter instead of a number)
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch(choice) {
            case 1: myLib.addBook(); break;
            case 2: myLib.addUser(); break;
            case 3: myLib.searchBook(); break;
            case 4: myLib.borrowBook(); break;
            case 5: myLib.returnBook(); break;
            case 6: myLib.showAll(); break;
            case 7: 
                cout << "Exiting system. Goodbye!" << endl;
                return 0;
            default: cout << "Invalid option, try again." << endl;
        }
    }
}