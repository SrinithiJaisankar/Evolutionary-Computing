#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define N 7
#define MAX_PATHS 100
#define MAX_PATH_LEN 20

int graph[N][N] = {
    {0, 3, 5, 0, 0, 0, 0}, // 0
    {0, 0, 0, 3, 2, 0, 7}, // 1
    {0, 0, 0, 0, 4, 0, 6}, // 2
    {0, 0, 0, 0, 0, 0, 5}, // 3
    {0, 0, 0, 0, 0, 6, 7}, // 4
    {0, 0, 0, 0, 0, 0, 0}, // 5
    {0, 0, 0, 0, 0, 0, 0}  // 6
};

typedef struct {
    int path[MAX_PATH_LEN];
    int length;    // Number of nodes in the path
    int cost;      // Total cost of the path
} PathInfo;

PathInfo paths[MAX_PATHS];
int pathsFound = 0;

// DFS to find all simple paths from current to goal
void dfs(int current, int goal, bool visited[], int path[], int pathLen, int cost) {
    if (pathsFound >= MAX_PATHS) return;

    visited[current] = true;
    path[pathLen] = current;
    pathLen++;

    if (current == goal) {
        // Store the found path info
        paths[pathsFound].length = pathLen;
        paths[pathsFound].cost = cost;
        for (int i = 0; i < pathLen; i++) {
            paths[pathsFound].path[i] = path[i];
        }
        pathsFound++;
    } else {
        for (int i = 0; i < N; i++) {
            if (graph[current][i] > 0 && !visited[i]) {
                dfs(i, goal, visited, path, pathLen, cost + graph[current][i]);
            }
        }
    }

    visited[current] = false;
}

// Comparator to sort paths by cost ascending
int cmpPaths(const void* a, const void* b) {
    PathInfo* p1 = (PathInfo*)a;
    PathInfo* p2 = (PathInfo*)b;
    return p1->cost - p2->cost;
}

int main() {
    bool visited[N] = {false};
    int path[MAX_PATH_LEN];

    dfs(0, 6, visited, path, 0, 0);

    if (pathsFound == 0) {
        printf("No paths found from 0 to 6.\n");
        return 0;
    }

    // Sort paths by cost (ascending)
    qsort(paths, pathsFound, sizeof(PathInfo), cmpPaths);

    printf("Oracle Search Results:\n");
    for (int i = 0; i < pathsFound; i++) {
        // Print the path nodes
        for (int j = 0; j < paths[i].length; j++) {
            printf("%d ", paths[i].path[j]);
        }
        // Print total cost and number of nodes
        printf("Total cost: %d  No of nodes: %d\n", paths[i].cost, paths[i].length);
    }

    return 0;
}
