#ifndef FIFTH_H
#define FIFTH_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define N 9
#define INF INT_MAX

typedef struct ListNode {
    int length;
    int vertex;
    struct ListNode* next;
} ListNode;

typedef struct AdjList {
    ListNode* head;
} AdjList;

typedef struct GraphContext {
    AdjList* vertices;
    int vertices_count;
} GraphContext;

GraphContext* createGraph(int vertices);
void addEdge(GraphContext* graph, int src, int dest, int weight);
void freeGraph(GraphContext* graph);
int AlgFordBel(GraphContext* graph);
int AlgFloUor(GraphContext* graph);
int FIFTHLAB();

#endif
