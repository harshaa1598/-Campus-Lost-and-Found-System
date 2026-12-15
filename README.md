# Campus Lost & Found Management System

## Problem
Students can lose ID cards, books, bags, keys and other belongings around campus. This console-based C project keeps lost/found reports in one place and helps users search for possible matches.

## Features
- Register lost items
- Register found items
- Search by item name or category
- Smart matching by category and campus location
- Mark a found item as claimed
- Display a summary report
- Save records permanently in `items.txt`

## C concepts demonstrated
Arrays, strings, functions, pointers, structures, union, file handling (`FILE *`), and storage classes (`auto`, `register`, `static`, `extern`).

## Compile
Using GCC:
```bash
gcc main.c lost_module.c found_module.c search_module.c claim_module.c storage.c globals.c -o lostfound
```

## Run
macOS / Linux:
```bash
./lostfound
```
Windows (MinGW):
```bash
lostfound.exe
```

## Input note
For simplicity, enter names and locations without spaces. Use underscores, for example `Library_Block` or `Blue_Water_Bottle`.

## Four-member module split
1. Member 1: `lost_module.c` — lost item registration
2. Member 2: `found_module.c` — found item registration
3. Member 3: `search_module.c` — search and smart matching
4. Member 4: `claim_module.c` — claim handling and reports

Shared support files: `common.h`, `storage.c`, `globals.c`, `main.c`.

## Data file
The application creates `items.txt` automatically in the same folder when the first record is saved. Do not delete it if you want to retain records.

## Sample demo sequence
1. Choose 1 and report `Blue_Bottle`, category `Bottle`, location `Library_Block`.
2. Choose 2 and report `Blue_Bottle`, category `Bottle`, location `Library_Block`.
3. Choose 4 to see a possible match.
4. Choose 6 to see the report.
5. Choose 0 to exit.

## Limitations
This is an academic demonstration, not a production identity-verification system. A real claim should be checked by campus staff before an item is handed over.
