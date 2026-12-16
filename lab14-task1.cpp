// Lab 14 - Task 1: Graph Construction, BFS, DFS and Cycle Detection
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Undirected graph stored as an adjacency list
class Graph {
private:
    int n;                          // number of vertices
    vector<vector<int> > adj;       // adj[u] = neighbours of u

public:
    Graph(int vertices) : n(vertices), adj(vertices) {}

    // Adds edge u-v. Rejects bad vertices, self-loops and repeated edges
    bool addEdge(int u, int v) {
        if (u < 0 || u >= n || v < 0 || v >= n || u == v)
            return false;
        for (int x : adj[u])
            if (x == v)
                return false;
        adj[u].push_back(v);
        adj[v].push_back(u);        // undirected, so store both ways
        return true;
    }

    void display() const {
        cout << "\nAdjacency List:\n";
        for (int i = 0; i < n; i++) {
            cout << i << " -> ";
            for (int x : adj[i])
                cout << x << " ";
            cout << endl;
        }
    }

    // Breadth-First Search: visits the graph level by level using a queue
    void BFS(int start) const {
        vector<bool> visited(n, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);

        cout << "\nBFS Order: ";
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;   // mark when queued to avoid repeats
                    q.push(v);
                }
            }
        }
        cout << endl;
    }

    // Recursive DFS. Returns true if a cycle is found from vertex u
    bool DFS(int u, int parent, vector<bool>& visited,
             vector<int>& order) const {
        visited[u] = true;
        order.push_back(u);
        bool cycle = false;

        for (int v : adj[u]) {
            if (!visited[v]) {
                if (DFS(v, u, visited, order))
                    cycle = true;
            } else if (v != parent) {
                cycle = true;       // visited neighbour that is not the parent
            }
        }
        return cycle;
    }

    // Prints DFS order from start, then checks every component for a cycle
    void DFSAndCycleCheck(int start) const {
        vector<bool> visited(n, false);
        vector<int> order;
        bool cycle = DFS(start, -1, visited, order);

        cout << "DFS Order: ";
        for (int x : order)
            cout << x << " ";
        cout << endl;

        // vertices not reachable from start may still contain a cycle
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                vector<int> other;
                if (DFS(i, -1, visited, other))
                    cycle = true;
            }
        }

        if (cycle)
            cout << "\nCycle Detected in Graph" << endl;
        else
            cout << "\nNo Cycle Found in Graph" << endl;
    }
};

int main() {
    int n, e;
    cout << "Enter number of vertices: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid number of vertices." << endl;
        return 1;
    }

    cout << "Enter number of edges: ";
    if (!(cin >> e) || e < 0 || e > 1LL * n * (n - 1) / 2) {
        cout << "Invalid number of edges." << endl;
        return 1;
    }

    Graph g(n);
    if (e > 0)
        cout << "Enter each edge as: u v (vertices 0 to " << n - 1 << ")\n";
    for (int i = 0; i < e; ) {
        int u, v;
        cout << "Edge " << i + 1 << ": ";
        if (!(cin >> u >> v)) {
            cout << "Invalid input." << endl;
            return 1;
        }
        if (g.addEdge(u, v))
            i++;
        else
            cout << "Invalid or repeated edge, enter again." << endl;
    }

    g.display();

    int start;
    cout << "\nEnter starting vertex: ";
    if (!(cin >> start) || start < 0 || start >= n) {
        cout << "Invalid starting vertex." << endl;
        return 1;
    }

    g.BFS(start);
    g.DFSAndCycleCheck(start);
    return 0;
}
