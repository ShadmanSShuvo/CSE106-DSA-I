#include <vector>
#include <queue>
#include <climits>

using namespace std;

vector<int> dijkstra(int V, vector<vector<int>> adj[], int S) {
    // Priority queue to store {distance, node} pairs, using min-heap
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    // Distance array initialized to a large value (infinity)
    vector<int> dist(V, INT_MAX);
    
    // Distance to source is 0
    dist[S] = 0;
    
    // Push source node with distance 0
    pq.push({0, S});
    
    while (!pq.empty()) {
        // Get the node with minimum distance
        int dis = pq.top().first;
        int node = pq.top().second;
        pq.pop();
        
        // Iterate through all adjacent nodes
        for (auto it : adj[node]) {
            int adjNode = it[0];      // Adjacent node
            int edgeWeight = it[1];   // Weight of the edge
            
            // If a shorter path is found
            if (dis + edgeWeight < dist[adjNode]) {
                dist[adjNode] = dis + edgeWeight;
                pq.push({dist[adjNode], adjNode});
            }
        }
    }
    
    return dist;
}