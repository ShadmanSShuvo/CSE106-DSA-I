#include <vector>
using namespace std;

vector<int> bellman_ford(int V, vector<vector<int>>& edges, int S) {
    // Initialize distance array with a large value (1e8)
    vector<int> dist(V, 1e8);
    dist[S] = 0; // Distance to source is 0

    // Relax all edges V-1 times
    for (int i = 0; i < V - 1; i++) {
        for (auto it : edges) {
            int u = it[0]; // Source vertex
            int v = it[1]; // Destination vertex
            int wt = it[2]; // Weight of the edge
            if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
                dist[v] = dist[u] + wt; // Update distance
            }
        }
    }

    // Check for negative-weight cycles (Nth relaxation)
    for (auto it : edges) {
        int u = it[0];
        int v = it[1];
        int wt = it[2];
        if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
            return {-1}; // Negative cycle detected
        }
    }

    return dist; // Return shortest distances
}