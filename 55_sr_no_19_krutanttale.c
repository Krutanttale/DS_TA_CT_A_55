#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 10
#define NIL -1

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    struct Node* adj_lists[MAX_VERTICES];
    int V;
};

int disc[MAX_VERTICES];
int low[MAX_VERTICES];
int parent[MAX_VERTICES];
int timer;
bool has_articulation_point;
int visited_count;

struct Node* create_node(int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

void add_edge(struct Graph* graph, int src, int dest) {
    struct Node* newNode = create_node(dest);
    newNode->next = graph->adj_lists[src];
    graph->adj_lists[src] = newNode;

    newNode = create_node(src);
    newNode->next = graph->adj_lists[dest];
    graph->adj_lists[dest] = newNode;
}

void initialize_graph(struct Graph* graph, int V) {
    graph->V = V;
    for (int i = 0; i < V; i++) {
        graph->adj_lists[i] = NULL;
    }
}

void dfs_connect(struct Graph* graph, int u, bool *visited) {
    visited[u] = true;
    visited_count++;

    struct Node* temp = graph->adj_lists[u];
    while (temp != NULL) {
        int v = temp->vertex;
        if (!visited[v]) {
            dfs_connect(graph, v, visited);
        }
        temp = temp->next;
    }
}

bool is_connected(struct Graph* graph) {
    bool visited[MAX_VERTICES];
    visited_count = 0;

    if (graph->V <= 1) return true;

    for (int i = 0; i < graph->V; i++) visited[i] = false;

    dfs_connect(graph, 0, visited);

    return visited_count == graph->V;
}

void ap_util(struct Graph* graph, int u) {
    disc[u] = low[u] = ++timer;
    int children = 0;
    struct Node* temp = graph->adj_lists[u];

    while (temp != NULL) {
        int v = temp->vertex;

        if (v == parent[u]) {
            temp = temp->next;
            continue;
        }

        if (disc[v] != NIL) {
            low[u] = (low[u] < disc[v]) ? low[u] : disc[v];
        } else {
            children++;
            parent[v] = u;
            ap_util(graph, v);

            low[u] = (low[u] < low[v]) ? low[u] : low[v];

            if (parent[u] == NIL && children > 1) {
                has_articulation_point = true;
            }

            if (parent[u] != NIL && low[v] >= disc[u]) {
                has_articulation_point = true;
            }
        }
        temp = temp->next;
    }
}

bool is_biconnected(struct Graph* graph) {
    if (!is_connected(graph)) {
        return false;
    }

    timer = 0;
    has_articulation_point = false;

    for (int i = 0; i < graph->V; i++) {
        disc[i] = NIL;
        low[i] = NIL;
        parent[i] = NIL;
    }

    ap_util(graph, 0);

    return !has_articulation_point;
}

int main() {
    struct Graph* g1 = (struct Graph*)malloc(sizeof(struct Graph));
    initialize_graph(g1, 5);

    add_edge(g1, 0, 1);
    add_edge(g1, 1, 2);
    add_edge(g1, 2, 3);
    add_edge(g1, 3, 4);
    add_edge(g1, 4, 0);

    printf("--- Test Case 1: Biconnected Graph ---\n");
    printf("Graph 1 (Cycle 0-1-2-3-4): %s\n", is_biconnected(g1) ? "BICONNECTED (True)" : "NOT BICONNECTED (False)");

    printf("\n");

    struct Graph* g2 = (struct Graph*)malloc(sizeof(struct Graph));
    initialize_graph(g2, 5);

    add_edge(g2, 0, 1);
    add_edge(g2, 1, 2);
    add_edge(g2, 2, 3);
    add_edge(g2, 2, 4);

    printf("--- Test Case 2: Non-Biconnected Graph (AP at 2) ---\n");
    printf("Graph 2 (Line/Star structure): %s\n", is_biconnected(g2) ? "BICONNECTED (True)" : "NOT BICONNECTED (False)");

    printf("\n");

    struct Graph* g3 = (struct Graph*)malloc(sizeof(struct Graph));
    initialize_graph(g3, 5);

    add_edge(g3, 0, 1);
    add_edge(g3, 2, 3);

    printf("--- Test Case 3: Disconnected Graph ---\n");
    printf("Graph 3 (Two separate edges): %s\n", is_biconnected(g3) ? "BICONNECTED (True)" : "NOT BICONNECTED (False)");

    free(g1);
    free(g2);
    free(g3);

    return 0;
}
