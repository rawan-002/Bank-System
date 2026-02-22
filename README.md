# Bank Management System (OOP) 

A robust and feature-rich Console Application built with **C++** using **Object-Oriented Programming (OOP)** principles. This system simulates a real-world banking environment, including client management, user permissions, and currency exchange.

##  Key Features

###  Client Management
* **Core Actions:** Add, Delete, Update, and Find clients.
* **Transactions:** Deposit, Withdraw, and Total Balances.
* **Transfers:** Secure transfer between accounts with a dedicated **Transfer Log**.

###  User & Security
* **Login System:** Secure login with tiered permissions.
* **Manage Users:** Admin dashboard to add or modify system users and their access rights.
* **Login Register:** Tracks all login activities for security auditing.

###  Currency Exchange
* **Live-like Exchange:** View currency rates and find specific currencies.
* **Currency Calculator:** Built-in tool to convert amounts between different world currencies.

---

##  Architecture & OOP Principles
This project demonstrates advanced C++ concepts:
* **Encapsulation:** Using classes to group data and methods (e.g., `clsPerson`, `clsBankClient`).
* **Inheritance:** Leveraging base classes for shared functionality (e.g., `clsUser` inheriting from `clsPerson`).
* **Abstraction:** Simplifying complex logic through dedicated screen classes (e.g., `clsMainScreen`).
* **Static Methods:** Efficient utility functions within `clsString` and `clsInputValidate`.
* **File Handling:** Persistent data storage using `.txt` files for clients, users, and logs.



---

##  Project Structure
* **`clsMainScreen.h`**: The heart of the navigation system.
* **`clsBankClient.h`**: Manages all client-related data logic.
* **`clsCurrency.h`**: Handles currency data and conversion rates.
* **`clsInputValidate.h`**: A custom library to ensure all user inputs are safe and valid.

---

##  How to Run
1. Clone the repository:
   ```bash
   git clone [https://github.com/rawan-002/Bank-System.git](https://github.com/rawan-002/Bank-System.git)
