#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    int quantity;

    void addBook() {
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        cout << "Enter Quantity: ";
        cin >> quantity;

        ofstream file("books.txt", ios::app);

        file << id << "|"
             << title << "|"
             << author << "|"
             << quantity << endl;

        file.close();

        cout << "\nBook Added Successfully!\n";
    }

    void displayBooks() {
        ifstream file("books.txt");

        string line;

        cout << "\n========== BOOK LIST ==========\n";

        while (getline(file, line)) {
            cout << line << endl;
        }

        file.close();
    }

    void searchBook() {
        int searchId;
        bool found = false;

        cout << "Enter Book ID to Search: ";
        cin >> searchId;

        ifstream file("books.txt");

        string line;

        while (getline(file, line)) {

            int pos = line.find("|");
            int bookId = stoi(line.substr(0, pos));

            if (bookId == searchId) {
                cout << "\nBook Found:\n";
                cout << line << endl;
                found = true;
                break;
            }
        }

        file.close();

        if (!found) {
            cout << "Book Not Found!\n";
        }
    }

    void deleteBook() {
        int deleteId;
        bool found = false;

        cout << "Enter Book ID to Delete: ";
        cin >> deleteId;

        ifstream file("books.txt");
        ofstream temp("temp.txt");

        string line;

        while (getline(file, line)) {

            int pos = line.find("|");
            int bookId = stoi(line.substr(0, pos));

            if (bookId != deleteId) {
                temp << line << endl;
            }
            else {
                found = true;
            }
        }

        file.close();
        temp.close();

        remove("books.txt");
        rename("temp.txt", "books.txt");

        if (found) {
            cout << "Book Deleted Successfully!\n";
        }
        else {
            cout << "Book Not Found!\n";
        }
    }
};

void menu() {

    cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========";
    cout << "\n1. Add Book";
    cout << "\n2. Display Books";
    cout << "\n3. Search Book";
    cout << "\n4. Delete Book";
    cout << "\n5. Exit";
    cout << "\nEnter Choice: ";
}

int main() {

    Book b;

    int choice;

    do {

        menu();
        cin >> choice;

        switch (choice) {

        case 1:
            b.addBook();
            break;

        case 2:
            b.displayBooks();
            break;

        case 3:
            b.searchBook();
            break;

        case 4:
            b.deleteBook();
            break;

        case 5:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}
