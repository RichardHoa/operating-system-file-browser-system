# C File Browser System

A high-performance, command-line interface (CLI) file browser system implemented entirely in **Raw C**. This project demonstrates low-level system programming by interacting directly with the operating system's file system APIs.

## 🚀 Features

The system supports the following standard terminal operations:

- `ls`: List all files and directories in the current path.
- `cd <path>`: Navigate between directories.
- `pwd`: Print the absolute path of the current working directory.
- `cp <source> <dest>`: Copy files or directories.
- `rm <path>`: Remove files or recursively delete directories.
- `mv <source> <dest>`: Move or rename files and folders.

## 🛠 Implementation Checklist

To ensure the project adheres to "Raw C" principles without relying on high-level abstractions or non-standard libraries, the following steps are prioritized:

- [ ] **Command Dispatcher**: Build a robust REPL (Read-Eval-Print Loop) to parse user input and map strings to function calls.
- [ ] **Environment State**: Implement a stable way to track the current working directory across function calls.
- [ ] **Directory Listing (`ls`)**: Use `dirent.h` and `sys/stat.h` to iterate through directory entries and retrieve file metadata.
- [ ] **Path Navigation (`cd`)**: Implement safe path resolution using `chdir()` and handle edge cases like `..` or absolute paths.
- [ ] **File I/O (`cp`)**: Implement copying by manually reading chunks from a source file descriptor and writing to a destination file descriptor using `read()` and `write()`.
- [ ] **File Manipulation (`mv`/`rm`)**: Use POSIX syscalls like `rename()`, `unlink()`, and `rmdir()`.
- [ ] **Recursive Operations**: Implement depth-first traversal for `cp -r` or `rm -rf` equivalents using recursion.

## ⚠️ Requirements

- **Strictly Raw C**: Must be implemented using only the Standard C Library (`libc`) and standard system headers (POSIX).
- **No Third-Party Libraries**: All logic for buffer management, string parsing, and file handling must be built from scratch.
- **Memory Management**: Manual allocation and deallocation (using `malloc`/`free`) with zero memory leaks.

## 📥 Getting Started

### Prerequisites
- GCC or any standard C compiler.
- POSIX-compliant environment (Linux, macOS, or WSL).

### Compilation
Compile the project using the following command:
```bash
gcc -Wall -Wextra -o file-browser main.c
```

### Execution
Run the browser:
```bash
./file-browser
```

## 📜 License
This project is open-source and available under the MIT License.
