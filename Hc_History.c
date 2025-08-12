#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define N 7 // Number of nodes

// Graph as adjacency matrix
int graph[N][N] = {
    {0, 3, 5, 0, 0, 0, 0}, // S (0)
    {0, 0, 0, 3, 2, 0, 7}, // A (1)
    {0, 0, 0, 0, 4, 0, 6}, // B (2)
    {0, 0, 0, 0, 0, 0, 5}, // D (3)
    {0, 0, 0, 0, 0, 6, 7}, // C (4)
    {0, 0, 0, 0, 0, 0, 0}, // E (5)
    {0, 0, 0, 0, 0, 0, 0}  // G (6)
};

// Heuristic values
int heuristic[N] = {7, 5, 6, 3, 5, 9, 0};

// Hill Climbing with history tracking
void hillClimbing(int start, int goal)
{
    bool visited[N] = {false};
    int path[N];
    int pathLen = 0;

    int current = start;
    int totalCost = 0;

    while (1)
    {
        path[pathLen++] = current;
        visited[current] = true;

        if (current == goal)
        {
            printf("Hill Climbing Path with History:\n");
            for (int i = 0; i < pathLen; i++)
                printf("%d ", path[i]);
            printf("\nTotal cost: %d\n", totalCost);
            return;
        }

        int nextNode = -1;
        int bestScore = INT_MAX;
        int costToNext = 0;

        // Find neighbor with best (cost + heuristic) not visited
        for (int i = 0; i < N; i++)
        {
            if (graph[current][i] > 0 && !visited[i])
            {
                int score = graph[current][i] + heuristic[i];
                if (score < bestScore)
                {
                    bestScore = score;
                    nextNode = i;
                    costToNext = graph[current][i];
                }
            }
        }

        if (nextNode == -1)
        {
            // No better neighbor found; stuck at local maxima/minima
            printf("No further moves possible. Stuck at node %d.\n", current);
            printf("Hill Climbing Path with History:\n");
            for (int i = 0; i < pathLen; i++)
                printf("%d ", path[i]);
            printf("\nTotal cost: %d\n", totalCost);
            return;
        }

        totalCost += costToNext;
        current = nextNode;
    }
}

int main()
{
    hillClimbing(0, 6);
    return 0;
}
