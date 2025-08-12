#include <stdio.h>

#define NODES 7

// Adjacency matrix for the given graph
int graph[NODES][NODES] = {
    // S  A  B  C  D  E  G
    {0, 1, 1, 0, 0, 0, 0}, // S → A, S → B
    {0, 0, 1, 0, 1, 0, 0}, // A → B, A → D
    {0, 0, 0, 1, 0, 0, 0}, // B → C
    {0, 0, 0, 0, 0, 1, 0}, // C → E
    {0, 0, 0, 0, 0, 0, 1}, // D → G
    {0, 0, 0, 0, 0, 0, 0}, // E → none
    {0, 0, 0, 0, 0, 0, 0}  // G → none
};

int visited[NODES] = {0};
int path[NODES];
int pathIndex = 0;
int foundGoal = 0;

void DFS(int current, int goal)
{
    visited[current] = 1;
    path[pathIndex++] = current;

    if (current == goal)
    {
        printf("DFS Result:\nPath found: ");
        for (int i = 0; i < pathIndex; i++)
        {
            printf("%d ", path[i]);
        }
        printf("\n");
        foundGoal = 1;
        return;
    }

    for (int i = 0; i < NODES; i++)
    {
        if (graph[current][i] == 1 && !visited[i])
        {
            DFS(i, goal);
            if (foundGoal)
                return; // Stop after finding goal
        }
    }

    // Backtrack
    pathIndex--;
}

int main()
{
    DFS(0, 6); // Start from node 0 (S), goal is node 6 (G)
    if (!foundGoal)
    {
        printf("No path found.\n");
    }
    return 0;
}
