#include <iostream>
#include <vector>

using namespace std;

bool isSafe(int v, const vector<vector<bool>>& graph, const vector<int>& path, int pos) {
    if (!graph[path[pos - 1]][v]) {
        return false;
    }

    for (int i = 0; i < pos; i++) {
        if (path[i] == v) {
            return false;
        }
    }

    return true;
}

void hamiltonianCyclesUtil(const vector<vector<bool>>& graph, vector<int>& path, int pos, bool& found) {
    int n = graph.size();

    if (pos == n) {
        if (graph[path[pos - 1]][path[0]]) {
            for (int i = 0; i < n; i++) {
                cout << path[i] << " ";
            }
            cout << path[0] << "\n";
            found = true;
        }
        return;
    }

    for (int v = 1; v < n; v++) {
        if (isSafe(v, graph, path, pos)) {
            path[pos] = v;

            hamiltonianCyclesUtil(graph, path, pos + 1, found);

            path[pos] = -1; // Backtrack
        }
    }
}

void findHamiltonianCycles(const vector<vector<bool>>& graph) {
    int n = graph.size();
    vector<int> path(n, -1);
    
    path[0] = 0;
    bool found = false;

    cout << "Hamiltonian Cycles:\n";
    hamiltonianCyclesUtil(graph, path, 1, found);

    if (!found) {
        cout << "No Hamiltonian Cycle exists in the given graph.\n";
    }
}

int main() {
    int n;
    cout << "--- Hamiltonian Cycle ---\n";
    cout << "Enter the number of vertices: ";
    cin >> n;

    if (n <= 0) {
        cout << "Graph must have at least 1 vertex.\n";
        return 1;
    }

    vector<vector<bool>> graph(n, vector<bool>(n));
    cout << "Enter the adjacency matrix (" << n << "x" << n << ") using 0 (no edge) and 1 (edge):\n";
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int edge;
            cin >> edge;
            graph[i][j] = (edge != 0);
        }
    }

    findHamiltonianCycles(graph);

    return 0;
}