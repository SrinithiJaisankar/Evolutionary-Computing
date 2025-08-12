#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define N 7
#define MAX_QUEUE 1000
#define MAX_PATH_LEN 20

// Graph adjacency matrix based on your edges:
int graph[N][N] = {
    // s  a  b  d  c  e  g
    {0, 3, 5, 0, 0, 0, 0},  // s(0)
    {0, 0, 4, 3, 0, 0, 0},  // a(1)
    {0, 0, 0, 0, 5, 0, 0},  // b(2)
    {0, 0, 0, 0, 0, 0, 5},  // d(3)
    {0, 0, 0, 0, 0, 6, 0},  // c(4)
    {0, 0, 0, 0, 0, 0, 0},  // e(5)
    {0, 0, 0, 0, 0, 0, 0}   // g(6)
};

typedef struct {
    int lastNode;
    int costSoFar;
    int path[MAX_PATH_LEN];
    int pathLen;
} Node;

typedef struct {
    Node data[MAX_QUEUE];
    int size;
} PriorityQueue;

// Min-heap based priority queue functions for costSoFar

void pq_init(PriorityQueue *pq) {
    pq->size = 0;
}

void pq_swap(Node *a, Node *b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

void pq_push(PriorityQueue *pq, Node node) {
    if (pq->size >= MAX_QUEUE) {
        printf("Queue overflow\n");
        return;
    }
    int i = pq->size++;
    pq->data[i] = node;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (pq->data[parent].costSoFar <= pq->data[i].costSoFar) break;
        pq_swap(&pq->data[parent], &pq->data[i]);
        i = parent;
    }
}

Node pq_top(PriorityQueue *pq) {
    return pq->data[0];
}

void pq_pop(PriorityQueue *pq) {
    if (pq->size == 0) return;
    pq->data[0] = pq->data[--pq->size];
    int i = 0;
    while (1) {
        int left = 2*i + 1;
        int right = 2*i + 2;
        int smallest = i;
        if (left < pq->size && pq->data[left].costSoFar < pq->data[smallest].costSoFar)
            smallest = left;
        if (right < pq->size && pq->data[right].costSoFar < pq->data[smallest].costSoFar)
            smallest = right;
        if (smallest == i) break;
        pq_swap(&pq->data[i], &pq->data[smallest]);
        i = smallest;
    }
}

bool node_in_path(Node *node, int candidate) {
    for (int i = 0; i < node->pathLen; i++) {
        if (node->path[i] == candidate) return true;
    }
    return false;
}

void branch_and_bound(int start, int goal) {
    PriorityQueue pq;
    pq_init(&pq);

    Node startNode;
    startNode.lastNode = start;
    startNode.costSoFar = 0;
    startNode.path[0] = start;
    startNode.pathLen = 1;
    pq_push(&pq, startNode);

    while (pq.size > 0) {
        Node current = pq_top(&pq);
        pq_pop(&pq);

        if (current.lastNode == goal) {
            printf("Branch and Bound shortest path:\n");
            for (int i = 0; i < current.pathLen; i++) {
                printf("%d ", current.path[i]);
            }
            printf("\nTotal cost: %d  Number of nodes: %d\n", current.costSoFar, current.pathLen);
            return;
        }

        for (int i = 0; i < N; i++) {
            int cost = graph[current.lastNode][i];
            if (cost > 0 && !node_in_path(&current, i)) {
                Node next = current;
                next.lastNode = i;
                next.costSoFar += cost;
                next.path[next.pathLen++] = i;
                pq_push(&pq, next);
            }
        }
    }

    printf("No path found from %d to %d.\n", start, goal);
}

int main() {
    branch_and_bound(0, 6);
    return 0;
}
