# Bank Management Application (C++)

A console-based **Bank Management Application** built in C++ using
Object-Oriented Programming and persistent binary file storage. Simulates
core banking operations with PIN-based account security.

## Features

- 🏦 Open a new account (auto-generated account number, starting at 1001)
- 💰 Deposit money
- 💸 Withdraw money (with insufficient-balance protection)
- 🔍 Balance enquiry
- 📄 View full account details
- 📋 Display all accounts (summary view, no PIN needed)
- ❌ Close an account
- 🔒 Every sensitive operation (deposit, withdraw, balance check, details,
  close) requires the account's 4-digit PIN
- 💾 All data persists between runs in `accounts.dat`

## OOP Concepts Used

- **Encapsulation** — all account fields (`accNo`, `name`, `pin`, `balance`,
  etc.) are `private`; access is only through public member functions
- **Class-based design** — the `Account` class models a real bank account
  and owns all logic for depositing, withdrawing, and displaying itself
- **Data validation** — input validation and PIN checks live inside the
  class/functions that use them, not scattered across `main()`

## Tech Stack

- **Language:** C++ (C++17)
- **Storage:** Binary file I/O (`fstream`) — fixed-size `Account` records
  allow fast random-access updates
- **Interface:** Console / terminal, menu-driven

## Project Structure

```
bank-management-application/
├── main.cpp        # Source code
├── README.md        # Documentation
└── .gitignore        # Ignores compiled binaries and data file
```

## How to Compile & Run

You need a C++ compiler installed (GCC/g++, Clang, or MSVC).

### Linux / macOS / WSL
```bash
g++ main.cpp -o bank_management
./bank_management
```

### Windows (MinGW)
```bash
g++ main.cpp -o bank_management.exe
bank_management.exe
```

### VS Code
1. Install the **C/C++ Extension Pack**.
2. Install a compiler (MinGW on Windows; g++/clang usually pre-installed on
   macOS/Linux).
3. Open the project folder, open a terminal, and run the compile command
   above.

### Online (no installation)
Paste `main.cpp` into [OnlineGDB](https://www.onlinegdb.com/online_c++_compiler)
or [Replit](https://replit.com/) and run it in the browser terminal.

## Usage

```
============================================
         BANK MANAGEMENT APPLICATION
============================================
1. Open New Account
2. Deposit
3. Withdraw
4. Balance Enquiry
5. Display Account Details
6. Display All Accounts
7. Close Account
8. Exit
============================================
Enter your choice (1-8):
```

When you open a new account, note down the **Account Number** and the
**PIN** you set — you'll need both for every future transaction on that
account.

## How Data Persistence & Security Work

- Each account is stored as a fixed-size binary `Account` struct/object in
  `accounts.dat`.
- **Deposit/Withdraw** locate the record's exact byte position and rewrite
  only that record in place (`seekp`) — fast and doesn't touch other
  accounts.
- **Close Account** rewrites the file excluding the closed record.
- **PIN protection**: every operation that reveals or changes balance
  requires the correct 4-digit PIN; a wrong PIN denies access without
  revealing account details.

> Note: This is an educational project. PINs are stored in plain form in
> the binary file, which is fine for learning file handling and OOP, but
> is **not** how PINs should be stored in a real banking system (which
> would use hashing/encryption and a real database).

## License

Free to use for learning and academic purposes.
