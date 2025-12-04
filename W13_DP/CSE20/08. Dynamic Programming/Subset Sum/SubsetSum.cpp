#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class MaxSubsetSum {
    vector<int> arr;
    vector<vector<int>> dp;
    int n, k;

    public:
    MaxSubsetSum(const vector<int>& arr, int size) {
        this->arr = arr;
        this->n = arr.size();
        this->k = size;
    }

    int solve() {
        dp.resize(n + 1, vector<int>(k + 1));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= k; j++) {
                dp[i][j] = dp[i - 1][j];
                if (j >= 1)
                    dp[i][j] = max(dp[i][j], dp[i - 1][j - 1] + arr[i - 1]);
            }
        }
        return dp[n][k];
    }


};

int main() {
    vector<int> arr = {1, 7, -2, 4, 5, -1};
    int size = 3;
    MaxSubsetSum mss(arr, size);
    cout << "Maximum subset sum with size " << size << " is " << mss.solve() << endl;
    return 0;
}