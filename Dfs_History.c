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
    {0, 0, 0, 0, 0, 0, 1}, // 4: C → E(5) (in given diagram, C→E→G is possible but E not used directly)
    {0, 0, 0, 0, 0, 0, 0}, // 5: E → (none)
    {0, 0, 0, 0, 0, 0, 0}  // 6: G (goal)
};

bool visited[NODES];
int path[MAX_PATH_LENGTH];
bool goalFound = false;

void DFS(int current, int goal, int pathLen) {
    visited[current] = true;
    path[pathLen] = current;
    pathLen++;

    if (current == goal) {
        printf("DFS Result:\nPath found: ");
        for (int i = 0; i < pathLen; i++) {
            printf("%d ", path[i]);
        }
        printf("\n");
        goalFound = true;
        return;
    }

    for (int neighbor = 0; neighbor < NODES; neighbor++) {
        if (adj[current][neighbor] == 1 && !visited[neighbor]) {
            DFS(neighbor, goal, pathLen);
            if (goalFound) return; // Stop after finding first path
        }
    }
}

int main() {
    for (int i = 0; i < NODES; i++) visited[i] = false;

    DFS(0, 6, 0); // From S(0) to G(6)

    if (!goalFound) {
        printf("No path found from 0 to 6.\n");
    }
    return 0;
}
