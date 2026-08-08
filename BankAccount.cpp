#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    string name;
    double balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;
        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        cout << "\nAccount created successfully!\n";
    }

    void deposit() {
        double amount;

        cout << "\nEnter deposit amount: ";
        cin >> amount;

        if (amount > 0) {
            balance += amount;
            cout << "Amount deposited successfully!\n";
            cout << "New Balance: " << balance << endl;
        } else {
            cout << "Invalid amount!\n";
        }
    }

    void withdraw() {
        double amount;

        cout << "\nEnter withdrawal amount: ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid amount!\n";
        }
        else if (amount > balance) {
            cout << "Insufficient balance!\n";
        }
        else {
            balance -= amount;
            cout << "Amount withdrawn successfully!\n";
            cout << "Remaining Balance: " << balance << endl;
        }
    }

    void showBalance() {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : Rs. " << balance << endl;
    }

    void saveToFile() {
        ofstream file("bank.txt");

        if (file.is_open()) {
            file << accountNumber << endl;
            file << name << endl;
            file << balance << endl;
            file.close();
        }
    }

    bool loadFromFile() {
        ifstream file("bank.txt");

        if (!file) {
            return false;
        }

        file >> accountNumber;
        file.ignore();
        getline(file, name);
        file >> balance;

        file.close();
        return true;
    }
};

int main() {
    BankAccount account;
    int choice;

    // Load previous account data
    bool accountExists = account.loadFromFile();

    do {
        cout << "\n================================";
        cout << "\n     BANK MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit";
        cout << "\n3. Withdraw";
        cout << "\n4. Check Balance";
        cout << "\n5. Exit";
        cout << "\n================================";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            account.createAccount();
            account.saveToFile();
            accountExists = true;
            break;

        case 2:
            if (accountExists) {
                account.deposit();
                account.saveToFile();
            } else {
                cout << "\nPlease create an account first!\n";
            }
            break;

        case 3:
            if (accountExists) {
                account.withdraw();
                account.saveToFile();
            } else {
                cout << "\nPlease create an account first!\n";
            }
            break;

        case 4:
            if (accountExists) {
                account.showBalance();
            } else {
                cout << "\nPlease create an account first!\n";
            }
            break;

        case 5:
            cout << "\nThank you for using Bank Management System!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}