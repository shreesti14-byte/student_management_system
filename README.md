# 🎓 Student Management System (C++)

A comprehensive, high-performance **Student Management System** written in modern C++ (C++17). This application demonstrates foundational Data Structures & Algorithms (DSA), Object-Oriented Programming (OOP) principles, file persistence, and interactive CLI management.

---

## ✨ Features

- 📝 **Student Information Management**: Add, update, view, and delete student profiles seamlessly.
- ⚡ **Dual Data Structure Indexing**:
  - **Doubly Linked List**: Dynamic sequential storage with sorting and filtering routines.
  - **Binary Search Tree (BST)**: Fast $O(\log N)$ searching and retrieval by Student ID.
- 📥 **Admission Queue System**: Process pending student admission applications using a FIFO Queue.
- ↩️ **Undo Functionality**: Multi-step action rollback using a LIFO Stack to safely restore previous states.
- 📊 **Analytics & Reporting**:
  - Find top-performing students (Class Topper).
  - Department-wise student aggregation and statistics.
  - Sort students by Name (Alphabetical) or Percentage (Descending).
- 💾 **File Persistence**: Automatic saving and loading of student data from `students_database.txt`.
- ⏱️ **Complexity Analysis Display**: Built-in interactive theoretical time and space complexity lookup.

---

## 🏗️ Architecture & Data Structures

| Module / Component | Data Structure / Concept | Primary Purpose |
| :--- | :--- | :--- |
| `Student` / `Person` | Inheritance & OOP | Model student profiles (ID, Name, Age, Email, Department, GPA/Percentage) |
| `StudentLinkedList` | Doubly Linked List | Main dynamic collection storing records with sorting algorithms |
| `StudentBST` | Binary Search Tree | High-speed ID-based search index ($O(\log N)$ average lookup) |
| `AdmissionQueue` | FIFO Queue | Queueing and processing new applicant registrations |
| `UndoStack` | LIFO Stack | Action tracking for undoing recent operations |
| `StudentManagementSystem` | Controller / Coordinator | Main system workflow, menu interaction, and File I/O |

---

## 🚀 Getting Started

### Prerequisites

- A C++ compiler supporting **C++17** standard (e.g., `g++` / GCC, Clang, or MSVC).
- Windows OS (to use `build.bat`) or Linux/macOS terminal.

### 🛠️ Compilation & Execution

#### On Windows (Using `build.bat`):
Simply double-click `build.bat` or run it from Command Prompt / PowerShell:
```cmd
build.bat
sms_app.exe
```

#### On Linux / macOS / Manual GCC:
```bash
g++ -std=c++17 -Wall -Wextra main.cpp Person.cpp Student.cpp StudentLinkedList.cpp StudentBST.cpp AdmissionQueue.cpp UndoStack.cpp Utils.cpp StudentManagementSystem.cpp -o sms_app

./sms_app
```

---

## ⏱️ Time & Space Complexity

| Operation | Best Case | Average Case | Worst Case | Space Complexity |
| :--- | :--- | :--- | :--- | :--- |
| **Search by ID (BST)** | $O(1)$ | $O(\log N)$ | $O(N)$ | $O(N)$ |
| **Insert Student** | $O(1)$ | $O(\log N)$ | $O(N)$ | $O(1)$ |
| **Delete Student** | $O(1)$ | $O(\log N)$ | $O(N)$ | $O(1)$ |
| **Sort Records** | $O(N \log N)$ | $O(N^2)$ | $O(N^2)$ | $O(N)$ |
| **Admission Queue Ops** | $O(1)$ | $O(1)$ | $O(1)$ | $O(K)$ |
| **Undo Stack Ops** | $O(1)$ | $O(1)$ | $O(1)$ | $O(M)$ |

---

## 📁 Directory Structure

```text
├── AdmissionQueue.h / .cpp       # FIFO Queue for student admissions
├── BSTNode.h                      # Node template/structure for BST
├── Node.h                         # Generic node for linked structures
├── Person.h / .cpp                # Base class for person entities
├── Student.h / .cpp               # Derived class for student entity
├── StudentBST.h / .cpp            # Binary Search Tree implementation
├── StudentLinkedList.h / .cpp     # Doubly Linked List implementation
├── StudentManagementSystem.h/.cpp # Main coordinator & UI menu
├── UndoStack.h / .cpp             # LIFO Stack for action undo
├── Utils.h / .cpp                 # Utility functions (validation, formatting)
├── main.cpp                       # Application entry point
├── build.bat                      # Build script for Windows
└── students_database.txt          # Persistent database storage file
```

---

## 📜 License

This project is open-source and available under the [MIT License](LICENSE).
