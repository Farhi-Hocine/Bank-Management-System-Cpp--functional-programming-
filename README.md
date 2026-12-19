
# Bank Management System – C++

### A console-based banking application built with structured programming, reusable functions, and file handling.

## Overview

This project is a C++ console application that simulates basic banking operations and client management.

It allows users to manage client accounts, perform financial transactions, and maintain client information through persistent text-file storage.

The application uses a menu-driven interface to provide access to its different functionalities.

## Features

### 1. Client Management
- Display all registered clients.
- Add new client accounts.
- Delete existing client accounts.
- Update client information.
- Search for clients using account numbers.
- Prevent duplicate account numbers.

### 2. Banking Transactions
- Deposit money into client accounts.
- Withdraw money from client accounts.
- Check individual account balances.
- Display all clients' balances.
- Calculate the total balance across all accounts.
- Confirm transactions before execution.
- Prevent withdrawals exceeding the available balance.

### 3. File Handling
- Store client information in a text file.
- Load client records when performing operations.
- Add new client records to the file.
- Update and delete records through file rewriting.
- Convert between structured client records and text representations.

## Technical Implementation

### Structures and Enumerations

- `sClient`: Stores account number, PIN code, name, phone number, and account balance.
- `enMenuOptions`: Defines the main menu operations.
- `enTransactionOptions`: Defines available banking transactions.

### Data Management
- Uses `vector<sClient>` to manage client records in memory.
- Uses text files for persistent data storage.
- Uses custom functions to convert records into text lines and back.

### Modular Programming

The application is divided into small, reusable functions, each responsible for a specific operation.

Examples include:
- `FindClientByAccountNumber()`
- `ReadNewClient()`
- `ConvertRecordToLine()`
- `ConvertLineToRecord()`
- `SaveClientsToFile()`
- `LoadClientsDataFromFile()`
- `DepositByAccountNumber()`

This structure improves readability and separates different application responsibilities.

## Key Programming Concepts

- Structured programming.
- Functions and function overloading.
- Structures and enumerations.
- Vectors and dynamic collections.
- File input and output using `fstream`.
- String manipulation and parsing.
- Searching and updating records.
- Menu-driven application design.
- Data persistence.

---

**Language:** C++

**Libraries:** `<iostream>`, `<fstream>`, `<string>`, `<vector>`, `<iomanip>`

**Custom Dependency:** `MyStringLib.h`

**Storage:** Text File (`Clients_Lists.txt`)
