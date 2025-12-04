#include <bits/stdc++.h>
using namespace std;

// Union-Find data structure for cycle detection
class UnionFind {
    vector<int> parent, rank;

  public:
    UnionFind(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py)
            return false;
        if (rank[px] < rank[py])
            parent[px] = py;
        else if (rank[px] > rank[py])
            parent[py] = px;
        else {
            parent[py] = px;
            rank[px]++;
        }
        return true;
    }
};

// Function to calculate Manhattan distance
int manhattanDistance(pair<int, int> p1, pair<int, int> p2) {
    return abs(p1.first - p2.first) + abs(p1.second - p2.second);
}

int minCostConnectPoints(vector<pair<int, int>> &points) {
    int n = points.size();
    if (n <= 1)
        return 0;

    // Create edges list: {cost, u, v}
    vector<tuple<int, int, int>> edges;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int cost = manhattanDistance(points[i], points[j]);
            edges.emplace_back(cost, i, j);
        }
    }

    // Sort edges by cost
    sort(edges.begin(), edges.end());

    // Kruskal's algorithm
    UnionFind uf(n);
    int totalCost = 0;
    int edgesUsed = 0;

    for (const auto &[cost, u, v] : edges) {
        if (uf.unite(u, v)) {
            totalCost += cost;
            edgesUsed++;
            if (edgesUsed == n - 1)
                break; // MST complete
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