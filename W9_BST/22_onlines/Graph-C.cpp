#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 100005

int adj[MAX_N][MAX_N];
int visited[MAX_N];
int recStack[MAX_N];
int hasCycle;

void dfs(int node, int n) {
  if (hasCycle)
    return;

  visited[node] = 1;
  recStack[node] = 1;

  for (int i = 1; i <= n; i++) {
    if (adj[node][i]) {
      if (!visited[i]) {
        dfs(i, n);
      } else if (recStack[i]) {
        hasCycle = 1;
        return;
      }
    }
  }

  recStack[node] = 0;
}

int main() {
  int n, m;
  scanf("%d %d", &n, &m);

  // Initialize adjacency matrix
  memset(adj, 0, sizeof(adj));

  // Read edges
  for (int i = 0; i < m; i++) {
    int a, b;
    scanf("%d %d", &a, &b);
    adj[a][b] = 1;
  }

  // Check for cycle
  memset(visited, 0, sizeof(visited));
  memset(recStack, 0, sizeof(recStack));
  hasCycle = 0;

  for (int i = 1; i <= n; i++) {
    if (!visited[i]) {
      dfs(i, n);
    }
  }

  printf("%s\n", hasCycle ? "Yes" : "No");

  return 0;
}