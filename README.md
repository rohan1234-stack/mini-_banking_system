# Mini Banking System with Transaction Log

## 📌 Problem Statement

This project is a console-based Mini Banking System developed in C. It allows users to create bank accounts, perform deposits and withdrawals, search for accounts, and maintain a transaction log. The system uses file handling to store account details and transaction history so that data persists between program runs.

---

## 🚀 Features

* Create account (Account Number, Name, Balance)
* Deposit money
* Withdraw money (with insufficient balance check)
* Prevent negative balance
* Search account by Account Number
* View account summary
* Save accounts in file
* Maintain transaction log file
* Display last 5 transactions for an account

---

## 🏗️ Technologies Used

* C Programming
* File Handling
* GCC Compiler
* Emscripten (for WebAssembly)
* GitHub Pages (for hosting)

---

## 📂 Files in Project

* `main.c` → Source code
* `accounts.txt` → Stores account data
* `transactions.txt` → Stores transaction history
* `index.html` → Web version of program
* `index.js` → Generated JavaScript
* `index.wasm` → WebAssembly file

---

## 📄 File Format

### accounts.txt

```
1001,Suresh,5000.00
1002,Ravi,3000.00
```

### transactions.txt

```
1001,CREATE,5000.00,2026-03-25 10:00:00
1001,DEPOSIT,1000.00,2026-03-25 10:30:00
1001,WITHDRAW,500.00,2026-03-25 11:00:00
```

---

## ⚙️ How to Run

### ▶️ Run using GCC

```
gcc main.c -o banking
./banking
```

---

### 🌐 Run in Browser (Emscripten)

```
emcc main.c -o index.html
```

---

## 🔗 GitHub Repository

(Add your GitHub repo link here)

---

## 🌍 Live Hosted Link

(Add your GitHub Pages link here)

---

## 🧪 Sample Test Cases

| TC No | Scenario                | Expected Result              |
| ----- | ----------------------- | ---------------------------- |
| 1     | Create account          | Account created successfully |
| 2     | Deposit money           | Balance updated              |
| 3     | Withdraw valid amount   | Balance reduced              |
| 4     | Withdraw excess amount  | Error shown                  |
| 5     | Search existing account | Details displayed            |
| 6     | Search invalid account  | Not found message            |
| 7     | View transactions       | Last 5 displayed             |

---

## ⚠️ Error Handling

* Duplicate account numbers are not allowed
* Negative or zero amounts are rejected
* Withdrawal exceeding balance is prevented
* Invalid account search handled
* File not found handled safely

---

## 🤖 AI Usage Declaration

AI tools were used for guidance in structuring the project, designing functions, and preparing documentation. All logic was verified and tested manually.

---

## 🎯 Conclusion

This project demonstrates the use of C programming concepts such as structures, file handling, input validation, and menu-driven programming. It simulates a basic banking system with transaction tracking and helps in understanding real-world application development.

---

## 👤 Author

ROHAN KONDURU(25BCE1744)
