<div align="center">

# Data Structures and Algorithms

**A Comprehensive Collection of Core Data Structures, Algorithmic Paradigms, and Semester Lab Implementations in C++ (GCC / Visual Studio Code / Standard STL)**

[![Language: C++](https://img.shields.io/badge/Language-C++17_%2F_C++20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Compiler: GCC](https://img.shields.io/badge/Compiler-GCC_(MinGW--w64)-A42E2B?style=for-the-badge&logo=gnu&logoColor=white)](https://gcc.gnu.org/)
[![IDE: VS Code](https://img.shields.io/badge/IDE-Visual_Studio_Code-007ACC?style=for-the-badge&logo=visualstudiocode&logoColor=white)](https://code.visualstudio.com/)
[![IDE: Visual Studio 2022](https://img.shields.io/badge/IDE-Visual_Studio_2022-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com/)
[![License: MIT](https://img.shields.io/badge/License-MIT-28A745?style=for-the-badge)](LICENSE)

[**Topics Covered**](#topics-covered) • [**Repository Structure**](#repository-structure) • [**Build and Execution**](#build-and-execution) • [**Complexity Reference**](#complexity-reference)

</div>

---

## Overview

This repository houses complete, from-scratch implementations of fundamental and advanced **Data Structures and Algorithms (DSA)** developed for university semester coursework, practical lab evaluations, and problem-solving practice. Each module focuses on clean memory management, modular design, and optimal time and space complexity.

---

## Topics Covered

| Module | Category | Key Implementations |
| :--- | :--- | :--- |
| **01** | **Arrays & Matrices** | Dynamic Arrays, 2D Matrices, Sparse Matrix Representation, Sliding Window, Two-Pointer Techniques |
| **02** | **Linked Lists** | Singly Linked List, Doubly Linked List, Circular Linked List, Reversal, Cycle Detection |
| **03** | **Stacks** | Array-Based Stack, Linked-List Stack, Infix to Postfix/Prefix Conversion, Postfix Evaluation, Balanced Parentheses |
| **04** | **Queues** | Linear Queue, Circular Queue, Double-Ended Queue (Deque), Priority Queue |
| **05** | **Recursion & Backtracking** | Tail/Non-Tail Recursion, Tower of Hanoi, N-Queens, Rat in a Maze, Subset Generation |
| **06** | **Searching Algorithms** | Linear Search, Iterative & Recursive Binary Search, Ternary Search, Interpolation Search |
| **07** | **Sorting Algorithms** | Bubble Sort, Selection Sort, Insertion Sort, Merge Sort, Quick Sort, Heap Sort, Counting & Radix Sort |
| **08** | **Trees** | Binary Tree, Binary Search Tree (BST), AVL Tree (Rotations & Balancing), Preorder/Inorder/Postorder/Level-Order Traversals |
| **09** | **Heaps & Hashing** | Min-Heap, Max-Heap, Heapify, Priority Queues, Hash Tables, Chaining, Open Addressing (Linear/Quadratic Probing) |
| **10** | **Graphs** | Adjacency Matrix & List, Breadth-First Search (BFS), Depth-First Search (DFS), Dijkstra's Shortest Path, Prim's & Kruskal's MST |

---

## Repository Structure

```text
data-structures-and-algorithms/
├── 01-Arrays-and-Strings/
├── 02-Linked-Lists/
├── 03-Stacks/
├── 04-Queues/
├── 05-Recursion-and-Backtracking/
├── 06-Searching-Algorithms/
├── 07-Sorting-Algorithms/
├── 08-Trees-BST-AVL/
├── 09-Heaps-and-Hashing/
├── 10-Graphs/
└── README.md
```

---

## Build and Execution

### 1. Clone the Repository
```bash
git clone https://github.com/YOUR-USERNAME/YOUR-REPO-NAME.git
cd YOUR-REPO-NAME
```

### 2. Compile and Run via GCC (MinGW / Linux / macOS)
```bash
g++ -std=c++17 path/to/source_file.cpp -o main
./main
```

### 3. Run in Visual Studio 2022 / VS Code
* **VS Code:** Open the root directory, install the **C/C++ Extension** and **Code Runner**, and press `Ctrl + Alt + N` on any `.cpp` file.
* **Visual Studio 2022:** Create an Empty C++ Console Project, add the target `.cpp` file under **Source Files**, and build with `Ctrl + F5`.

---

## Complexity Reference

| Data Structure | Access (Avg) | Search (Avg) | Insertion (Avg) | Deletion (Avg) | Space Complexity |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Array** | `O(1)` | `O(n)` | `O(n)` | `O(n)` | `O(n)` |
| **Singly Linked List** | `O(n)` | `O(n)` | `O(1)` | `O(1)` | `O(n)` |
| **Stack / Queue** | `O(n)` | `O(n)` | `O(1)` | `O(1)` | `O(n)` |
| **Binary Search Tree** | `O(log n)` | `O(log n)` | `O(log n)` | `O(log n)` | `O(n)` |
| **AVL Tree** | `O(log n)` | `O(log n)` | `O(log n)` | `O(log n)` | `O(n)` |
| **Hash Table** | `N/A` | `O(1)` | `O(1)` | `O(1)` | `O(n)` |
| **Binary Heap** | `N/A` | `O(n)` | `O(log n)` | `O(log n)` | `O(n)` |

---

## License

Distributed under the MIT License. Maintained for academic reference and computer science coursework.
