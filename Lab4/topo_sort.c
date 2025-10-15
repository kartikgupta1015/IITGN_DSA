#include <stdio.h>
#include <stdlib.h>

#define MAX 100005

struct Node {
    int vertex;
    struct Node* next;
};
struct Node* adjList[MAX];
int indegree[MAX];

void addEdge(int u, int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = adjList[u];
    adjList[u] = newNode;
    indegree[v]++;
}

int main() {
    int V, E;
    scanf("%d %d", &V, &E);
    for (int i = 1; i <= V; i++) {
        adjList[i] = NULL;
        indegree[i] = 0;
    }
    for (int i = 0; i < E; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(u, v);
    }
    int queue[MAX], front = 0, rear = 0;
    for (int i = 1; i <= V; i++) {
        if (indegree[i] == 0)
            queue[rear++] = i;
    }
    int order[MAX], cnt = 0;
    while (front < rear) {
        int u = queue[front++];
        order[cnt++] = u;
        struct Node* temp = adjList[u];
        while (temp) {
            int v = temp->vertex;
            indegree[v]--;
            if (indegree[v] == 0)
                queue[rear++] = v;
            temp = temp->next;
        }
    }
    for (int i = 0; i < cnt; i++) {
        if (i) printf(" ");
        printf("%d", order[i]);
    }
    printf("\n");
    for (int i = 1; i <= V; i++) {
        struct Node* temp = adjList[i];
        while (temp) {
            struct Node* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    return 0;
}


// Algorithm ka simple tareeka yeh hai:

// Sabse pehle, aise nodes dhoondo jinka indegree (incoming edges ki sankhya) zero ho, matlab koi dependency na ho un par.

// Un nodes ko ek queue mein daal do.

// Queue se ek node nikalo, usse result mein daalo.

// Us node se nikalne wale edges hatao, aur jo connected nodes ab indegree zero ho jayein unhe queue mein daalo.

// Yeh process tab tak repeat karo jab tak queue khali na ho jaye.