#include <iostream>
#include <fstream>
using namespace std;

class BankAccount {
private:
    int accNo;
    string name;
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        ofstream file("bank.txt", ios::app);
        file << accNo << " " << name << " " << balance << endl;
        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void displayAccount() {
        ifstream file("bank.txt");

        int no;
        string nm;
        float bal;

        cout << "\nAccount No\tName\tBalance\n";
        cout << "---------------------------------\n";

        while (file >> no >> nm >> bal) {
            cout << no << "\t\t" << nm << "\t" << bal << endl;
        }

        file.close();
    }

    void deposit() {
        int searchNo;
        float amount;

        cout << "Enter Account Number: ";
        cin >> searchNo;

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        int no;
        string nm;
        float bal;
        bool found = false;

        while (file >> no >> nm >> bal) {
            if (no == searchNo) {
                bal += amount;
                found = true;
            }
            temp << no << " " << nm << " " << bal << endl;
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if (found)
            cout << "Amount Deposited Successfully!\n";
        else
            cout << "Account Not Found!\n";
    }

    void withdraw() {
        int searchNo;
        float amount;

        cout << "Enter Account Number: ";
        cin >> searchNo;

        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        int no;
        string nm;
        float bal;
        bool found = false;

        while (file >> no >> nm >> bal) {
            if (no == searchNo) {
                if (bal >= amount) {
                    bal -= amount;
                    found = true;
                } else {
                    cout << "Insufficient Balance!\n";
                }
            }
            temp << no << " " << nm << " " << bal << endl;
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if (found)
            cout << "Withdrawal Successful!\n";
    }

    void checkBalance() {
        int searchNo;

        cout << "Enter Account Number: ";
        cin >> searchNo;

        ifstream file("bank.txt");

        int no;
        string nm;
        float bal;
        bool found = false;

        while (file >> no >> nm >> bal) {
            if (no == searchNo) {
                cout << "\nCustomer: " << nm;
                cout << "\nCurrent Balance: " << bal << endl;
                found = true;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "Account Not Found!\n";
    }
};

int main() {
    BankAccount b;
    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: b.createAccount(); break;
            case 2: b.deposit(); break;
            case 3: b.withdraw(); break;
            case 4: b.checkBalance(); break;
            case 5: b.displayAccount(); break;
            case 6: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}