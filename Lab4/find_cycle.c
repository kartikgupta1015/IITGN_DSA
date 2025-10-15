#include <stdio.h>
#include <stdbool.h>

#define MAXV 1000

int adj[MAXV][MAXV];
int degree[MAXV];
bool visited[MAXV];
int parent[MAXV];
int n, m;
int cycle[MAXV];
int cycle_len = 0;

bool dfs(int v) {
    visited[v] = true;
    for (int i = 0; i < degree[v]; i++) {
        int u = adj[v][i];
        if (u == parent[v]) continue;
        if (!visited[u]) {
            parent[u] = v;
            if (dfs(u)) return true;
        } else {
            int cur = v;
            cycle_len = 0;
            cycle[cycle_len++] = u;
            while (cur != u) {
                cycle[cycle_len++] = cur;
                cur = parent[cur];
            }
            cycle[cycle_len++] = u;
            return true;
        }
    }
    return false;
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a][degree[a]++] = b;
        adj[b][degree[b]++] = a;
    }
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
        parent[i] = 0;
    }
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            parent[i] = 0;
            if (dfs(i)) {
                for (int j = cycle_len - 1; j >= 0; j--) {
                    printf("%d", cycle[j]);
                    if (j > 0) printf(" ");
                }
                printf("\n");
                return 0;
            }
        }
    }
    printf("N\n");
    return 0;
}
