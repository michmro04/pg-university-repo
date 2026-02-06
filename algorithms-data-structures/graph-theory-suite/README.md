# 🕸️ Graph Theory Algorithms Suite

A comprehensive collection of graph algorithms implemented in C++ without using the Standard Template Library (STL). The project demonstrates manual memory management, custom data structure implementation, and optimization logic.

## 🧠 Key Features & Algorithms

### 1. Custom Data Structures
* **Dynamic Container (`Lista`)**: A manual implementation of a resizeable dynamic array (similar to `std::vector`) to manage memory efficiently.
    * Implements the **Rule of Three** (Destructor, Copy Constructor, Copy Assignment Operator) to prevent memory leaks and shallow copy errors.
* **Adjacency List**: Graphs are represented using an array of custom lists to optimize space complexity for sparse graphs.

### 2. Graph Algorithms
* **Graph Coloring**:
    * **Greedy Algorithm**: Assigns the first available color to nodes.
    * **LF (Largest-First) Algorithm**: Optimizes coloring by sorting vertices by degree before assignment.
* **Connectivity**:
    * **DFS (Depth-First Search)**: Used to calculate the number of connected components in the graph.
* **Analysis**:
    * **Degree Sequence**: Calculates and sorts node degrees.
    * **Graph Complement**: Computes the number of edges required to make the graph complete.

### 3. Sorting
* **MergeSort**: A custom implementation of the divide-and-conquer sorting algorithm used for sorting degree sequences and prioritizing nodes for the LF algorithm.

## 🛠️ Tech Stack
* **Language**: C++
* **Paradigm**: Object-Oriented Programming (OOP) with low-level memory manipulation.
* **Complexity**: Optimized for time limits common in algorithmic competitions.

## 🚀 Usage
The program accepts input from `stdin` containing multiple graph definitions.

**Input Format:**
1. Number of graphs.
2. For each graph:
    * Number of vertices ($V$).
    * For each vertex: Number of neighbors followed by neighbor indices.

**Output:**
* Degree sequence.
* Number of connected components.
* Coloring results (Greedy & LF).
* Number of edges in the complement graph.