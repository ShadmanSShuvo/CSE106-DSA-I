#include <bits/stdc++.h>
using namespace std;

// Function to calculate Manhattan distance
int manhattanDistance(pair<int, int> p1, pair<int, int> p2) {
    return abs(p1.first - p2.first) + abs(p1.second - p2.second);
}

int minCostConnectPoints(vector<pair<int, int>> &points) {
    int n = points.size();
    if (n <= 1)
        return 0;

    // Adjacency list for edges (not strictly needed, but simplifies logic)
    vector<vector<pair<int, int>>> adj(n); // {cost, vertex}
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) {
                int cost = manhattanDistance(points[i], points[j]);
                adj[i].push_back({cost, j});
            }
        }
    }

    // Prim's algorithm
    vector<bool> visited(n, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>>
        pq; // {cost, vertex}
    int totalCost = 0;
    int edgesUsed = 0;

    // Start from vertex 0
    pq.push({0, 0}); // {cost, vertex}
    while (!pq.empty() && edgesUsed < n - 1) {
        auto [cost, u] = pq.top();
        pq.pop();

        if (visited[u])
            continue;
        visited[u] = true;
        totalCost += cost;
        edgesUsed++;

        // Add all unvisited neighbors of u to the priority queue
        for (auto [edgeCost, v] : adj[u]) {
            if (!visited[v]) {
                pq.push({edgeCost, v});
            }
        }
    }

    return totalCost;
}

int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> points(n);

    // Read points
    for (int i = 0; i < n; i++) {
        cin >> points[i].first >> points[i].second;
    }

    // Calculate and output minimum cost
    cout << minCostConnectPoints(points) << endl;

    return 0;
}