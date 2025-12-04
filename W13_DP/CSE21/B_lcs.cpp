#include <bits/stdc++.h>
using namespace std;

pair<string, int> lcs(string& s1, string& s2) {
    int m = s1.length(), n = s2.length();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    
    // Fill dp table
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (s1[i-1] == s2[j-1]) {
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    
    // Reconstruct LCS
    string lcs_str = "";
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (s1[i-1] == s2[j-1]) {
            lcs_str = s1[i-1] + lcs_str;
            i--; j--;
        } else if (dp[i-1][j] > dp[i][j-1]) {
            i--;
        } else {
            j--;
        }
    }
    
    return {lcs_str, dp[m][n]};
}

int main() {
    string s1, s2;
    getline(cin, s1);
    getline(cin, s2);
    
    auto result = lcs(s1, s2);
    cout << result.first << endl;
    cout << result.second << endl;
    
    return 0;
}