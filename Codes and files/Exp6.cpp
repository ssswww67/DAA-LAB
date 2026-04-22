#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

const int INF = INT_MAX;

struct Node {
    vector<vector<int>> reducedMatrix;
    int cost;
    int vertex;
    int level;
    vector<int> path;
};

struct comp {
    bool operator()(const Node* lhs, const Node* rhs) const {
        return lhs->cost > rhs->cost;
    }
};

int reduceMatrix(vector<vector<int>>& matrix) {
    int n = matrix.size();
    int reductionCost = 0;

    for (int i = 0; i < n; i++) {
        int rowMin = INF;
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] < rowMin) rowMin = matrix[i][j];
        }
        if (rowMin != INF && rowMin != 0) {
            reductionCost += rowMin;
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] != INF) matrix[i][j] -= rowMin;
            }
        }
    }

    for (int j = 0; j < n; j++) {
        int colMin = INF;
        for (int i = 0; i < n; i++) {
            if (matrix[i][j] < colMin) colMin = matrix[i][j];
        }
        if (colMin != INF && colMin != 0) {
            reductionCost += colMin;
            for (int i = 0; i < n; i++) {
                if (matrix[i][j] != INF) matrix[i][j] -= colMin;
            }
        }
    }
    return reductionCost;
}

Node* newNode(const vector<vector<int>>& parentMatrix, const vector<int>& path, int level, int i, int j) {
    Node* node = new Node;
    node->path = path;
    if (level != 0) {
        node->path.push_back(j);
    }
    node->reducedMatrix = parentMatrix;

    // Prevent premature cycles back to the starting node
    if (level != 0) {
        for (int k = 0; k < parentMatrix.size(); k++) {
            node->reducedMatrix[i][k] = INF;
            node->reducedMatrix[k][j] = INF;
        }
        node->reducedMatrix[j][0] = INF; 
    }

    node->vertex = j;
    node->level = level;
    return node;
}

void solveTSP(vector<vector<int>>& costMatrix) {
    int n = costMatrix.size();
    priority_queue<Node*, vector<Node*>, comp> pq;

    Node* root = newNode(costMatrix, {0}, 0, -1, 0);
    root->cost = reduceMatrix(root->reducedMatrix);
    pq.push(root);

    while (!pq.empty()) {
        Node* minNode = pq.top();
        pq.pop();

        if (minNode->level == n - 1) {
            minNode->path.push_back(0);
            cout << "Optimal Tour: ";
            for (int i = 0; i < minNode->path.size(); i++) {
                cout << minNode->path[i] << (i == minNode->path.size() - 1 ? "" : " -> ");
            }
            cout << "\nMinimum Cost: " << minNode->cost << "\n";
            return; 
        }

        for (int j = 0; j < n; j++) {
            if (minNode->reducedMatrix[minNode->vertex][j] != INF) {
                Node* child = newNode(minNode->reducedMatrix, minNode->path, minNode->level + 1, minNode->vertex, j);
                int reductionCost = reduceMatrix(child->reducedMatrix);
                child->cost = minNode->cost + minNode->reducedMatrix[minNode->vertex][j] + reductionCost;
                pq.push(child);
            }
        }
    }
}

int main() {
    int n;
    cout << "--- Travelling Salesperson Problem (Branch & Bound) ---\n";
    cout << "Enter the number of cities (vertices): ";
    cin >> n;

    if (n <= 0) {
        cout << "Number of cities must be at least 1.\n";
        return 1;
    }

    vector<vector<int>> costMatrix(n, vector<int>(n));
    cout << "Enter the cost matrix (enter -1 for infinity / no path):\n";
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int cost;
            cin >> cost;
            if (cost == -1 || (i == j && cost == 0)) {
                costMatrix[i][j] = INF; // INF is defined as INT_MAX globally
            } else {
                costMatrix[i][j] = cost;
            }
        }
    }

    solveTSP(costMatrix);

    return 0;
}