#ifndef FIFTH_H
#define FIFTH_H

#include <stdio.h>
#include <limits.h>
#include <stdlib.h>

#define N 9  
#define MAX_EDGES 100 
#define INF INT_MAX

typedef struct {
    int u; // начало (откуда) - добавлено для удобства хранения списка ребер
    int v; // конец (куда)
    int w; // вес
} GraphEdge;


typedef struct {
    int n;                      // число вершин
    int m;                      // число ребер
    GraphEdge edges[MAX_EDGES]; // массив всех ребер
} GraphContext;

int FIFTHLAB();
void initGraph(GraphContext *g);
void addEdge(GraphContext *g, int u, int v, int w);
int AlgFordBel(GraphContext *g);
int AlgFloUor(GraphContext *g);

#endif
