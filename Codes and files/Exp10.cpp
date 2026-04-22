#include <iostream>
#include <vector>

using namespace std;

void approximateVertexCover(int V, const vector<pair<int, int>>& edges) {
    vector<bool> visited(V, false);
    vector<int> vertexCover;

    for (const auto& edge : edges) {
        int u = edge.first;
        int v = edge.second;

        if (!visited[u] && !visited[v]) {
            visited[u] = true;
            visited[v] = true;
            
            vertexCover.push_back(u);
            vertexCover.push_back(v);
        }
    }

    cout << "Approximate Vertex Cover includes vertices:\n";
    for (int vertex : vertexCover) {
        cout << vertex << " ";
    }
    cout << "\nTotal vertices in approximate cover: " << vertexCover.size() << "\n";
}

int main() {
    int V, E;
    cout << "--- Vertex Cover (2-Approximation) ---\n";
    cout << "Enter the number of vertices: ";
    cin >> V;
    cout << "Enter the number of edges: ";
    cin >> E;

    if (V <= 0 || E < 0) {
        cout << "Invalid number of vertices or edges.\n";
        return 1;
    }

    vector<pair<int, int>> edges;
    cout << "Enter the edges (u v) space-separated (0-indexed):\n";
    
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        
        // Basic validation
        if (u >= 0 && u < V && v >= 0 && v < V) {
            edges.push_back({u, v});
        } else {
            cout << "Invalid edge (" << u << ", " << v << "). Vertices must be between 0 and " << V-1 << ".\n";
            i--; // Retry this edge
        }
    }

    approximateVertexCover(V, edges);

    return 0;
}