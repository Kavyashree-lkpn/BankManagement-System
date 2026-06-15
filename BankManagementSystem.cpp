#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

class BankAccount {
private:
    int accountNumber;
    char name[50];
    double balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;
        cout << "Enter Account Holder Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Deposit Amount: ";
        cin >> balance;
        cout << "\nAccount Created Successfully!";
    }

    void displayAccount() const {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nAccount Holder : " << name;
        cout << "\nBalance Amount : " << fixed << setprecision(2) << balance;
    }

    void deposit(double amount) {
        balance += amount;
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "\nInsufficient balance! Withdrawal failed.";
        } else {
            balance -= amount;
            cout << "\n" << amount << " withdrawn successfully.";
        }
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }
};

void writeAccountToFile() {
    BankAccount account;
    ofstream outFile("bank_records.dat", ios::binary | ios::app);
    
    account.createAccount();
    outFile.write(reinterpret_cast<char*>(&account), sizeof(BankAccount));
    outFile.close();
}

void displayAccountFromFile(int accountNum) {
    BankAccount account;
    ifstream inFile("bank_records.dat", ios::binary);
    bool found = false;

    if (!inFile) {
        cout << "\nFile could not be opened!";
        return;
    }

    while (inFile.read(reinterpret_cast<char*>(&account), sizeof(BankAccount))) {
        if (account.getAccountNumber() == accountNum) {
            account.displayAccount();
            found = true;
            break;
        }
    }
    inFile.close();
    
    if (!found) {
        cout << "\nAccount number does not exist.";
    }
}

void updateAccountBalance(int accountNum, int actionType) {
    BankAccount account;
    fstream file("bank_records.dat", ios::binary | ios::in | ios::out);
    bool found = false;
    double amount;

    if (!file) {
        cout << "\nFile could not be opened!";
        return;
    }

    while (file.read(reinterpret_cast<char*>(&account), sizeof(BankAccount))) {
        if (account.getAccountNumber() == accountNum) {
            account.displayAccount();
            cout << "\n";
            
            if (actionType == 1) { 
                cout << "\nEnter the amount to deposit: ";
                cin >> amount;
                account.deposit(amount);
            } 
            else if (actionType == 2) { 
                cout << "\nEnter the amount to withdraw: ";
                cin >> amount;
                account.withdraw(amount);
            }
            int pos = -1 * static_cast<int>(sizeof(account));
            file.seekp(pos, ios::cur);
            file.write(reinterpret_cast<char*>(&account), sizeof(BankAccount));
            
            cout << "\nRecord updated successfully.";
            found = true;
            break;
        }
    }
    file.close();

    if (!found) {
        cout << "\nAccount number does not exist.";
    }
}

int main() {
    int choice;
    int accountNum;

    do {
        cout << "\n\n==============================";
        cout << "\n   BANK MANAGEMENT SYSTEM";
        cout << "\n==============================";
        cout << "\n1. Open New Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Balance Inquiry";
        cout << "\n5. Exit";
        cout << "\n\nSelect an option : ";
        cin >> choice;

        switch (choice) {
            case 1:
                writeAccountToFile();
                break;
            case 2:
                cout << "\nEnter Account Number: ";
                cin >> accountNum;
                updateAccountBalance(accountNum, 1);
                break;
            case 3:
                cout << "\nEnter Account Number: ";
                cin >> accountNum;
                updateAccountBalance(accountNum, 2);
                break;
            case 4:
                cout << "\nEnter Account Number: ";
                cin >> accountNum;
                displayAccountFromFile(accountNum);
                break;
            case 5:
                cout << "\nThank you for using the Bank Management System!";
                break;
            default:
                cout << "\nInvalid choice! Please select a valid option.";
        }
    } while (choice != 5);

    return 0;
}
