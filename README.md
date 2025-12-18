This project implements SocialNet, a command-line simulator for a simple social networking backend.
It supports user management, friendship connections, post creation, and querying relationships between users.
The goal is to demonstrate the use of Graphs (for users & friendships) and an AVL Tree (for posts) implemented from scratch.

How to Compile and Run:
A bash script run.sh is provided to simplify the compilation and execution process.

Prerequisites:
A C++ compiler that supports C++17 (like g++).

A Unix-like environment (Linux, macOS, or WSL on Windows) with bash.

Steps:
Make the script executable:
Open your terminal in the project directory and run the following command to give the script permission to execute:

chmod +x run.sh

Run the script:
Execute the script from your terminal:

./run.sh

The script will first compile main.cpp into an executable file named file_manager. If compilation is successful, it will automatically run the program. You can then start typing commands directly into the terminal.

Command Reference
The program accepts the following commands from standard input:

ADD_USER <username>: Adds a new user (case-insensitive).

ADD_FRIEND <user1> <user2>: Creates a bidirectional friendship.

LIST_FRIENDS <username>: Prints an alphabetically sorted list of friends.

SUGGEST_FRIENDS <username> <N>:	Recommends up to N friends-of-friends (ranked by mutual friends).

DEGREES_OF_SEPARATION <user1> <user2>: Prints the shortest friendship path length (BFS).

ADD_POST <username> "<post_content>": Adds a new post to the user’s AVL tree.

OUTPUT_POSTS <username> <N>: Prints the most recent N posts (or all if N = -1).
