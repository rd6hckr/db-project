# C Binary Database Manager

A lightweight, high-performance CLI tool written in C to manage an employee database using a custom binary file format. This project demonstrates low-level file I/O, memory management, and data serialization.

## Features
- **Custom Binary Format**: Implements a specific header with magic number validation.
- **Memory Efficient**: Uses dynamic memory allocation (`malloc`, `realloc`) with zero leaks (verified by Valgrind).
- **Endianness Safe**: Uses Network Byte Order (Big Endian) for cross-platform file compatibility.
- **CRUD Operations**: Create new databases, add records, and list entries.

## Project Structure
- `src/`: Source code (`.c` files).
- `include/`: Header files (`.h`).
- `bin/`: Compiled executable.
- `obj/`: Compiled object files.

- **Remove an employee**:
  ```bash
  ./bin/dbview -f data.db -r "John Doe"

  Update hours:

  Bash

  ./bin/dbview -f data.db -u "John Doe,50"

## Getting Started

### Prerequisites
- GCC compiler
- Make

### Installation & Build
1. Clone the repository:
   ```bash
   git clone <your-repo-link>
   cd db-project

Usage
Create a new database:

Bash

./bin/dbview -n -f data.db
Add an employee:

Bash

./bin/dbview -f data.db -a "John Doe,123 Street,40"
List all employees:

Bash

./bin/dbview -f data.db -l
Development
To run a full test suite with dummy data:

Bash

make run
License
MIT