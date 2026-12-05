# BANKING MANAGEMENT SYSTEM
### README

## 1. Project Overview

A menu-driven Banking Management System developed in **C**, using structures, pointers, and singly linked lists.

The system allows users to create and manage bank accounts, perform deposits and withdrawals, maintain transaction histories, and save or load account records using binary file handling.

## 2. Features

- Create accounts with automatically generated account numbers and PINs.
- Update customer details.
- Delete accounts and their associated transaction histories.
- View individual account details or all registered accounts.
- Deposit and withdraw money with balance validation.
- Maintain a separate transaction history for every account.
- Display all transactions in chronological order.
- Save and load records using binary files.
- Save changes or exit without saving.

## 3. Data Structures and Design Decisions

### Singly Linked Lists

The project uses two levels of singly linked lists:

1. **Customer List:** Each customer is stored as a node in the main linked list.
2. **Transaction List:** Every customer maintains an independent linked list containing their transactions.

This allows customers to have a flexible number of transactions without requiring fixed-size arrays.

### Structures

**CUST (Customer)** stores:
- Account number and PIN.
- Name, address, phone number and email.
- Account type and balance.
- Date of birth and account opening date.
- Pointer to the customer's transaction list.
- Pointer to the next customer.

**TRAN (Transaction)** stores:
- Transaction ID and account number.
- Transaction type.
- Transaction amount and balance after the transaction.
- Timestamp.
- Pointer to the next transaction.

### Important Design Decisions

- Account numbers are generated as unique 8-digit numbers beginning with `1`.
- Transaction IDs are generated as unique 6-digit numbers.
- Every new account starts with an opening balance of **1000**, defined using `OPENING_BALANCE`.
- The opening balance is recorded as the first transaction.
- `NEW_ACCOUNT` is used internally to identify account creation; the stored opening transaction is classified as a `DEPOSIT`.
- Every successful deposit or withdrawal creates a transaction record.
- Withdrawals are permitted only when sufficient balance is available.
- A customer's PIN is displayed only when the account is created and is hidden in subsequent account displays.
- Deleting an account also frees all its associated transaction nodes.
- Transaction history is displayed chronologically by collecting transactions into a temporary sorted linked list. The original transaction lists remain unchanged.
- Pointer fields are excluded from binary file storage. Linked-list connections are reconstructed when records are loaded.
- `float` is used for balance and transaction amounts, while `long long` is used for account numbers and transaction IDs.
- The random number generator is seeded once using `srand()` in `main()`.

## 4. File Organisation and Function Reference

| File | Purpose |
|---|---|
| `bank.c` | Main function, menu handling and memory cleanup |
| `header.h` | Header files, macros, enums, structures and function declarations |
| `addAccount.c` | Account creation, ID generation and transaction creation |
| `search.c` | Account number validation and account authentication |
| `update.c` | Updating customer details |
| `transactions.c` | Deposit and withdrawal operations |
| `delete.c` | Account deletion and memory deallocation |
| `print.c` | Displaying accounts and transaction history |
| `save.c` | Binary file saving and loading |
| `validateInput.c` | Customer input validation |
| `makefile` | Compilation of the project |

### A. Account Management – `addAccount.c`

- **`generateAccNo()`** – Generates a random 8-digit account number and checks the customer list to ensure it is unique.
- **`generateTransID()`** – Generates a random 6-digit transaction ID and checks all customers' transaction lists for duplicates.
- **`addAccount()`** – Allocates a customer node, collects and validates details, assigns an account number and PIN, sets the opening balance and date, creates the first transaction, and appends the customer to the list.
- **`createTransaction()`** – Allocates a transaction node, handles opening deposits, regular deposits and withdrawals, validates the amount and available balance, updates the balance, records the resulting balance and timestamp, and appends the transaction to the customer's transaction list.

### B. Searching and Authentication – `search.c`

- **`validateAccNo()`** – Checks whether an account number falls within the permitted 8-digit range.
- **`searchAccount()`** – Traverses the customer list using the account number, requests the PIN, compares it using `strcmp()`, and returns the matching customer pointer only after successful authentication.

### C. Customer Updates – `update.c`

- **`updateAccount()`** – Authenticates the customer, displays an update menu, accepts the selected field's new value, validates it where applicable, and updates the corresponding structure member.

### D. Transactions – `transactions.c`

- **`deposit()`** – Authenticates the customer and calls `createTransaction()` with the deposit operation. Displays the updated balance after a successful transaction.
- **`withdraw()`** – Authenticates the customer and calls `createTransaction()` with the withdrawal operation. The transaction function checks the available balance before allowing the deduction.

### E. Account Deletion – `delete.c`

- **`deleteAccount()`** – Searches for the target customer using pointer traversal, adjusts the previous node's `next` pointer (or the head pointer when deleting the first node), frees every transaction belonging to that customer, and finally frees the customer node.

### F. Displaying Records – `print.c`

- **`viewAccount()`** – Authenticates the customer and displays their account details without revealing the PIN.
- **`viewAllAccounts()`** – Traverses the customer list, displays a summary of each account, and maintains a count of registered accounts.
- **`compareTimestamp()`** – Compares two transaction timestamp strings to determine their chronological order.
- **`addMiddle()`** – Inserts a transaction node into the correct position of a temporary sorted linked list by adjusting `next` pointers.
- **`viewAllTransactions()`** – Traverses every customer's transaction list, copies the transactions into a temporary list using sorted insertion, displays them chronologically, and frees the temporary list afterwards.

### G. File Handling – `save.c`

- **`countCust()`** – Traverses the customer list and returns the total number of customer nodes.
- **`countTrans()`** – Traverses a customer's transaction list and returns its transaction count.
- **`save()`** – Writes the customer count, customer data, transaction counts and transaction data into a temporary binary file. Pointer fields are excluded; after successful writing, the temporary file is renamed to the main data file.
- **`loadData()`** – Reads the saved counts and records, allocates customer and transaction nodes, restores their data, reconnects the linked lists and rebuilds the customer list.

### H. Input Validation – `validateInput.c`

- **`validateInput()`** – Uses a field-type parameter to select the appropriate validation rules. It checks names and addresses, verifies phone number and PIN formats, validates email domains, and checks date components, including leap years and valid calendar days.

### I. Main Program – `bank.c`

- **`main()`** – Seeds the random number generator, loads saved records, displays the menu, calls the selected operation, and releases all allocated customer and transaction memory when exiting.

## 5. Important C Concepts Applied

- **Structures:** Used to represent customers and transactions.
- **Enumerations (`enum`):** Used for account types, transaction types and validation field types.
- **Pointers:** Used to access and manipulate dynamically allocated structures.
- **Pointer-to-pointer:** Useful when modifying linked-list head pointers and passing pointers for modification.
- **Dynamic Memory Allocation:** `malloc()` allocates customer and transaction nodes, while `free()` releases them.
- **Singly Linked Lists:** Used for dynamically managing customers and their transactions.
- **String Handling:** Functions such as `strlen()`, `strcmp()`, `strcpy()` and `strchr()` are used for string operations.
- **Binary File Handling:** `fopen()`, `fread()` and `fwrite()` are used to load and save records.
- **Preprocessor Directives:** Header files and macros help organise declarations and constants.
- **Modular Programming:** Different operations are separated into individual source files.

## 6. Additional Libraries Learned

### `ctype.h`

Provides functions for testing and converting individual characters.

Functions used:

- `isalpha()` – Checks whether a character is an alphabetic letter.
- `isdigit()` – Checks whether a character is a digit.
- `isspace()` – Checks whether a character is whitespace.
- `tolower()` – Converts a character to lowercase.

These functions simplify character checking and input validation.

### `time.h`

Provides functions and data types for handling dates and time.

Functions and types used:

- `time()` – Obtains the current calendar time.
- `localtime()` – Converts it into local date and time components.
- `strftime()` – Formats date and time into a readable string.
- `time_t` and `struct tm` – Used to represent and access time information.

These are used to record account opening dates, transaction timestamps and validate dates of birth.

### `stdlib.h` – `rand()` and `srand()`

- `rand()` generates a pseudo-random integer between `0` and `RAND_MAX`.
- `srand()` initializes the random number generator using a seed.
- `srand((unsigned)time(NULL));` uses the current time as the seed, helping generate a different sequence of numbers across program runs.
- The seed is initialized only once, at the beginning of `main()`.

**In our project:** `rand()` is used to generate account numbers and transaction IDs. Each generated ID is checked against existing records to ensure uniqueness.

## 7. Compilation and Execution

Compile the project using GCC:

```bash
gcc -O0 validateInput.c addAccount.c search.c update.c transactions.c delete.c print.c save.c bank.c -o out
```

Run the program:

```bash
./out
```

Alternatively, use the provided Makefile:

```bash
make
./out
```

## 8. Conclusion

This project demonstrates the practical application of C programming concepts in developing a modular, menu-driven system.

It combines structures, pointers, dynamic memory allocation, linked lists, input validation, date and time handling, and binary file operations to manage customer accounts and their transaction records.
