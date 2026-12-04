# Library Management System in C

A modular, menu-driven command-line application built in C to manage book inventory and library records efficiently.

## Features
- Add Books: Store new book records including Book ID, Title, Author, and availability status.
- Search Records: Look up books quickly by ID or title using linear search techniques.
- View All Books: Display the complete formatted list of available and issued books.
- Issue & Return Management: Update book availability status and track issued records.
- Delete Records: Remove outdated or damaged book entries from the system.

## Concepts & Data Structures Used
- C Structures (struct) for modeling book records
- Arrays and modular functions for clean, maintainable code
- Loops, conditional logic, and input validation

## How to Compile and Run
1. Clone or download this repository:
  
   git clone https://github.com/bytebyankit/Library-Management-System-C.git
   
2. Compile the C source file using GCC:
  
   gcc library.c -o library
   
3. Run the executable:
  
   ./library
