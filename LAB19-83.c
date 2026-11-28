#include <stdio.h>
#include <stdlib.h>

#define MAXV 50

static void dfs(int adj[MAXV][MAXV], int visited[MAXV], int n, int v) {
    visited[v] = 1;
    printf("%d ", v);
    for (int i = 0; i < n; i++) {
        if (adj[v][i] && !visited[i]) {
            dfs(adj, visited, n, i);
        }
    }
}

static void bfs(int adj[MAXV][MAXV], int n, int start) {
    int visited[MAXV] = {0};
    int queue[MAXV];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int u = queue[front++];
        printf("%d ", u);
        for (int i = 0; i < n; i++) {
            if (adj[u][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

int main(void) {
    int n, edges, u, v, start;
    int adj[MAXV][MAXV] = {{0}};
    int visited[MAXV] = {0};

    printf("Enter number of vertices (max %d): ", MAXV);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAXV) return 1;

    printf("Enter number of edges: ");
    if (scanf("%d", &edges) != 1) return 1;

    printf("Enter %d undirected edges (u v, 0-indexed):\n", edges);
    for (int i = 0; i < edges; i++) {
        if (scanf("%d %d", &u, &v) == 2 && u >= 0 && u < n && v >= 0 && v < n) {
            adj[u][v] = 1;
            adj[v][u] = 1;
        }
    }

    printf("Enter start vertex: ");
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) return 1;

    printf("DFS Traversal: ");
    dfs(adj, visited, n, start);
    printf("\nBFS Traversal: ");
    bfs(adj, n, start);
    printf("\n");
    return 0;
}
