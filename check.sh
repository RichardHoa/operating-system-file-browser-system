#!/bin/bash

# Compile the program
echo "Compiling..."
gcc -Wall -Wextra -o file-browser main.c

# Check if compilation was successful
if [ $? -eq 0 ]; then
    echo "Compilation successful. Running memory leak check..."
    leaks -atExit -- ./file-browser
else
    echo "Compilation failed."
    exit 1
fi
