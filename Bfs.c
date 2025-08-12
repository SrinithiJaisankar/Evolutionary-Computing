#include <stdio.h>

#define NODES 7
#define QUEUE_SIZE 100

// Adjacency matrix for the given graph
int graph[NODES][NODES] = {
    //S  A  B  C  D  E  G
    {0, 1, 1, 0, 0, 0, 0}, // S → A, S → B
    {0, 0, 1, 0, 1, 0, 0}, // A → B, A → D
    {0, 0, 0, 1, 0, 0, 0}, // B → C
    {0, 0, 0, 0, 0, 1, 0}, // C → E
    {0, 0, 0, 0, 0, 0, 1}, // D → G
    {0, 0, 0, 0, 0, 0, 0}, // E → none
    {0, 0, 0, 0, 0, 0, 0}  // G → none
};

int visited[NODES] = {0};
int parent[NODES]; // To reconstruct path

void BFS(int start, int goal) {
    int queue[QUEUE_SIZE];
    int front = 0, rear = 0;

    for (int i = 0; i < NODES; i++)
        parent[i] = -1;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int current = queue[front++];

        if (current == goal) {
            // Reconstruct path
            int path[NODES], pathIndex = 0;
            int temp = goal;
            while (temp != -1) {
                path[pathIndex++] = temp;
                temp = parent[temp];
            }
            printf("BFS Result:\nPath found: ");
            for (int i = pathIndex - 1; i >= 0; i--)
                printf("%d ", path[i]);
            printf("\n");
            return;
        }

        for (int i = 0; i < NODES; i++) {
            if (graph[current][i] && !visited[i]) {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    BFS(0, 6); // Start = 0 (S), Goal = 6 (G)
    return 0;
}
