// C++ program to express
// n as sum of 1, 3, 5.
#include <bits/stdc++.h>
using namespace std;

// Returns the number of
// arrangements to form 'n'
int countWays(int n) {

  // base case
  if (n < 0)
    return 0;
  if (n == 0)
    return 1;

  return countWays(n - 1) + countWays(n - 3) + countWays(n - 5);
}

int main() {
  int n = 5;
  cout << countWays(n);
}