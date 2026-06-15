#include <iostream>
#include <fstream>
using namespace std;

class Library {
public:
    int bookID;
    string title, author;
    bool issued;

    void addBook() {
        ofstream file("library.txt", ios::app);

        cout << "Enter Book ID: ";
        cin >> bookID;

        cout << "Enter Title: ";
        cin >> title;

        cout << "Enter Author: ";
        cin >> author;

        issued = false;

        file << bookID << " " << title << " " << author << " " << issued << endl;
        file.close();

        cout << "Book Added Successfully!\n";
    }

    void displayBooks() {
        ifstream file("library.txt");

        int id, issue;
        string t, a;

        cout << "\nID\tTitle\tAuthor\tStatus\n";
        cout << "------------------------------------\n";

        while (file >> id >> t >> a >> issue) {
            cout << id << "\t" << t << "\t" << a
                 << "\t" << (issue ? "Issued" : "Available") << endl;
        }

        file.close();
    }

    void searchBook() {
        string key;
        bool found = false;

        cout << "Enter Title or Author: ";
        cin >> key;

        ifstream file("library.txt");

        int id, issue;
        string t, a;

        while (file >> id >> t >> a >> issue) {
            if (t == key || a == key) {
                cout << "\nBook Found\n";
                cout << "ID: " << id
                     << "\nTitle: " << t
                     << "\nAuthor: " << a
                     << "\nStatus: " << (issue ? "Issued" : "Available") << endl;
                found = true;
            }
        }

        file.close();

        if (!found)
            cout << "Book Not Found!\n";
    }

    void issueBook() {
        int searchID;
        bool found = false;

        cout << "Enter Book ID to Issue: ";
        cin >> searchID;

        ifstream file("library.txt");
        ofstream temp("temp.txt");

        int id, issue;
        string t, a;

        while (file >> id >> t >> a >> issue) {
            if (id == searchID && issue == 0) {
                issue = 1;
                found = true;
            }
            temp << id << " " << t << " " << a << " " << issue << endl;
        }

        file.close();
        temp.close();

        remove("library.txt");
        rename("temp.txt", "library.txt");

        if (found)
            cout << "Book Issued Successfully!\n";
        else
            cout << "Book Not Available!\n";
    }

    void returnBook() {
        int searchID;
        bool found = false;

        cout << "Enter Book ID to Return: ";
        cin >> searchID;

        ifstream file("library.txt");
        ofstream temp("temp.txt");

        int id, issue;
        string t, a;

        while (file >> id >> t >> a >> issue) {
            if (id == searchID && issue == 1) {
                issue = 0;
                found = true;
            }
            temp << id << " " << t << " " << a << " " << issue << endl;
        }

        file.close();
        temp.close();

        remove("library.txt");
        rename("temp.txt", "library.txt");

        if (found)
            cout << "Book Returned Successfully!\n";
        else
            cout << "Book Not Found or Already Available!\n";
    }
};

int main() {
    Library l;
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: l.addBook(); break;
            case 2: l.displayBooks(); break;
            case 3: l.searchBook(); break;
            case 4: l.issueBook(); break;
            case 5: l.returnBook(); break;
            case 6: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}