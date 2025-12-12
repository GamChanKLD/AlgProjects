#include "../include/fifth.h"

int s = 1; // начальная вершина
int t = 5; // конечная вершина

int FIFTHLAB() {
    GraphContext g;
    
    initGraph(&g);

    AlgFordBel(&g);
    AlgFloUor(&g);

    return 0;
}

void addEdge(GraphContext *g, int u, int v, int w) {
    if (g->m < MAX_EDGES) {
        g->edges[g->m].u = u;
        g->edges[g->m].v = v;
        g->edges[g->m].w = w;
        g->m++;
    } else {
        printf("Ошибка: слишком много ребер!\n");
    }
}

void initGraph(GraphContext *g) {
    g->n = N;
    g->m = 0;

    int raw_edges[][3] = {
        {1, 2, 5}, {1, 4, 6}, {1, 7, 19}, {1, 8, 6},
        {2, 3, 5}, {2, 5, 4}, {3, 7, 2}, {3, 4, 4},
        {4, 9, 6}, {4, 5, 1}, {5, 6, 9}, {7, 5, 6},
        {7, 9, 1}, {7, 8, 4}, {8, 5, 4}, {9, 1, 16}
    };

    int M = sizeof(raw_edges) / sizeof(raw_edges[0]);
    for (int i = 0; i < M; ++i)
        addEdge(g, raw_edges[i][0], raw_edges[i][1], raw_edges[i][2]);
}

int AlgFordBel(GraphContext *g) {
    int dist[N + 1];
    int parent[N + 1];

    for (int i = 1; i <= N; ++i) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[s] = 0;

    for (int k = 0; k < g->n - 1; ++k) {
        int changed = 0;
        for (int j = 0; j < g->m; ++j) {
            int u = g->edges[j].u;
            int v = g->edges[j].v;
            int w = g->edges[j].w;

            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                changed = 1;
            }
        }
        if (!changed) break;
    }

    if (dist[t] == INF) {
        printf("Вершина %d недостижима из %d\n", t, s);
        return 0;
    }

    printf("Результат Алгоритма Форда-Беллмана\n");
    printf("Кратчайшее расстояние из %d в %d = %d\n", s, t, dist[t]);

    int path[N + 1];
    int len = 0;
    int curr = t;
    int count = 0;
    while(curr != -1 && count <= N) {
        path[len++] = curr;
        if (curr == s) break; 
        curr = parent[curr];
        count++;
    }

    printf("Путь: ");
    for (int i = len - 1; i >= 0; --i) {
        printf("%d", path[i]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");

    return 0;
}

int AlgFloUor(GraphContext *g) {
    int d[N + 1][N + 1];
    int next[N + 1][N + 1];

    for (int i = 1; i <= g->n; ++i) {
        for (int j = 1; j <= g->n; ++j) {
            d[i][j] = (i == j) ? 0 : INF;
            next[i][j] = (i == j) ? i : -1; 
        }
    }

    for (int j = 0; j < g->m; ++j) {
        int u = g->edges[j].u;
        int v = g->edges[j].v;
        int w = g->edges[j].w;
        
        if (w < d[u][v]) {
            d[u][v] = w;
            next[u][v] = v;
        }
    }

    for (int k = 1; k <= g->n; ++k) {
        for (int i = 1; i <= g->n; ++i) {
            if (d[i][k] == INF) continue;
            for (int j = 1; j <= g->n; ++j) {
                if (d[k][j] == INF) continue;
                
                if (d[i][j] > d[i][k] + d[k][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }

    printf("\nРезультат Алгоритма Флойда-Уоршелла\n");
    if (d[s][t] >= INF) {
        printf("Путь из %d в %d не существует\n", s, t);
        return 1;
    }

    printf("Кратчайшее расстояние из %d в %d = %d\n", s, t, d[s][t]);
    printf("Путь: %d", s);
    int curr = s;
    while (curr != t) {
        curr = next[curr][t];
        if (curr == -1) {
            printf(" -> Ошибка пути");
            break;
        }
        printf(" -> %d", curr);
    }
    printf("\n");

    return 0;
}
