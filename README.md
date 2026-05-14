# Shortest Path Finder - Dijkstra's Algorithm

A complete C++ Design and Analysis of Algorithms (DAA) project that implements Dijkstra's Algorithm with a modern console UI, featuring a "Slate Light" theme and interactive popup simulations.

## 🚀 Features
- **Modern UI**: Custom "Slate Light" theme (White background, Dark text) with ANSI colors.
- **Interactive Popups**: Simulated dialog boxes for Welcome, Success, Error, and Exit.
- **Dijkstra Algorithm**: Implemented using a Min-Heap (Priority Queue) for optimal $O((V + E) \log V)$ time complexity.
- **Flexible Graphs**: Support for both manual input and a predefined sample city map.
- **Detailed Output**: Displays shortest paths using arrow notation and a full distance table.
- **Educational Screens**: Includes dedicated screens for Algorithm Complexity and Project Credits.

## 🛠️ Requirements
- A C++ compiler supporting C++17 or later (e.g., GCC/MinGW, Clang, or MSVC).
- A terminal that supports ANSI escape sequences (Modern Windows Terminal, PowerShell, or CMD).

## ⚡ How to Run

### Windows (Quick Start)
Double-click the `run.bat` file or run it via CMD:
```cmd
run.bat
```

### Manual Compilation
```bash
g++ -std=c++17 -o dijkstra main.cpp
./dijkstra
```

## 📂 File Structure
- `main.cpp`: The complete source code containing Graph logic, Dijkstra implementation, and UI classes.
- `run.bat`: A helper script for Windows users to compile and launch the app in one click.
- `README.md`: Project documentation and setup guide.

## 📊 Complexity
- **Time Complexity**: $O((V + E) \log V)$
- **Space Complexity**: $O(V + E)$
