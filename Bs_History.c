#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define N 7         // Number of nodes
#define MAX_PATHS 100
#define BEAM_WIDTH 2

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

// Beam search with history tracking
void beamSearchWithHistory(int start, int goal)
{
    int paths[MAX_PATHS][N];      // Store paths
    int pathCosts[MAX_PATHS];     // Store costs
    int pathLens[MAX_PATHS];      // Store path lengths
    int numPaths = 1;

    bool visited[N] = {false};    // Global visited set

    // Initialize starting path
    paths[0][0] = start;
    pathCosts[0] = 0;
    pathLens[0] = 1;
    visited[start] = true;

    while (numPaths > 0)
    {
        int newPaths[MAX_PATHS][N];
        int newCosts[MAX_PATHS];
        int newLens[MAX_PATHS];
        int newCount = 0;

        // Expand all current paths
        for (int p = 0; p < numPaths; p++)
        {
            int lastNode = paths[p][pathLens[p] - 1];

            if (lastNode == goal)
            {
                // Goal found
                printf("Beam Search with History Path:\n");
                for (int i = 0; i < pathLens[p]; i++)
                    printf("%d ", paths[p][i]);
                printf("\nTotal cost: %d\n", pathCosts[p]);
                return;
            }

            // Expand neighbors
            for (int i = 0; i < N; i++)
            {
                if (graph[lastNode][i] > 0 && !visited[i])
                {
                    // Copy current path to new path and append neighbor i
                    for (int j = 0; j < pathLens[p]; j++)
                        newPaths[newCount][j] = paths[p][j];
                    newPaths[newCount][pathLens[p]] = i;
                    newLens[newCount] = pathLens[p] + 1;
                    newCosts[newCount] = pathCosts[p] + graph[lastNode][i];
                    newCount++;
                }
            }
        }

        if (newCount == 0)
        {
            printf("No more expansions possible. Goal not found.\n");
            return;
        }

        // Select top BEAM_WIDTH paths by cost + heuristic
        int selected[MAX_PATHS] = {0};
        int nextPaths = (newCount < BEAM_WIDTH) ? newCount : BEAM_WIDTH;

        int tempPaths[MAX_PATHS][N];
        int tempCosts[MAX_PATHS];
        int tempLens[MAX_PATHS];

        for (int b = 0; b < nextPaths; b++)
        {
            int bestIdx = -1;
            int bestScore = INT_MAX;
            for (int i = 0; i < newCount; i++)
            {
                if (!selected[i])
                {
                    int lastNode = newPaths[i][newLens[i] - 1];
                    int score = newCosts[i] + heuristic[lastNode];
                    if (score < bestScore)
                    {
                        bestScore = score;
                        bestIdx = i;
                    }
                }
            }
            if (bestIdx != -1)
            {
                selected[bestIdx] = 1;
                for (int j = 0; j < newLens[bestIdx]; j++)
                    tempPaths[b][j] = newPaths[bestIdx][j];
                tempLens[b] = newLens[bestIdx];
                tempCosts[b] = newCosts[bestIdx];

                // Mark last node visited to avoid duplicates in future
                int lastNode = newPaths[bestIdx][newLens[bestIdx] - 1];
                visited[lastNode] = true;
            }
        }

        // Update current paths with selected best paths
        for (int i = 0; i < nextPaths; i++)
        {
            for (int j = 0; j < tempLens[i]; j++)
                paths[i][j] = tempPaths[i][j];
            pathLens[i] = tempLens[i];
            pathCosts[i] = tempCosts[i];
        }
        numPaths = nextPaths;
    }
}

int main()
{
    beamSearchWithHistory(0, 6);
    return 0;
}
