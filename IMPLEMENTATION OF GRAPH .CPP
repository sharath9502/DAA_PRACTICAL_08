#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Graph {
private:
    int numVertices;
    vector<vector<int>> adjList;

    // Helper function for recursive DFS
    void dfsHelper(int vertex, vector<bool>& visited) {
        // Mark the current node as visited and print it
        visited[vertex] = true;
        cout << vertex << " ";

        // Recur for all unvisited adjacent vertices
        for (int neighbor : adjList[vertex]) {
            if (!visited[neighbor]) {
                dfsHelper(neighbor, visited);
            }
        }
    }

public:
    // Constructor
    Graph(int vertices) {
        numVertices = vertices;
        adjList.resize(vertices);
    }

    // Add an edge (Undirected by default)
    void addEdge(int src, int dest, bool isDirected = false) {
        adjList[src].push_back(dest);
        if (!isDirected) {
            adjList[dest].push_back(src);
        }
    }

    // Breadth-First Search (BFS) starting from a given source
    void BFS(int startVertex) {
        vector<bool> visited(numVertices, false);
        queue<int> q;

        // Start with the source vertex
        visited[startVertex] = true;
        q.push(startVertex);

        cout << "BFS Traversal starting from " << startVertex << ": ";

        while (!q.empty()) {
            int currVertex = q.front();
            q.pop();
            cout << currVertex << " ";

            // Visit all unvisited neighbors
            for (int neighbor : adjList[currVertex]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << endl;
    }

    // Depth-First Search (DFS) starting from a given source
    void DFS(int startVertex) {
        vector<bool> visited(numVertices, false);
        cout << "DFS Traversal starting from " << startVertex << ": ";
        dfsHelper(startVertex, visited);
        cout << endl;
    }
};

int main() {
    // Create a graph with 6 vertices (0 to 5)
    Graph g(6);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 4);
    g.addEdge(3, 5);
    g.addEdge(4, 5);

    g.BFS(0);
    g.DFS(0);

    return 0;
}
