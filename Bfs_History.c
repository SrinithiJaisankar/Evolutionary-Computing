#include <stdio.h>
#include <stdbool.h>

#define NODES 7
#define MAX_PATH_LENGTH 20

// Adjacency matrix for the given graph
int adj[NODES][NODES] = {
    // 0  1  2  3  4  5  6
    {0, 1, 1, 0, 0, 0, 0}, // 0: S → A(1), B(2)
    {0, 0, 1, 1, 0, 0, 0}, // 1: A → B(2), D(3)
    {0, 0, 0, 0, 1, 0, 0}, // 2: B → C(4)
    {0, 0, 0, 0, 0, 0, 1}, // 3: D → G(6)
    {0, 0, 0, 0, 0, 0, 1}, // 4: C → E(5) or G(6) depending on diagram
    {0, 0, 0, 0, 0, 0, 0}, // 5: E → (none)
    {0, 0, 0, 0, 0, 0, 0}  // 6: G (goal)
};

bool visited[NODES];
int parent[NODES];

void BFS(int start, int goal) {
    int queue[MAX_PATH_LENGTH];
    int front = 0, rear = 0;

    for (int i = 0; i < NODES; i++) {
        visited[i] = false;
        parent[i] = -1;
    }

    visited[start] = true;
    queue[rear++] = start;

    while (front < rear) {
        int current = queue[front++];

        if (current == goal) {
            // Reconstruct path
            int path[MAX_PATH_LENGTH];
            int pathLen = 0;
            for (int node = goal; node != -1; node = parent[node]) {
                path[pathLen++] = node;
            }

            printf("BFS Result:\nPath found: ");
            for (int i = pathLen - 1; i >= 0; i--) {
                printf("%d ", path[i]);
            }
            printf("\n");
            return;
        }

        for (int neighbor = 0; neighbor < NODES; neighbor++) {
            if (adj[current][neighbor] == 1 && !visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                queue[rear++] = neighbor;
            }
        }
    }

    printf("No path found from %d to %d.\n", start, goal);
}

int main() {
    BFS(0, 6); // From S(0) to G(6)
    return 0;
}
