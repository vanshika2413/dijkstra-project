/**
 * ============================================================================
 * TITLE:        Shortest Path Finder using Dijkstra's Algorithm
 * AUTHOR:       [Student Name Placeholder]
 * ROLL NUMBER:  [Roll Number Placeholder]
 * BRANCH:       [Branch Name Placeholder]
 * DATE:         April 2026
 * SUBJECT:      Design and Analysis of Algorithms (DAA)
 * 
 * ALGORITHM:    Dijkstra's Single-Source Shortest Path Algorithm
 * COMPLEXITY:   Time: O((V + E) log V) using Min-Heap (Priority Queue)
 *               Space: O(V + E) for Adjacency List, O(V) for distances
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <algorithm>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Infinity representation for algorithm
const int INF = numeric_limits<int>::max();

// ============================================================================
// ANSI ESCAPE CODES FOR THEMING
// ============================================================================
// We assume system("color F0") handles the Slate Light base (White BG, Black FG)
const string RESET       = "\033[0m";
const string BOLD        = "\033[1m";
// On a white background, darker text colors read best.
const string TXT_SLATE   = "\033[30m";      // Dark Slate Black
const string TXT_CYAN    = "\033[36m";      // Teal/Cyan accents
const string TXT_GREEN   = "\033[32m";      // Success green
const string TXT_YELLOW  = "\033[33m";      // Yellow/Orange for numbers
const string TXT_RED     = "\033[31m";      // Error red

// ============================================================================
// FORWARD DECLARATIONS
// ============================================================================
void clearScreen();
void pauseEnter();
int getValidInt();

// ============================================================================
// GRAPH CLASS
// ============================================================================
class Graph {
private:
    int numNodes;
    bool isDirected;
    vector<vector<pair<int, int>>> adjList;

public:
    Graph(int nodes, bool directed = false) : numNodes(nodes), isDirected(directed) {
        adjList.resize(nodes);
    }
    
    void addEdge(int u, int v, int weight) {
        if (u < 0 || u >= numNodes || v < 0 || v >= numNodes) return;
        adjList[u].push_back({v, weight});
        if (!isDirected) {
            adjList[v].push_back({u, weight});
        }
    }

    int getNumNodes() const { return numNodes; }
    const vector<vector<pair<int, int>>>& getAdjList() const { return adjList; }
    
    void printAdjacencyList() const {
        cout << "\n  " << BOLD << TXT_CYAN << "--- Adjacency List ---" << RESET << "\n";
        for (int i = 0; i < numNodes; i++) {
            cout << "  Node " << BOLD << i << RESET << " -> ";
            if (adjList[i].empty()) {
                cout << "[None]\n";
                continue;
            }
            for (auto edge : adjList[i]) {
                cout << "[" << edge.first << ": " << TXT_YELLOW << edge.second << RESET << "] ";
            }
            cout << "\n";
        }
        cout << "\n";
    }
};

// ============================================================================
// DIJKSTRA ALGORITHM LOGIC CLASS
// ============================================================================
class Dijkstra {
public:
    // Returns pair containing: 1. Vector of distances, 2. Vector of parents
    static pair<vector<int>, vector<int>> run(const Graph& graph, int src) {
        int n = graph.getNumNodes();
        vector<int> dist(n, INF);
        vector<int> parent(n, -1);
        
        // Min-heap priority queue: stores {distance, node}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        dist[src] = 0;
        pq.push({0, src});
        
        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            
            // Optimization: ignore older pairs in pq if we already found a shorter path
            if (d > dist[u]) continue;
            
            for (auto neighbor : graph.getAdjList()[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;
                
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
        return {dist, parent};
    }
    
    // Helper to extract path from parent array
    static vector<int> getPath(const vector<int>& parent, int dest) {
        vector<int> path;
        for (int v = dest; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

// ============================================================================
// UI CLASS (MENUS AND POPUPS)
// ============================================================================
class UI {
public:
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

    static void setupConsole() {
#ifdef _WIN32
        // Set console output and input codepage to UTF-8 to handle box-drawing characters
        SetConsoleOutputCP(65001); // 65001 is the code page for UTF-8
        SetConsoleCP(65001);

        // Enable Virtual Terminal Processing for ANSI colors on Windows
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        if (hOut != INVALID_HANDLE_VALUE) {
            GetConsoleMode(hOut, &dwMode);
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
        // Set Slate Light theme globally natively (creates the white background)
        system("color F0");
#endif
    }
    
    static void showWelcomePopup() {
        clearScreen();
        cout << "\n\n";
        cout << BOLD << TXT_CYAN;
        cout << "   ╔════════════════════════════════════╗\n";
        cout << "   ║   Welcome to Shortest Path Finder  ║\n";
        cout << "   ║   Dijkstra's Algorithm  |  DAA Lab ║\n";
        cout << "   ║   Press ENTER to continue...       ║\n";
        cout << "   ╚════════════════════════════════════╝\n";
        cout << RESET;
        pauseEnter();
    }
    
    static void showErrorPopup(const string& msg) {
        cout << "\n";
        cout << BOLD << TXT_RED;
        cout << "   ╔═════════════════════════════════════╗\n";
        cout << "   ║  ⚠  Invalid Input!                  ║\n";
        cout << "   ║  " << left << setw(31) << msg << "║\n";
        cout << "   ║  [OK - Press ENTER]                 ║\n";
        cout << "   ╚═════════════════════════════════════╝\n";
        cout << RESET;
        pauseEnter();
    }
    
    static void showSuccessPopup(int distance) {
        cout << "\n";
        cout << BOLD << TXT_GREEN;
        cout << "   ╔═════════════════════════════════════╗\n";
        cout << "   ║  ✓  Path Found Successfully!        ║\n";
        cout << "   ║  Source -> Destination: " << left << setw(12) << (to_string(distance) + " units") << "║\n";
        cout << "   ║  Press ENTER to see details...      ║\n";
        cout << "   ╚═════════════════════════════════════╝\n";
        cout << RESET;
        pauseEnter();
    }
    
    static void showNoPathPopup() {
        cout << "\n";
        cout << BOLD << TXT_RED;
        cout << "   ╔═════════════════════════════════════╗\n";
        cout << "   ║  ✗  No Path Exists!                 ║\n";
        cout << "   ║  Node is unreachable from           ║\n";
        cout << "   ║  the selected source.               ║\n";
        cout << "   ║  [OK - Press ENTER]                 ║\n";
        cout << "   ╚═════════════════════════════════════╝\n";
        cout << RESET;
        pauseEnter();
    }
    
    static bool showExitConfirmation() {
        cout << "\n";
        cout << BOLD << TXT_CYAN;
        cout << "   ╔═══════════════════════════════════╗\n";
        cout << "   ║  Are you sure you want to         ║\n";
        cout << "   ║  exit the application?            ║\n";
        cout << "   ║  [Y] Yes     [N] No               ║\n";
        cout << "   ╚═══════════════════════════════════╝\n";
        cout << RESET << "   Choice: ";
        
        string choice;
        getline(cin, choice);
        return (choice == "Y" || choice == "y");
    }

    static void showComplexityCard() {
        clearScreen();
        cout << "\n\n";
        cout << BOLD << TXT_CYAN;
        cout << "   ╔═════════════════════════════════════════════════════════╗\n";
        cout << "   ║ " << TXT_YELLOW << "           ALGORITHM COMPLEXITY & INFORMATION" << TXT_CYAN << "            ║\n";
        cout << "   ╠═════════════════════════════════════════════════════════╣\n";
        cout << "   ║                                                         ║\n";
        cout << "   ║  " << RESET << BOLD << "Time Complexity:" << TXT_CYAN << "  O((V + E) log V)                   ║\n";
        cout << "   ║  " << RESET << BOLD << "Space Complexity:" << TXT_CYAN << " O(V + E)                           ║\n";
        cout << "   ║                                                         ║\n";
        cout << "   ║  " << RESET << "Explanation:" << TXT_CYAN << "                                         ║\n";
        cout << "   ║  " << RESET << "By using a Min-Heap (priority queue), we optimize the" << TXT_CYAN << "  ║\n";
        cout << "   ║  " << RESET << "finding of the next closest node. V represents the" << TXT_CYAN << "     ║\n";
        cout << "   ║  " << RESET << "number of vertices, and E is the number of edges." << TXT_CYAN << "      ║\n";
        cout << "   ║                                                         ║\n";
        cout << "   ╚═════════════════════════════════════════════════════════╝\n";
        cout << RESET;
        pauseEnter();
    }

    static void showAboutScreen() {
        clearScreen();
        cout << "\n\n";
        cout << BOLD << TXT_CYAN;
        cout << "   ╔════════════════════════════════════════════════════════════╗\n";
        cout << "   ║  " << TXT_YELLOW << "                 ABOUT THIS PROJECT" << TXT_CYAN << "                       ║\n";
        cout << "   ╠════════════════════════════════════════════════════════════╣\n";
        cout << "   ║                                                            ║\n";
        cout << "   ║  " << RESET << BOLD << "Project Title:" << TXT_CYAN << " Shortest Path Finder (Dijkstra)           ║\n";
        cout << "   ║  " << RESET << BOLD << "Subject:" << TXT_CYAN << "       Design and Analysis of Algorithms (DAA)   ║\n";
        cout << "   ║                                                            ║\n";
        cout << "   ║  " << RESET << BOLD << "Developed By:" << TXT_CYAN << "  [Student Name Placeholder]                ║\n";
        cout << "   ║  " << RESET << BOLD << "Roll Number:" << TXT_CYAN << "   [Roll Number Placeholder]                 ║\n";
        cout << "   ║  " << RESET << BOLD << "Branch:" << TXT_CYAN << "        [Branch Name Placeholder]                 ║\n";
        cout << "   ║  " << RESET << BOLD << "College:" << TXT_CYAN << "       [College Name Placeholder]                ║\n";
        cout << "   ║                                                            ║\n";
        cout << "   ║  " << RESET << "Description:" << TXT_CYAN << "                                            ║\n";
        cout << "   ║  " << RESET << "This application computes the shortest path in a graph" << TXT_CYAN << "  ║\n";
        cout << "   ║  " << RESET << "using Dijkstra's greedy approach. It utilizes modern" << TXT_CYAN << "    ║\n";
        cout << "   ║  " << RESET << "C++ Data Structures for optimal performance." << TXT_CYAN << "            ║\n";
        cout << "   ║                                                            ║\n";
        cout << "   ╚════════════════════════════════════════════════════════════╝\n";
        cout << RESET;
        pauseEnter();
    }

    static int showMainMenu() {
        clearScreen();
        cout << "\n\n";
        cout << BOLD << TXT_CYAN;
        cout << "  ╔══════════════════════════════════════╗\n";
        cout << "  ║        " << TXT_SLATE << "MAIN MENU" << TXT_CYAN << "                     ║\n";
        cout << "  ╠══════════════════════════════════════╣\n";
        cout << "  ║  [1]  " << RESET << "Create / Load Graph" << BOLD << TXT_CYAN << "            ║\n";
        cout << "  ║  [2]  " << RESET << "Display Adjacency List" << BOLD << TXT_CYAN << "         ║\n";
        cout << "  ║  [3]  " << RESET << "Run Dijkstra (All Nodes)" << BOLD << TXT_CYAN << "       ║\n";
        cout << "  ║  [4]  " << RESET << "Find Path Between Two Nodes" << BOLD << TXT_CYAN << "    ║\n";
        cout << "  ║  [5]  " << RESET << "View Algorithm Complexity" << BOLD << TXT_CYAN << "      ║\n";
        cout << "  ║  [6]  " << RESET << "About This Project" << BOLD << TXT_CYAN << "             ║\n";
        cout << "  ║  [0]  " << RESET << "Exit" << BOLD << TXT_CYAN << "                           ║\n";
        cout << "  ╚══════════════════════════════════════╝\n";
        cout << RESET << "  Enter your choice: ";
        
        return getValidInt();
    }
};

// ============================================================================
// HELPER FUNCTIONS
// ============================================================================
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseEnter() {
    cout << "\n";
    // Check if there's leftover before getting line, mostly handled if getValidInt is safely implemented
    string dummy;
    getline(cin, dummy);
}

int getValidInt() {
    int val;
    string line;
    getline(cin, line);
    
    if (line.empty()) return -1;
    
    try {
        val = stoi(line);
    } catch (...) {
        return -1;
    }
    return val;
}

void printArrowPath(const vector<int>& path, int totalDist) {
    cout << "\n  " << BOLD << "Shortest path: " << RESET;
    for (size_t i = 0; i < path.size(); ++i) {
        cout << BOLD << TXT_CYAN << path[i] << RESET;
        if (i != path.size() - 1) {
            cout << TXT_GREEN << " -> " << RESET;
        }
    }
    cout << "\n  " << BOLD << "Total distance: " << TXT_YELLOW << totalDist << " units" << RESET << "\n";
}

// ============================================================================
// MAIN APPLICATION DRIVER
// ============================================================================
int main() {
    UI::setupConsole();
    UI::showWelcomePopup();
    
    Graph* graph = nullptr;
    
    while (true) {
        int choice = UI::showMainMenu();
        
        switch(choice) {
            case 1: {
                clearScreen();
                cout << "\n  " << BOLD << TXT_CYAN << "--- Create Graph ---" << RESET << "\n";
                cout << "  [1] Predefined Sample Graph (City Map)\n";
                cout << "  [2] Manual Edge Entry\n";
                cout << "  Choice: ";
                int subChoice = getValidInt();
                
                if (subChoice == 1) {
                    // Predefined 5-node graph 
                    delete graph;
                    graph = new Graph(6, false); // Undirected City map with 6 nodes
                    graph->addEdge(0, 1, 4);
                    graph->addEdge(0, 2, 2);
                    graph->addEdge(1, 2, 1);
                    graph->addEdge(1, 3, 5);
                    graph->addEdge(2, 3, 8);
                    graph->addEdge(2, 4, 10);
                    graph->addEdge(3, 4, 2);
                    graph->addEdge(3, 5, 6);
                    graph->addEdge(4, 5, 3);
                    cout << "\n  ✓ Predefined Graph Loaded Successfully! (Nodes: 0 to 5)\n";
                    pauseEnter();
                } 
                else if (subChoice == 2) {
                    cout << "  Enter number of nodes (max 15): ";
                    int n = getValidInt();
                    if (n <= 0 || n > 15) {
                        UI::showErrorPopup("Nodes must be between 1 and 15");
                        break;
                    }
                    cout << "  Is graph directed? (1 for Yes, 0 for No): ";
                    int isDir = getValidInt();
                    
                    delete graph;
                    graph = new Graph(n, isDir == 1);
                    
                    cout << "  Enter number of edges: ";
                    int e = getValidInt();
                    if (e < 0) {
                        UI::showErrorPopup("Edges cannot be negative");
                        break;
                    }
                    
                    cout << "\n  Enter edges strictly as: [Source] [Destination] [Weight]\n";
                    for(int i = 0; i < e; i++) {
                        cout << "  Edge " << i+1 << ": ";
                        string line;
                        getline(cin, line);
                        int u, v, w;
                        if (sscanf(line.c_str(), "%d %d %d", &u, &v, &w) != 3) {
                            UI::showErrorPopup("Invalid Edge Format");
                            i--; continue;
                        }
                        if (u < 0 || u >= n || v < 0 || v >= n) {
                            UI::showErrorPopup("Node out of bounds");
                            i--; continue;
                        }
                        if (w < 0) {
                            UI::showErrorPopup("Weight must be >= 0");
                            i--; continue;
                        }
                        graph->addEdge(u, v, w);
                    }
                    cout << "\n  ✓ Graph Created Successfully!\n";
                    pauseEnter();
                } else {
                    UI::showErrorPopup("Invalid choice");
                }
                break;
            }
            case 2: {
                clearScreen();
                if (!graph) {
                    UI::showErrorPopup("No Graph Loaded!");
                } else {
                    graph->printAdjacencyList();
                    pauseEnter();
                }
                break;
            }
            case 3: { // Run Dijkstra All Nodes
                clearScreen();
                if (!graph) {
                    UI::showErrorPopup("No Graph Loaded!");
                    break;
                }
                cout << "\n  Enter Source Node (0 to " << graph->getNumNodes()-1 << "): ";
                int src = getValidInt();
                if (src < 0 || src >= graph->getNumNodes()) {
                    UI::showErrorPopup("Invalid Source Node");
                    break;
                }
                
                pair<vector<int>, vector<int>> result = Dijkstra::run(*graph, src);
                vector<int> dist = result.first;
                vector<int> parent = result.second;
                
                cout << "\n  " << BOLD << TXT_CYAN << "--- Shortest Distances from Node " << src << " ---" << RESET << "\n\n";
                cout << "  Node \t Distance \t Path\n";
                cout << "  -------------------------------------\n";
                
                for (int i = 0; i < graph->getNumNodes(); i++) {
                    if (dist[i] == INF) {
                        cout << "  " << i << " \t " << TXT_RED << "Unreachable\n" << RESET;
                    } else {
                        cout << "  " << BOLD << i << RESET << " \t " 
                             << TXT_YELLOW << dist[i] << RESET << " units \t ";
                        vector<int> path = Dijkstra::getPath(parent, i);
                        for (size_t j = 0; j < path.size(); j++) {
                            cout << path[j] << (j == path.size()-1 ? "" : "->");
                        }
                        cout << "\n";
                    }
                }
                pauseEnter();
                break;
            }
            case 4: { // P2P
                clearScreen();
                if (!graph) {
                    UI::showErrorPopup("No Graph Loaded!");
                    break;
                }
                cout << "\n  Enter Source Node: ";
                int src = getValidInt();
                cout << "  Enter Destination Node: ";
                int dest = getValidInt();
                
                if (src < 0 || src >= graph->getNumNodes() || dest < 0 || dest >= graph->getNumNodes()) {
                    UI::showErrorPopup("Invalid Source or Destination");
                    break;
                }
                
                auto result = Dijkstra::run(*graph, src);
                auto dist = result.first;
                auto parent = result.second;
                
                if (dist[dest] == INF) {
                    UI::showNoPathPopup();
                } else {
                    UI::showSuccessPopup(dist[dest]);
                    clearScreen();
                    cout << "\n  " << BOLD << TXT_CYAN << "--- Path Details ---" << RESET << "\n";
                    vector<int> path = Dijkstra::getPath(parent, dest);
                    printArrowPath(path, dist[dest]);
                    pauseEnter();
                }
                break;
            }
            case 5: { // Complexity Info
                UI::showComplexityCard();
                break;
            }
            case 6: { // About
                UI::showAboutScreen();
                break;
            }
            case 0: {
                if (UI::showExitConfirmation()) {
                    clearScreen();
                    cout << "\n  Thank you for using the Shortest Path Finder!\n\n";
                    delete graph;
                    return 0;
                }
                break;
            }
            default:
                UI::showErrorPopup("Please enter a valid menu option.");
        }
    }

    return 0;
}
