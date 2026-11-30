
#include <stdio.h>
#include <stdbool.h>

#define MAX 100

void dfs(int adj[MAX][MAX], int vertices, int current, bool visited[MAX]) {
    visited[current] = true;

    for (int i = 0; i < vertices; i++) {
        if (adj[current][i] == 1 && !visited[i]) {
            dfs(adj, vertices, i, visited);
        }
    }
}

bool isConnected(int adj[MAX][MAX], int vertices) {
    if (vertices == 0) return true;

    bool visited[MAX] = {false};

    dfs(adj, vertices, 0, visited);

    for (int i = 0; i < vertices; i++) {
        if (!visited[i]) {
            return false;
        }
    }
    return true;
}

int main() {
    int vertices, edges, u, v;
    int adj[MAX][MAX] = {0};

    printf("Enter number of vertices: ");
    scanf("%d", &vertices);

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    printf("Enter edges (u v) for vertices 0 to %d:\n", vertices - 1);
    for (int i = 0; i < edges; i++) {
        scanf("%d %d", &u, &v);
        adj[u][v] = 1;
        adj[v][u] = 1; // Undirected graph
    }

    if (isConnected(adj, vertices)) {
        printf("The graph is connected.\n");
    } else {
        printf("The graph is NOT connected.\n");
    }

    return 0;
}
