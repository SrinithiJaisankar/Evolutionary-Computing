#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define N 7
#define MAX_QUEUE 10000
#define MAX_PATH_LEN 20

// Graph adjacency matrix with weights
int graph[N][N] = {
    {0, 3, 5, 0, 0, 0, 0},  // 0 (s)
    {0, 0, 4, 3, 0, 0, 0},  // 1 (a)
    {0, 0, 0, 0, 5, 0, 6},  // 2 (b)
    {0, 0, 0, 0, 0, 0, 5},  // 3 (d)
    {0, 0, 0, 0, 0, 6, 7},  // 4 (c)
    {0, 0, 0, 0, 0, 0, 4},  // 5 (e)
    {0, 0, 0, 0, 0, 0, 0}   // 6 (g)
};

// Heuristic estimates to node 6 (goal)
int heuristic[N] = {10, 8, 6, 3, 8, 10, 0};

typedef struct {
    int lastNode;
    int costSoFar;       // g(n)
    int path[MAX_PATH_LEN];
    int pathLen;
    int priority;        // f(n) = g(n) + h(n)
} Node;

typedef struct {
    Node data[MAX_QUEUE];
    int size;
} PriorityQueue;

void pq_init(PriorityQueue *pq) { pq->size = 0; }

void pq_swap(Node *a, Node *b) {
    Node t = *a;
    *a = *b;
    *b = t;
}

void pq_push(PriorityQueue *pq, Node node) {
    if (pq->size >= MAX_QUEUE) {
        printf("Queue overflow\n");
        return;
    }
    int i = pq->size++;
    pq->data[i] = node;

    while (i > 0) {
        int parent = (i-1)/2;
        if (pq->data[parent].priority <= pq->data[i].priority) break;
        pq_swap(&pq->data[parent], &pq->data[i]);
        i = parent;
    }
}

Node pq_top(PriorityQueue *pq) { return pq->data[0]; }

void pq_pop(PriorityQueue *pq) {
    if (pq->size == 0) return;
    pq->data[0] = pq->data[--pq->size];
    int i = 0;

    while (1) {
        int left = 2*i + 1;
        int right = 2*i + 2;
        int smallest = i;

        if (left < pq->size && pq->data[left].priority < pq->data[smallest].priority)
            smallest = left;

        if (right < pq->size && pq->data[right].priority < pq->data[smallest].priority)
            smallest = right;

        if (smallest == i) break;

        pq_swap(&pq->data[i], &pq->data[smallest]);
        i = smallest;
    }
}

// Check if node is already in path (history) to avoid cycles
bool node_in_path(Node *node, int candidate) {
    for (int i = 0; i < node->pathLen; i++) {
        if (node->path[i] == candidate)
            return true;
    }
    return false;
}

void branch_bound_estimated_heuristic(int start, int goal) {
    PriorityQueue pq;
    pq_init(&pq);

    Node startNode;
    startNode.lastNode = start;
    startNode.costSoFar = 0;
    startNode.path[0] = start;
    startNode.pathLen = 1;
    startNode.priority = heuristic[start];

    pq_push(&pq, startNode);

    while (pq.size > 0) {
        Node current = pq_top(&pq);
        pq_pop(&pq);

        if (current.lastNode == goal) {
            printf("Shortest path found:\n");
            for (int i = 0; i < current.pathLen; i++) {
                printf("%d ", current.path[i]);
            }
            printf("\nTotal cost: %d\n", current.costSoFar);
            return;
        }

        for (int i = 0; i < N; i++) {
            int edgeCost = graph[current.lastNode][i];
            if (edgeCost > 0 && !node_in_path(&current, i)) {
                Node next = current;
                next.lastNode = i;
                next.costSoFar += edgeCost;
                next.path[next.pathLen++] = i;
                next.priority = next.costSoFar + heuristic[i];  // f = g + h
                pq_push(&pq, next);
            }
        }
    }

    printf("No path found from %d to %d.\n", start, goal);
}

int main() {
    branch_bound_estimated_heuristic(0, 6);
    return 0;
}
