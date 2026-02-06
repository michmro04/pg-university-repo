# 🔷 Hex Game Logic & Pathfinding

This project implements the core logic and winner detection algorithms for the strategy board game "Hex". It was designed to solve algorithmic problems involving graph traversal and custom data structure implementation within strict memory and time constraints.

## 🧠 Algorithmic Concepts
* **Graph Traversal (DFS/BFS)**: The `traverse_the_board` function implements a flooding algorithm using a custom stack/queue to determine if a player has connected two opposite sides of the board.
* **Custom Data Structures**: Instead of using `std::list` or `std::vector`, the project features a manual implementation of a **Singly Linked List** (`struct List`, `struct Node`) to manage the "to-visit" queue, optimizing for specific memory usage.
* **Memory Management**: The `Board` class strictly adheres to the **Rule of Three** (Destructor, Copy Constructor, Copy Assignment Operator) to ensure deep copying of the dynamic 2D board array (`char**`) and prevent memory leaks.

## 🛠️ Tech Stack
* **Language**: C++
* **Input/Output**: Parsers raw text input (ASCII representation of the hexagonal grid) from `stdin`.

## 🔍 Key Functions
* `is_game_over`: Validates the board state and initiates the pathfinding algorithm.
* `traverse_the_board`: The core engine that navigates the hexagonal grid (6 neighbors logic) to find a winning path.
* `is_board_correct`: Validates game rules (e.g., ensuring the number of turns taken by Red and Blue is balanced).

## 🚀 Usage
The program runs as a console application accepting standard input. It parses a textual representation of the board followed by commands.

**Example Command Flow:**
1.  Input Board Layout (ASCII).
2.  Command: `IS_GAME_OVER`
3.  Output: `YES RED` / `NO`