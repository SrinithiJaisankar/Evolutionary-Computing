#include <stdio.h>

#define NODES 7   // Number of nodes (S, A, B, C, D, E, G)
#define MAX_PATH 20

// Let's label the nodes as numbers for simplicity
// S=0, A=1, B=2, C=3, D=4, E=5, G=6
int graph[NODES][NODES] = {
    //S  A  B  C  D  E  G
    {0, 1, 1, 0, 0, 0, 0}, // S → A, S → B
    {0, 0, 1, 0, 1, 0, 0}, // A → B, A → D
    {0, 0, 0, 1, 0, 0, 0}, // B → C
    {0, 0, 0, 0, 0, 1, 0}, // C → E
    {0, 0, 0, 0, 0, 0, 1}, // D → G
    {0, 0, 0, 0, 0, 0, 0}, // E (no outgoing)
    {0, 0, 0, 0, 0, 0, 0}  // G (goal)
};

char *names[] = {"S", "A", "B", "C", "D", "E", "G"}; // For pretty printing

int path[MAX_PATH]; // Store current path
int pathLen = 0;

// Function to explore all possible paths from 'current' to 'goal'
void explorePaths(int current, int goal) {
    path[pathLen++] = current; // Add current node to path

    // If we reached the goal, print the path
    if (current == goal) {
        for (int i = 0; i < pathLen; i++) {
            printf("%s", names[path[i]]);
            if (i < pathLen - 1) printf(" → ");
        }
        printf("\n");
    } else {
        // Try visiting each connected node
        for (int next = 0; next < NODES; next++) {
            if (graph[current][next] == 1) {
                explorePaths(next, goal);
            }
        }
    }

    pathLen--; // Remove last node (backtrack)
}

int main() {
    printf("All possible paths from S to G:\n");
    explorePaths(0, 6); // 0 = S, 6 = G
    return 0;
}
