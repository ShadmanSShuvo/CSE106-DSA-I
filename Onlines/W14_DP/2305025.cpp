#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int lcps(string s)
{
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if ((s[i-1]==s[j-1]) && (s[i-1] == s[n - i ]))
                dp[i][j] = 1 + dp[i - 1][j - 1];
            else if (s[i-1] == s[n - i ] && s[i-1]!=s[j-1])
                dp[i][j] =  1 + max(dp[i ][j - 1], dp[i-1][j]);
            else if (s[i-1]==s[j-1])
                dp[i][j] = dp[i-1][j-1];
            else
                dp[i][j] = dp[i-1][j-1];
        }
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cout << dp [i][j] << " ";
        }
        cout << endl;
    }

    return dp[n][n];
}

int main()
{
    string s = "bbabcbcab";
    string t = "racecar";
    cout << lcps(s);
    return 0;
}
