#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 100005

int adj[MAX_N][MAX_N];
int visited[MAX_N];
int prereq_count;

void dfs(int node, int n) {
  visited[node] = 1;
  for (int i = 1; i <= n; i++) {
    if (adj[node][i] && !visited[i]) {
      prereq_count++;
      dfs(i, n);
    }
  }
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

  // Process queries
  int q;
  scanf("%d", &q);
  while (q--) {
    int c;
    scanf("%d", &c);
    memset(visited, 0, sizeof(visited));
    prereq_count = 0;
    dfs(c, n);
    printf("%d\n", prereq_count);
  }

  return 0;
}