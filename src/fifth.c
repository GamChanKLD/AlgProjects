#include "../include/fifth.h"

int s = 1;
int t = 5;

int raw_edges[][3] = {
    {1,2,5},{1,4,6},{1,7,19},{1,8,6},
    {2,3,5},{2,5,4},{3,7,2},{3,4,4},
    {4,9,6},{4,5,1},{5,6,9},{7,5,6},
    {7,9,1},{7,8,4},{8,5,4},{9,1,16}
};
int M_RAW = sizeof(raw_edges) / sizeof(raw_edges[0]);

int FIFTHLAB() {
    GraphContext* graph = createGraph(N + 1);

    for (int i = 0; i < M_RAW; i++) {
        addEdge(graph, raw_edges[i][0], raw_edges[i][1], raw_edges[i][2]);
    }

    AlgFordBel(graph);
    AlgFloUor(graph);

    freeGraph(graph);

    return 0;
}

GraphContext* createGraph(int vertices) {
    GraphContext* graph = (GraphContext*)malloc(sizeof(GraphContext));
    graph->vertices_count = vertices;
    graph->vertices = (AdjList*)malloc(vertices * sizeof(AdjList));

    for (int i = 0; i < vertices; i++) {
        graph->vertices[i].head = NULL;
    }
    return graph;
}

void addEdge(GraphContext* graph, int src, int dest, int weight) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    newNode->vertex = dest;
    newNode->length = weight;
    newNode->next = graph->vertices[src].head;
    graph->vertices[src].head = newNode;
}

void freeGraph(GraphContext* graph) {
    for (int i = 0; i < graph->vertices_count; i++) {
        ListNode* temp = graph->vertices[i].head;
        while (temp) {
            ListNode* toFree = temp;
            temp = temp->next;
            free(toFree);
        }
    }
    free(graph->vertices);
    free(graph);
}

int AlgFordBel(GraphContext* graph) {
    int dist[N + 1];
    int parent[N + 1];

    for (int i = 1; i <= N; ++i) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[s] = 0;

    for (int k = 1; k < N; ++k) { 
        int any = 0;
        
        for (int u = 1; u <= N; u++) {
            ListNode* edge = graph->vertices[u].head;
            while (edge != NULL) {
                int v = edge->vertex;
                int w = edge->length;

                if (dist[u] != INF && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    any = 1;
                }
                edge = edge->next;
            }
        }
        if (!any) break;
    }

    if (dist[t] == INF) {
        printf("Вершина %d недостижима из %d\n", t, s);
        return 0;
    }

    printf("Результат Алгоритма Форда-Беллмана\n");
    printf("Кратчайшее расстояние из %d в %d = %d\n", s, t, dist[t]);

    int path[N + 1];
    int len = 0;
    for (int v = t; v != -1 && v != 0; v = parent[v]) {
        path[len++] = v;
        if (v == s) break;
    }

    printf("Путь: ");
    for (int i = len - 1; i >= 0; --i) {
        printf("%d", path[i]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
    return 1;
}

int AlgFloUor(GraphContext* graph) {
    int d[N + 1][N + 1];
    int next[N + 1][N + 1];

    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= N; ++j) {
            d[i][j] = (i == j) ? 0 : INF;
            next[i][j] = -1;
        }
    }

    for (int u = 1; u <= N; u++) {
        ListNode* edge = graph->vertices[u].head;
        while (edge != NULL) {
            int v = edge->vertex;
            int w = edge->length;
            if (w < d[u][v]) {
                d[u][v] = w;
                next[u][v] = v;
            }
            edge = edge->next;
        }
    }

    for (int k = 1; k <= N; ++k) {
        for (int i = 1; i <= N; ++i) {
            for (int j = 1; j <= N; ++j) {
                if (d[i][k] < INF && d[k][j] < INF && d[i][j] > d[i][k] + d[k][j]) {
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
             printf(" -> (обрыв пути)"); 
             break; 
        }
        printf(" -> %d", curr);
    }
    printf("\n");

    return 0;
}
