#include <stdio.h>
#include <stdlib.h>
#define MAX 100005

struct Node {
    int vertex;
    struct Node* next;
};
struct Node* adjList[MAX];
int visited[MAX];

void addEdge(int u, int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = adjList[u];
    adjList[u] = newNode;
}

void dfs(int v) {
    visited[v] = 1;
    struct Node* temp = adjList[v];
    while (temp) {
        int u = temp->vertex;
        if (!visited[u])
            dfs(u);
        temp = temp->next;
    }
}

int main() {
    int V, E;
    scanf("%d %d", &V, &E);
    for (int i = 1; i <= V; i++)
        adjList[i] = NULL;
    for (int i = 0; i < E; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        addEdge(a, b);
        addEdge(b, a);
    }
    int components = 0;
    for (int i = 1; i <= V; i++) {
        if (!visited[i]) {
            dfs(i);
            components++;
        }
    }
    printf("%d\n", components);
    return 0;
}
