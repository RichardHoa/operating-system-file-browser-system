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
