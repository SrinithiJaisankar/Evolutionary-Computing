#include <stdio.h>
#include <limits.h>

#define N 7 // Number of nodes

// Graph as adjacency matrix (edge added from 1 to 4 with cost 2)
int graph[N][N] = {
    {0, 3, 5, 0, 0, 0, 0}, // S (0)
    {0, 0, 0, 3, 2, 0, 7}, // A (1) -- Added edge to 4 with cost 2
    {0, 0, 0, 0, 4, 0, 6}, // B (2)
    {0, 0, 0, 0, 0, 0, 5}, // D (3)
    {0, 0, 0, 0, 0, 6, 7}, // C (4)
    {0, 0, 0, 0, 0, 0, 0}, // E (5)
    {0, 0, 0, 0, 0, 0, 0}  // G (6)
};

// Heuristic values (closer to G is smaller)
int heuristic[N] = {7, 5, 6, 3, 5, 9, 0};

// Beam width
#define BEAM_WIDTH 2

// Beam search implementation
void beamSearch(int start, int goal)
{
    int paths[100][N];  // Stores paths
    int pathCosts[100]; // Stores total costs
    int pathLens[100];  // Stores path lengths
    int numPaths = 1;

    // Initialize first path with start node
    paths[0][0] = start;
    pathCosts[0] = 0;
    pathLens[0] = 1;

    while (1)
    {
        int newPaths[100][N];
        int newCosts[100];
        int newLens[100];
        int newCount = 0;

        // Expand each current path
        for (int p = 0; p < numPaths; p++)
        {
            int lastNode = paths[p][pathLens[p] - 1];
            if (lastNode == goal)
            {
                // Found goal
                printf("Beam Search with Heuristic Path:\n");
                for (int i = 0; i < pathLens[p]; i++)
                    printf("%d ", paths[p][i]);
                printf("\nTotal cost: %d\n", pathCosts[p]);
                return;
            }
            // Try all neighbors
            for (int i = 0; i < N; i++)
            {
                if (graph[lastNode][i] > 0)
                {
                    for (int j = 0; j < pathLens[p]; j++)
                        newPaths[newCount][j] = paths[p][j];
                    newPaths[newCount][pathLens[p]] = i;
                    newLens[newCount] = pathLens[p] + 1;
                    newCosts[newCount] = pathCosts[p] + graph[lastNode][i];
                    newCount++;
                }
            }
        }

        // Select top BEAM_WIDTH paths based on cost + heuristic
        int selected[100] = {0};
        for (int b = 0; b < BEAM_WIDTH && b < newCount; b++)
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
                for (int j = 0; j < newLens[bestIdx]; j++)
                    paths[b][j] = newPaths[bestIdx][j];
                pathLens[b] = newLens[bestIdx];
                pathCosts[b] = newCosts[bestIdx];
                selected[bestIdx] = 1;
            }
        }
        numPaths = BEAM_WIDTH;
    }
}

int main()
{
    beamSearch(0, 6); // From S (0) to G (6)
    return 0;
}
