#include <stdio.h>
#include <stdbool.h>

#define NODES 7
#define INF 999

// Adjacency matrix with given costs
int cost[NODES][NODES] = {
    //  S   A   B   C   D   E   G
    {INF,  3,  5, INF, INF, INF, INF}, // S(0)
    {INF, INF, INF, INF,  3, INF,  7}, // A(1)
    {INF, INF, INF,  4, INF, INF,  6}, // B(2)
    {INF, INF, INF, INF, INF,  6,  7}, // C(3)
    {INF, INF, INF, INF, INF, INF,  5}, // D(4)
    {INF, INF, INF, INF, INF, INF, INF}, // E(5)
    {INF, INF, INF, INF, INF, INF, INF}  // G(6)
};

bool visited[NODES];

int get_best_neighbor(int current) {
    int best = -1;
    int bestCost = INF;

    for (int i = 0; i < NODES; i++) {
        if (cost[current][i] != INF && !visited[i]) {
            if (cost[current][i] < bestCost) {
                bestCost = cost[current][i];
                best = i;
            }
        }
    }
    return best;
}

void hill_climbing(int start, int goal) {
    int current = start;
    visited[current] = true;
    printf("Hill Climbing Result:\nPath found: %d ", current);

    while (current != goal) {
        int next = get_best_neighbor(current);
        if (next == -1) {
            printf("\nNo path found!\n");
            return;
        }
        current = next;
        visited[current] = true;
        printf("%d ", current);

        if (current == goal) {           
            return;
        }
    }
}

int main() {
    for (int i = 0; i < NODES; i++) visited[i] = false;
    hill_climbing(0, 6); // From S(0) to G(6)
    return 0;
}
