#include <bits/stdc++.h>
using namespace std;

int knapsack(vector<int>& weights, vector<int>& values, int capacity) {
    int n = weights.size();
    vector<int> dp(capacity + 1, 0);
    
    for (int i = 1; i <= capacity; i++) {
        for (int j = 0; j < n; j++) {
            if (weights[j] <= i) {
                dp[i] = max(dp[i], dp[i - weights[j]] + values[j]);
            }
        }
    }
    
    return dp[capacity];
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    
    int n;
    cin >> n;
    vector<int> weights(n), values(n);
    
    for (int i = 0; i < n; i++) {
        cin >> weights[i] >> values[i];
    }
    
    int capacity;
    cin >> capacity;
    
    cout << knapsack(weights, values, capacity) << endl;
    
    return 0;
}