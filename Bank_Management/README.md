# 🏦 Bank Management System (C++)

> An enterprise-grade, console-based **Bank Management System** developed in Object-Oriented C++. Designed to simulate real-world banking operations including admin authentication, account creation, funds transfer with receipt generation, transaction history tracking, PIN verification, and persistent file storage (`Bank.txt` & `Transaction.txt`).

---

## 🌟 Key Features & Capabilities
+---------------------------------------------------------------------------------------+
|                                SYSTEM CAPABILITIES                                    |
+----------------------+----------------------------------------------------------------+
| Feature              | Description                                                    |
+----------------------+----------------------------------------------------------------+
| 1.🔐 Admin Portal      | Secure login system with username/password & attempt limits.   |
| 2.💳 Account Ops       | Create, Search, Display, Balance Check, and Delete accounts.   |
| 3.💵 Deposit & Withdraw| Instant balance updates with validation checks on amounts.    |
| 4.💸 Funds Transfer    | Inter-account transfers with 4-digit PIN authentication & receipt|
| 5.📜 Transaction Logs  | Logs all transfers and displays detailed transfer history.     |
| 6.🔑 PIN Security      | Secure 4-digit PIN creation & password change workflow.        |
| 7.💾 Data Persistence  | Automatic load/save operations using flat text databases.      |
+----------------------+----------------------------------------------------------------+
---

## 🖥️ System Interface Preview

```text
=========================================
          ADMIN LOGIN
=========================================
Username : Lucifer
Password : ***

=========================================
          BANK MANAGEMENT
=========================================
1.  Create Account
2.  Deposit
3.  Withdraw
4.  Search Account
5.  Transfer
6.  Check Balance
7.  Change PIN
8.  Delete Account
9.  Display Account
10. Transaction History
11. Exit
-----------------------------------------
Enter Choice :
🛠️ Technical Concepts & Architecture
This project demonstrates core computer science principles and advanced C++ programming practices:
1. Object-Oriented Programming (OOP)
Encapsulation: Encloses account properties (Account class) and transaction data (Transaction class) while encapsulating domain logic within the Bank class.
Modular Design: Helper routines like findaccount(), duplicateaccount(), verifypin(), and getphone() keep business logic clean and maintainable.

2. Standard Template Library (STL) Data Structuresstd::unordered_map<int, Account>: High-performance $O(1)$ average time complexity for instant account lookup, insertion, and deletion by Account ID.std::vector<Transaction>: Dynamic sequence container used for storing and filtering transaction histories sequentially.
3. Database Persistence & File Handling (<fstream>)
Multi-Database Logging:

Bank.txt — Stores account credentials, balance, and security PINs.

Transaction.txt — Acts as a persistent transaction ledger.

Stream I/O: Stream reading/writing using std::ifstream and std::ofstream.

4. Input Validation & Security Measures
PIN Verification: Multi-attempt limit (max 3 attempts) for sensitive actions like PIN modification and funds transfer.

Phone Validation: Custom input loop validating exact 10-digit numeric phone numbers.

Amount Guard: Prevents negative deposits, zero values, or overdraft withdrawals exceeding available balance.

📊 Database Schema
Plaintext
       Bank.txt                           Transaction.txt
+------------------------+             +------------------------+
| Account Number         |             | Account Number         |
| Holder Name            |             | Transaction Type       |
| Mobile Number          |             | Amount                 |
| Address                |             | Balance After Txn      |
| Balance                |             +------------------------+
| Security PIN           |
+------------------------+
🔐 Default Admin Credentials
Username: Lucifer

Password: 666

💻 Installation & Compilation
Prerequisites
C++ Compiler (GCC, Clang, or MSVC) supporting C++11 or higher.

Quick Start Guide
Clone the Repository

Bash
git clone [https://github.com/krishsharma008/My-codes.git](https://github.com/krishsharma008/My-codes.git)
cd My-codes/Bank_Management
Compile the Code

Bash
g++ bank_management.cpp -o bank_management
Run the Executable

Linux / macOS:

Bash
./bank_management
Windows:

DOS
bank_management.exe
📁 Repository Structure
Bank_Management/
├── bank_management.cpp    # Primary C++ source code file
├── Bank.txt               # Main account database (Auto-generated)
├── Transaction.txt        # Transaction ledger database (Auto-generated)
└── README.md              # Project documentation
