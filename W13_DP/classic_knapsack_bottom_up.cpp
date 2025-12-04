// C++ program to express
// n as sum of 1, 3, 5.
#include <bits/stdc++.h>
using namespace std;

// Returns the number of
// arrangements to form 'n'
int countWays(int n) {

  vector<int> dp(n + 1);

  dp[0] = 1;

  for (int i = 1; i <= n; i++) {
    dp[i] = 0;

    if (i - 1 >= 0)
      dp[i] += dp[i - 1];
    if (i - 3 >= 0)
      dp[i] += dp[i - 3];
    if (i - 5 >= 0)
      dp[i] += dp[i - 5];
  }

  return dp[n];
}

int main() {
  int n = 7;
  cout << countWays(n);
}