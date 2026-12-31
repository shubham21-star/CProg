# Library Management System in C

A modular, menu-driven Library Management System built using standard C.

## Features

- Add, list, search, update and deactivate books
- Book inventory and low-stock reports
- Register, search, update and deactivate members
- Issue books, return books and renew loans
- Automatic 14-day due date
- Late return fine calculation (Rs. 5 per overdue day)
- Active loan and overdue reports
- Member loan history
- Dashboard, category, yearly and popular-book reports
- Binary-file persistence
- Data backup and CSV exports

## Requirements

- GCC compiler (MinGW-w64 on Windows is suitable)
- VS Code (optional)
- C11-compatible compiler

No third-party C libraries are required.

## Folder structure

```text
Library_Management_System_C/
├── include/
│   └── library.h
├── src/
│   ├── main.c
│   ├── menu.c
│   ├── utils.c
│   ├── storage.c
│   ├── books.c
│   ├── members.c
│   ├── loans.c
│   ├── reports.c
│   ├── backup.c
│   └── seed.c
├── data/
├── backups/
└── README.md
```

## Compile on Windows PowerShell

Run these commands from the project root:

```powershell
gcc -std=c11 -Wall -Wextra -I include src/*.c -o library.exe
.\library.exe
```

If your shell does not expand `src/*.c`, use:

```powershell
gcc -std=c11 -Wall -Wextra -I include src/main.c src/menu.c src/utils.c src/storage.c src/books.c src/members.c src/loans.c src/reports.c src/backup.c src/seed.c -o library.exe
```

## Compile on Linux or macOS

```bash
gcc -std=c11 -Wall -Wextra -I include src/*.c -o library
./library
```

## First run

1. Start the program.
2. Select `6. Insert demo data` to add 10 sample books and 5 sample members.
3. Open book management or member management to view records.
4. Issue a book using a member ID and book ID.
5. Return a book using its loan ID.
6. Use reports to review activity.

The application creates a `data` folder automatically. Do not delete this folder if you want to keep your records.

## Data files

- `data/books.dat`
- `data/members.dat`
- `data/loans.dat`
- `data/transactions.dat`

These are binary files written by the application. CSV export options create readable spreadsheet files in the project root.

## Business rules

- A member can hold up to five active loans.
- A standard loan period is 14 days.
- A loan can be renewed once or multiple times while it is not overdue; each renewal adds seven days.
- Fine is Rs. 5 per overdue day.
- A book or member with active loans cannot be deactivated.
- Deactivation preserves historical loan records.

## Important note

This is an educational console project. It uses local binary files and is intended for a single user on one computer. It is not a multi-user or production library database.
