#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define N 7
#define MAX_QUEUE 10000
#define MAX_PATH_LEN 20

int graph[N][N] = {
    {0, 3, 5, 0, 0, 0, 0},  // s (0)
    {0, 0, 4, 3, 0, 0, 0},  // a (1)
    {0, 0, 0, 0, 5, 0, 0},  // b (2)
    {0, 0, 0, 0, 0, 0, 5},  // d (3)
    {0, 0, 0, 0, 0, 6, 0},  // c (4)
    {0, 0, 0, 0, 0, 0, 0},  // e (5)
    {0, 0, 0, 0, 0, 0, 0}   // g (6)
};

int heuristic[N] = {10, 8, 6, 3, 8, 10, 0};

typedef struct {
    int lastNode;
    int costSoFar;
    int path[MAX_PATH_LEN];
    int pathLen;
    int priority;  // costSoFar + heuristic
} Node;

typedef struct {
    Node data[MAX_QUEUE];
    int size;
} PriorityQueue;

void pq_init(PriorityQueue *pq) { pq->size = 0; }
void pq_swap(Node *a, Node *b) { Node t = *a; *a = *b; *b = t; }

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
        int left = 2*i + 1, right = 2*i + 2, smallest = i;
        if (left < pq->size && pq->data[left].priority < pq->data[smallest].priority) smallest = left;
        if (right < pq->size && pq->data[right].priority < pq->data[smallest].priority) smallest = right;
        if (smallest == i) break;
        pq_swap(&pq->data[i], &pq->data[smallest]);
        i = smallest;
    }
}

bool node_in_path(Node *node, int candidate) {
    for (int i = 0; i < node->pathLen; i++)
        if (node->path[i] == candidate) return true;
    return false;
}

void branch_bound_heuristic_all_paths(int start, int goal) {
    PriorityQueue pq;
    pq_init(&pq);

    Node startNode = {start, 0, {start}, 1, heuristic[start]};
    pq_push(&pq, startNode);

    int pathCount = 0;

    while (pq.size > 0) {
        Node current = pq_top(&pq);
        pq_pop(&pq);

        if (current.lastNode == goal) {
            printf("Path %d: ", ++pathCount);
            for (int i = 0; i < current.pathLen; i++)
                printf("%d ", current.path[i]);
            printf(" Total cost: %d  Nodes: %d\n", current.costSoFar, current.pathLen);
            // Do not return; continue to find more paths
            continue;
        }

        for (int i = 0; i < N; i++) {
            int cost = graph[current.lastNode][i];
            if (cost > 0 && !node_in_path(&current, i)) {
                Node next = current;
                next.lastNode = i;
                next.costSoFar += cost;
                next.path[next.pathLen++] = i;
                next.priority = next.costSoFar + heuristic[i];
                pq_push(&pq, next);
            }
        }
    }

    if (pathCount == 0)
        printf("No path found from %d to %d.\n", start, goal);
}

int main() {
    branch_bound_heuristic_all_paths(0, 6);
    return 0;
}
