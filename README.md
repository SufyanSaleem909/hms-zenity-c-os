# Hospital Management System (Zenity + C)

## 📌 Project Overview
This project is a **Hospital Management System (HMS)** developed as an **Operating Systems lab project** using the **C programming language** and **Zenity** for graphical user interaction.

The system demonstrates core OS concepts such as **process control, file handling, inter-process communication (IPC)** using files, and basic **data structures and algorithms**, all integrated into a user-friendly GUI built with Zenity dialogs.

---

## 🎯 Objectives
- Demonstrate Operating Systems concepts through a practical application
- Implement process control using `system()` calls
- Use file I/O for persistent data storage
- Apply basic sorting and searching algorithms
- Provide a GUI using Zenity dialogs instead of console I/O

---

## 🛠️ Technologies Used
- C Programming Language
- Zenity (GUI dialogs)
- Linux OS
- File I/O
- system() calls

---

## 👤 System Features

### 🔐 Admin Authentication
- Login using Zenity entry dialogs
- Hardcoded credentials:
  - **Username:** admin
  - **Password:** 1234
- Invalid login attempts show error messages

---

### 💊 Medicine Management (CRUD)
- Add Medicine
- Remove Medicine
- View Medicines (Alphabetically Sorted)
- Search Medicines by Name

All medicine data is stored persistently in:


---

### 🧾 Billing System
- Select medicine and quantity
- Check stock availability
- Calculate total bill
- Update medicine stock
- Record sales in:


If stock is insufficient, the system alerts the user.

---

### ⚠️ Low Stock Alert
- Automatically detects medicines with quantity ≤ 5
- Displays alerts using Zenity list dialogs

---

## ⚙️ Internal Working

### Process Control
- Zenity dialogs are launched using `system()` calls
- Demonstrates process spawning and execution

### File-Based IPC
- Temporary text files are used to exchange data between Zenity dialogs and C logic
- All temporary files are deleted after use

### Algorithms Used
- Sorting: Alphabetical sorting of medicines by name
- Searching: Substring-based search in medicine names

---

## 🔁 Program Flow
1. Admin Login
2. Main Menu (Zenity list)
3. CRUD Operations / Billing / Alerts
4. Data stored in text files
5. Exit

---

## ✅ Expected Results
- Fully GUI-based interaction using Zenity
- Persistent data storage across executions
- Accurate billing and stock updates
- Proper low-stock alerts
- Clear demonstration of OS concepts

---

## ▶️ How to Run

### Prerequisites
- Linux OS
- Zenity installed
```bash
sudo apt install zenity


