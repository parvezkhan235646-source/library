# Library Management System in C

## Project Overview
This is a console-based Library Management System developed using the C programming language. It helps manage books, issue books to students, return books, maintain issue records, and calculate fines.

## Features
- Add new books
- Display all books
- Search books by Book ID
- Sort books by Book ID
- Issue books to students
- Return issued books
- Display issue records
- Calculate fine automatically
- Validate issue and return dates
- Maintain book availability status

## Data Structures and Concepts Used
- **Structures:** To store book, issue, and date information.
- **Singly Linked List:** To manage book and issue records dynamically.
- **Pointers:** To connect and manage linked list nodes.
- **Dynamic Memory Allocation:** Using `malloc()` and `free()`.
- **Linear Search:** To find books using Book ID.
- **Bubble Sort:** To sort books by Book ID.

## Fine Calculation
- First 7 days: No fine.
- After 7 days: ₹5 per extra day.
- Fine is calculated using the issue date and return date.

## Technologies Used
- C Programming
- GCC Compiler
- Visual Studio Code
- Git and GitHub

## How to Run

1. Clone this repository.
2. Open the project folder in VS Code.
3. Compile the program:

```bash
gcc dsaproject.c -o dsaproject
```

4. Run the program:

**Windows:**
```bash
.\dsaproject.exe
```

**Linux/macOS:**
```bash
./dsaproject
```

## Project Status
Completed – Basic Library Management System.