#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9; // Represents infinity

void printSolution(const vector<vector<int>>& dist) {
    int V = dist.size();
    cout << "Shortest distances between every pair of vertices:\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF) {
                cout << "INF" << "\t";
            } else {
                cout << dist[i][j] << "\t";
            }
        }
        cout << "\n";
    }
}

void floydWarshall(const vector<vector<int>>& graph) {
    int V = graph.size();
    vector<vector<int>> dist = graph;

    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                // Check if vertex k is on the path and if it creates a shorter path
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    printSolution(dist);
}

int main() {
    int V;
    cout << "--- Floyd-Warshall Algorithm ---\n";
    cout << "Enter the number of vertices: ";
    cin >> V;

    if (V <= 0) {
        cout << "Graph must have at least 1 vertex.\n";
        return 1;
    }

    vector<vector<int>> graph(V, vector<int>(V));
    cout << "Enter the distance matrix (enter -1 for infinity / no direct edge):\n";
    cout << "Note: Distance from a vertex to itself should be 0.\n";

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            int weight;
            cin >> weight;
            if (weight == -1) {
                graph[i][j] = INF; // INF is defined as 1e9 globally
            } else {
                graph[i][j] = weight;
            }
        }
    }

    floydWarshall(graph);

    return 0;
}