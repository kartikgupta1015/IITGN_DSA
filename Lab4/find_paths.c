#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXV 1005

int adj[MAXV][MAXV];
int degree[MAXV];
bool visited[MAXV];
int path[MAXV];
bool found = false;

void dfs(int u, int target, int idx) {
    if (found) return;
    visited[u] = true;
    path[idx] = u;
    if (u == target) {
        found = true;
        for (int i = 0; i <= idx; i++) {
            if (i > 0) printf(" ");
            printf("%d", path[i]);
        }
        printf("\n");
        return;
    }
    for (int i = 0; i < degree[u]; i++) {
        int nei = adj[u][i];
        if (!visited[nei]) {
            dfs(nei, target, idx + 1);
            if (found) return;
        }
    }
}

int main() {
    int V, E;
    if (scanf("%d %d", &V, &E) != 2) return 0;

    for (int i = 1; i <= V; i++) {
        degree[i] = 0;
        visited[i] = false;
    }

    for (int i = 0; i < E; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (a < 1 || a > V || b < 1 || b > V) continue;
        adj[a][degree[a]++] = b;
        adj[b][degree[b]++] = a;
    }

    int start, end;
    scanf("%d %d", &start, &end);

    dfs(start, end, 0);

    if (!found)
        printf("N\n");

    return 0;
}
