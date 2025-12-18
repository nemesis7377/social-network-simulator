#!/bin/bash
echo "Compiling main.cpp..."
g++ main.cpp -std=c++17 -o file_manager
if [ $? -eq 0 ]; then
    echo "Compilation successful. Running the program..."
    echo "You can now enter commands like 'ADD_USER username1', 'ADD_FRIEND u1 u2', etc."
    ./file_manager
else
    echo "Compilation failed. Please check for errors in main.cpp."
fi