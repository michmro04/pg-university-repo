# 🧮 Reverse Polish Notation (RPN) Calculator

A robust expression parser and calculator that converts standard infix notation (e.g., `(2+2)*2`) into Postfix/RPN notation using a custom stack implementation, and then evaluates the result.

## ⚙️ Core Mechanics

### 1. Shunting-Yard Logic
The project implements a variation of Dijkstra's **Shunting-Yard algorithm** to parse mathematical expressions. It handles operator precedence and associativity to correctly reorder terms for evaluation.

### 2. Custom Data Structures
Instead of `std::stack` or `std::queue`, I implemented a custom **Doubly Linked List** class (`Lista`) that functions as both:
* **LIFO Stack**: Used for holding operators during conversion and operands during evaluation.
* **FIFO Queue**: Used for the output buffer.
* **Memory Management**: The class features a custom destructor to traverse nodes and free memory (`delete`), preventing leaks.

### 3. Advanced Operations
Beyond basic arithmetic, the calculator supports:
* **Logic**: `IF` (conditional logic in math expressions).
* **Functions**: `MIN`, `MAX` (N-ary functions).
* **Unary Operators**: `N` (Negation).

## 🛠️ Tech Stack
* **Language**: C++
* **Concepts**: Parsing, Stacks, Queues, Linked Lists, Pointers.

## 🚀 Usage
The program accepts input defining the number of test cases, followed by the expressions.
Input ends with a `.` character.

**Example Flow:**
1.  **Input (Infix):** `2 + 2 * 2 .`
2.  **Internal Conversion (RPN):** `2 2 2 * +`
3.  **Output (Result):** `6`