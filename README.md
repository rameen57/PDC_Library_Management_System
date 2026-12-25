# PDC Lab Project - Library Management System (Sequential | OpenMP | POSIX Threads)

**Parallel & Distributed Computing (PDC)** lab project from the University of Central Punjab.

A C-based **Library Management & Analytical System** that supports book/member/transaction operations and includes a compute-heavy benchmarking layer to compare **Sequential**, **OpenMP** and **POSIX Threads (pthreads)** execution on Ubuntu/GCC.

## Project team

- **Rida Fatima** (L1F23BSAI0091)
- **Rameen Babar** (L1F23BSAI0057)

- **Course:** Parallel & Distributed Computing (PDC)
- **Instructor:** Mam Khadija Moazzam
- **Institution:** University of Central Punjab, Faculty of Computing - BSAI
- **Target environment:** Ubuntu/Linux with GCC (OpenMP + pthreads)

## Repository contents

| File | Description |
|---|---|
| `library_pdc.c` | Complete C source code (C99/C11) |
| `library_pdc` | Prebuilt Linux x86-64 ELF executable (from the original zip; can be recompiled) |
| `PDC_Library_System_Performance_Report.docx` | Project report covering architecture, implementation and performance results |
| `README.md` | Setup and run instructions (this file) |

## Features

The program loads demo data (100 books, 20 members) and provides a menu with:

- **Books:** add book, view all books, search book, available books
- **Circulation:** borrow book, return book, sell book, books-sold report
- **Members:** add member, view all members, view transactions
- **PDC benchmarks:**
  - **12. Performance Analysis** - runs a heavy math popularity-score computation sequentially, with OpenMP (2 and 4 threads) and POSIX Threads (4 threads), prints time, speedup, efficiency, Amdahl's Law theoretical speedups and Top 5 books
  - **13. Parallel Book Search** - keyword search split across 4 POSIX threads

## Requirements

This project targets **Linux** (Ubuntu). On Windows, use **WSL 2 with Ubuntu** (recommended) or any Linux machine/VM.

- GCC with OpenMP (`libgomp`) and pthreads (included in `build-essential` on Ubuntu)
- Git
- Visual Studio Code (with the **WSL** extension when running on Windows)

> Native Windows compilation with MSVC/MinGW is not supported out of the box because the code uses `<pthread.h>`, `<unistd.h>`, `system("clear")` and OpenMP. Use WSL/Ubuntu.

## How to run in VS Code

### On Ubuntu/Linux

1. Install the compiler toolchain:

   ```bash
   sudo apt update
   sudo apt install -y build-essential git
   ```

2. Clone the repo and open it in VS Code:

   ```bash
   git clone https://github.com/rameen57/PDC_Library_Management_System.git
   cd PDC_Library_Management_System
   code .
   ```

3. Open the integrated terminal (`Ctrl+``) and compile:

   ```bash
   gcc -O2 -fopenmp -lpthread library_pdc.c -o library_pdc -lm
   ```

4. Run:

   ```bash
   ./library_pdc
   ```

5. Choose **12** from the menu for the Sequential/OpenMP/POSIX performance analysis or **13** for the parallel POSIX search. Choose **0** to exit.

### On Windows using WSL (Ubuntu) - recommended

1. In an **Administrator PowerShell**, install WSL and Ubuntu (once):

   ```powershell
   wsl --install -d Ubuntu
   ```

   Restart the computer if prompted, then open Ubuntu and create your Linux username/password.

2. Install the **WSL** extension for VS Code on Windows.

3. Open the Ubuntu terminal and run:

   ```bash
   sudo apt update
   sudo apt install -y build-essential git
   git clone https://github.com/rameen57/PDC_Library_Management_System.git
   cd PDC_Library_Management_System
   code .
   ```

   VS Code opens the project inside WSL. Then, in the VS Code terminal:

   ```bash
   gcc -O2 -fopenmp -lpthread library_pdc.c -o library_pdc -lm
   ./library_pdc
   ```

### Using the prebuilt binary (Linux only)

The original zip included a compiled Ubuntu x86-64 binary. On a compatible Linux system you can run it directly:

```bash
chmod +x library_pdc
./library_pdc
```

If it does not start (different CPU architecture or library version), recompile from source with the `gcc` command above.

## Menu reference

| Choice | Action |
|---|---|
| 1 | Add new book |
| 2 | View all books |
| 3 | Search book |
| 4 | Available books |
| 5 | Borrow book |
| 6 | Return book |
| 7 | Sell book |
| 8 | Books sold report |
| 9 | Add member |
| 10 | View all members |
| 11 | View transactions |
| 12 | Performance analysis (Sequential / OpenMP / POSIX) |
| 13 | Parallel book search (POSIX threads) |
| 0 | Exit |

## Project structure

```
PDC_Library_Management_System/
├── library_pdc.c                           # C source (OpenMP + pthreads)
├── library_pdc                             # prebuilt Linux x86-64 binary (original)
├── PDC_Library_System_Performance_Report.docx
└── README.md
```
