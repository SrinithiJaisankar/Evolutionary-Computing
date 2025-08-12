#include <stdio.h>

#define NODES 7
#define STACK_SIZE 100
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

// ================= DFS =================
int visitedDFS[NODES] = {0};
int parentDFS[NODES];

int DFS_found = 0;

void DFS(int current, int goal) {
    visitedDFS[current] = 1;

    if (current == goal) {
        DFS_found = 1;
        return;
    }

    for (int i = 0; i < NODES; i++) {
        if (graph[current][i] && !visitedDFS[i]) {
            parentDFS[i] = current;
            DFS(i, goal);
            if (DFS_found) return; // Stop once goal is found
        }
    }
}

void runDFS(int start, int goal) {
    for (int i = 0; i < NODES; i++) {
        visitedDFS[i] = 0;
        parentDFS[i] = -1;
    }
    DFS_found = 0;

    DFS(start, goal);

    if (DFS_found) {
        int path[NODES], pathIndex = 0;
        int temp = goal;
        while (temp != -1) {
            path[pathIndex++] = temp;
            temp = parentDFS[temp];
        }
        printf("DFS Result:\nPath found: ");
        for (int i = pathIndex - 1; i >= 0; i--)
            printf("%d ", path[i]);
        printf("\n");
    } else {
        printf("DFS Result:\nNo path found.\n");
    }
}

// ================= BFS =================
int visitedBFS[NODES] = {0};
int parentBFS[NODES];

void runBFS(int start, int goal) {
    int queue[QUEUE_SIZE];
    int front = 0, rear = 0;

    for (int i = 0; i < NODES; i++) {
        visitedBFS[i] = 0;
        parentBFS[i] = -1;
    }

    visitedBFS[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int current = queue[front++];

        if (current == goal) {
            int path[NODES], pathIndex = 0;
            int temp = goal;
            while (temp != -1) {
                path[pathIndex++] = temp;
                temp = parentBFS[temp];
            }
            printf("BFS Result:\nPath found: ");
            for (int i = pathIndex - 1; i >= 0; i--)
                printf("%d ", path[i]);
            printf("\n");
            return;
        }

        for (int i = 0; i < NODES; i++) {
            if (graph[current][i] && !visitedBFS[i]) {
                visitedBFS[i] = 1;
                parentBFS[i] = current;
                queue[rear++] = i;
            }
        }
    }

    printf("BFS Result:\nNo path found.\n");
}

// ================= MAIN =================
int main() {
    int start = 0; // S
    int goal = 6;  // G

    runDFS(start, goal);
    runBFS(start, goal);

    return 0;
}
