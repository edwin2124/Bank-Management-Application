/*
    Bank Management Application
    ----------------------------
    A console-based C++ application that simulates core banking operations
    using Object-Oriented Programming and binary file handling for
    persistent, PIN-protected customer records.

    Features:
      1. Open New Account
      2. Deposit
      3. Withdraw
      4. Balance Enquiry
      5. Display Account Details
      6. Display All Accounts
      7. Close Account
      8. Exit

    OOP concepts used:
      - Encapsulation (private data members, public interface)
      - Class-based design (Account class models a bank account)
      - Data validation inside member functions

    Security:
      - Each account is protected by a 4-digit PIN.
      - PIN is required for deposit, withdrawal, balance enquiry,
        viewing details, and closing an account.

    Compile:  g++ main.cpp -o bank_management
    Run:      ./bank_management       (Linux/Mac)
              bank_management.exe     (Windows)
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <limits>

using namespace std;

const char* FILENAME = "accounts.dat";

// ---------- Account Class (OOP) ----------
class Account {
private:
    int accNo;
    char name[50];
    char pin[5];      // 4-digit PIN + null terminator
    char accType[15]; // "Savings" / "Current"
    double balance;

public:
    // ---- Input methods ----
    void openAccount(int newAccNo) {
        accNo = newAccNo;
        cin.ignore();

        cout << "Enter Account Holder Name: ";
        cin.getline(name, 50);

        cout << "Set a 4-digit PIN: ";
        cin.getline(pin, 5);

        cout << "Enter Account Type (Savings/Current): ";
        cin.getline(accType, 15);

        cout << "Enter Initial Deposit Amount: ";
        cin >> balance;
        while (cin.fail() || balance < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid amount. Enter Initial Deposit Amount: ";
            cin >> balance;
        }
    }

    // ---- Getters ----
    int getAccNo() const { return accNo; }
    string getName() const { return string(name); }
    double getBalance() const { return balance; }

    bool verifyPin(const string &enteredPin) const {
        return enteredPin == string(pin);
    }

    // ---- Core banking operations ----
    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount > balance) return false; // insufficient funds
        balance -= amount;
        return true;
    }

    // ---- Display ----
    void display() const {
        cout << left
             << setw(10) << accNo
             << setw(20) << name
             << setw(12) << accType
             << fixed << setprecision(2) << setw(12) << balance << endl;
    }

    void displayDetailed() const {
        cout << "\n----------------------------------------\n";
        cout << "Account Number : " << accNo << endl;
        cout << "Account Holder : " << name << endl;
        cout << "Account Type   : " << accType << endl;
        cout << fixed << setprecision(2);
        cout << "Balance        : Rs. " << balance << endl;
        cout << "----------------------------------------\n";
    }

    static void printHeader() {
        cout << left
             << setw(10) << "AccNo"
             << setw(20) << "Name"
             << setw(12) << "Type"
             << setw(12) << "Balance" << endl;
        cout << string(54, '-') << endl;
    }
};

// ---------- Utility Functions ----------

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int generateNextAccNo() {
    ifstream file(FILENAME, ios::binary);
    if (!file) return 1001; // starting account number

    Account acc;
    int maxAcc = 1000;
    while (file.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        if (acc.getAccNo() > maxAcc) maxAcc = acc.getAccNo();
    }
    file.close();
    return maxAcc + 1;
}

bool findAccount(int accNo, Account &result, streampos &pos) {
    ifstream file(FILENAME, ios::binary);
    if (!file) return false;

    Account acc;
    while (file.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        if (acc.getAccNo() == accNo) {
            result = acc;
            pos = file.tellg() - static_cast<streamoff>(sizeof(Account));
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Prompts for PIN and verifies it against the given account.
// Returns true if PIN is correct.
bool authenticate(const Account &acc) {
    string enteredPin;
    cout << "Enter 4-digit PIN: ";
    cin >> enteredPin;

    if (!acc.verifyPin(enteredPin)) {
        cout << "Incorrect PIN! Access denied.\n";
        return false;
    }
    return true;
}

// ---------- Core Banking Operations ----------

void openNewAccount() {
    Account acc;
    int newAccNo = generateNextAccNo();

    cout << "\nYour new Account Number is: " << newAccNo << endl;
    acc.openAccount(newAccNo);

    ofstream file(FILENAME, ios::binary | ios::app);
    if (!file) {
        cout << "Error opening file!\n";
        return;
    }
    file.write(reinterpret_cast<char*>(&acc), sizeof(Account));
    file.close();

    cout << "\nAccount created successfully! Please remember your Account Number and PIN.\n";
}

void depositMoney() {
    int accNo;
    cout << "\nEnter Account Number: ";
    cin >> accNo;
    if (cin.fail()) { clearInputBuffer(); cout << "Invalid input.\n"; return; }

    Account acc;
    streampos pos;
    if (!findAccount(accNo, acc, pos)) {
        cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    double amount;
    cout << "Enter amount to deposit: ";
    cin >> amount;
    if (cin.fail() || amount <= 0) {
        clearInputBuffer();
        cout << "Invalid amount.\n";
        return;
    }

    acc.deposit(amount);

    fstream file(FILENAME, ios::binary | ios::in | ios::out);
    file.seekp(pos);
    file.write(reinterpret_cast<char*>(&acc), sizeof(Account));
    file.close();

    cout << fixed << setprecision(2);
    cout << "\nDeposit successful! New Balance: Rs. " << acc.getBalance() << endl;
}

void withdrawMoney() {
    int accNo;
    cout << "\nEnter Account Number: ";
    cin >> accNo;
    if (cin.fail()) { clearInputBuffer(); cout << "Invalid input.\n"; return; }

    Account acc;
    streampos pos;
    if (!findAccount(accNo, acc, pos)) {
        cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    double amount;
    cout << "Enter amount to withdraw: ";
    cin >> amount;
    if (cin.fail() || amount <= 0) {
        clearInputBuffer();
        cout << "Invalid amount.\n";
        return;
    }

    if (!acc.withdraw(amount)) {
        cout << "Insufficient balance! Current balance: Rs. "
             << fixed << setprecision(2) << acc.getBalance() << endl;
        return;
    }

    fstream file(FILENAME, ios::binary | ios::in | ios::out);
    file.seekp(pos);
    file.write(reinterpret_cast<char*>(&acc), sizeof(Account));
    file.close();

    cout << fixed << setprecision(2);
    cout << "\nWithdrawal successful! New Balance: Rs. " << acc.getBalance() << endl;
}

void checkBalance() {
    int accNo;
    cout << "\nEnter Account Number: ";
    cin >> accNo;
    if (cin.fail()) { clearInputBuffer(); cout << "Invalid input.\n"; return; }

    Account acc;
    streampos pos;
    if (!findAccount(accNo, acc, pos)) {
        cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    cout << fixed << setprecision(2);
    cout << "\nCurrent Balance: Rs. " << acc.getBalance() << endl;
}

void displayAccountDetails() {
    int accNo;
    cout << "\nEnter Account Number: ";
    cin >> accNo;
    if (cin.fail()) { clearInputBuffer(); cout << "Invalid input.\n"; return; }

    Account acc;
    streampos pos;
    if (!findAccount(accNo, acc, pos)) {
        cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    acc.displayDetailed();
}

void displayAllAccounts() {
    ifstream file(FILENAME, ios::binary);
    if (!file) {
        cout << "\nNo accounts found.\n";
        return;
    }

    Account acc;
    bool any = false;

    cout << "\nAll Accounts (names & balances only, no PIN required):\n";
    Account::printHeader();

    while (file.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        acc.display();
        any = true;
    }
    file.close();

    if (!any) cout << "No accounts found.\n";
}

void closeAccount() {
    int accNo;
    cout << "\nEnter Account Number to close: ";
    cin >> accNo;
    if (cin.fail()) { clearInputBuffer(); cout << "Invalid input.\n"; return; }

    Account target;
    streampos pos;
    if (!findAccount(accNo, target, pos)) {
        cout << "Account not found.\n";
        return;
    }

    if (!authenticate(target)) return;

    ifstream file(FILENAME, ios::binary);
    ofstream temp("temp.dat", ios::binary);
    Account acc;

    while (file.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        if (acc.getAccNo() == accNo) continue; // skip -> deletes it
        temp.write(reinterpret_cast<char*>(&acc), sizeof(Account));
    }
    file.close();
    temp.close();

    remove(FILENAME);
    rename("temp.dat", FILENAME);

    cout << "\nAccount closed successfully.\n";
}

// ---------- Menu ----------

void showMenu() {
    cout << "\n============================================\n";
    cout << "         BANK MANAGEMENT APPLICATION\n";
    cout << "============================================\n";
    cout << "1. Open New Account\n";
    cout << "2. Deposit\n";
    cout << "3. Withdraw\n";
    cout << "4. Balance Enquiry\n";
    cout << "5. Display Account Details\n";
    cout << "6. Display All Accounts\n";
    cout << "7. Close Account\n";
    cout << "8. Exit\n";
    cout << "============================================\n";
    cout << "Enter your choice (1-8): ";
}

int main() {
    int choice;

    do {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            clearInputBuffer();
            cout << "Invalid input! Please enter a number between 1 and 8.\n";
            continue;
        }

        switch (choice) {
            case 1: openNewAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: displayAccountDetails(); break;
            case 6: displayAllAccounts(); break;
            case 7: closeAccount(); break;
            case 8: cout << "\nExiting... Thank you for banking with us!\n"; break;
            default: cout << "\nInvalid choice! Please select between 1 and 8.\n";
        }

        if (choice != 8) pause();

    } while (choice != 8);

    return 0;
}
