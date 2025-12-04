#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 105
#define MAX_M 105

char grid[MAX_N][MAX_M];
int visited[MAX_N][MAX_M];
int n, m;
int exits;

int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};

void bfs(int start_x, int start_y) {
  int queue[MAX_N * MAX_M][2];
  int front = 0, rear = 0;

  queue[rear][0] = start_x;
  queue[rear][1] = start_y;
  rear++;
  visited[start_x][start_y] = 1;

  while (front < rear) {
    int x = queue[front][0];
    int y = queue[front][1];
    front++;

    if (grid[x][y] == 'E')
      exits++;

    for (int i = 0; i < 4; i++) {
      int nx = x + dx[i];
      int ny = y + dy[i];

      if (nx >= 0 && nx < n && ny >= 0 && ny < m && !visited[nx][ny] &&
          grid[nx][ny] != '#') {
        visited[nx][ny] = 1;
        queue[rear][0] = nx;
        queue[rear][1] = ny;
        rear++;
      }
    }
  }
}

int main() {
  scanf("%d %d", &n, &m);
  getchar(); // Consume newline

  int start_x, start_y;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      grid[i][j] = getchar();
      if (grid[i][j] == 'S') {
        start_x = i;
        start_y = j;
      }
    }
    getchar(); // Consume newline
  }

  memset(visited, 0, sizeof(visited));
  exits = 0;
  bfs(start_x, start_y);
  printf("%d\n", exits);

  return 0;
}