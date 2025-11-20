#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 10

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    int V;
    struct Node* adj_lists[MAX_VERTICES];
    int in_degree[MAX_VERTICES];
};

int queue[MAX_VERTICES];
int front = -1;
int rear = -1;

void enqueue(int data) {
    if (rear == MAX_VERTICES - 1) return;
    if (front == -1) front = 0;
    queue[++rear] = data;
}

int dequeue() {
    int data;
    if (front == -1 || front > rear) {
        return -1;
    }
    data = queue[front++];
    if (front > rear) {
        front = rear = -1;
    }
    return data;
}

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

    graph->in_degree[dest]++;
}

void initialize_graph(struct Graph* graph, int V) {
    graph->V = V;
    for (int i = 0; i < V; i++) {
        graph->adj_lists[i] = NULL;
        graph->in_degree[i] = 0;
    }
}

void topological_sort(struct Graph* graph) {
    int i, count = 0;
    int sorted_order[MAX_VERTICES];

    for (i = 0; i < graph->V; i++) {
        if (graph->in_degree[i] == 0) {
            enqueue(i);
        }
    }

    while (front != -1) {
        int u = dequeue();
        sorted_order[count++] = u;

        struct Node* temp = graph->adj_lists[u];

        while (temp != NULL) {
            int v = temp->vertex;

            graph->in_degree[v]--;

            if (graph->in_degree[v] == 0) {
                enqueue(v);
            }
            temp = temp->next;
        }
    }

    if (count != graph->V) {
        printf("\nError: The graph contains a cycle. Topological sort is not possible.\n");
    } else {
        printf("\nTopological Sort Order: ");
        for (i = 0; i < graph->V; i++) {
            printf("%d ", sorted_order[i]);
        }
        printf("\n");
    }
}

int main() {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    initialize_graph(graph, 6);

    add_edge(graph, 5, 2);
    add_edge(graph, 5, 0);
    add_edge(graph, 4, 0);
    add_edge(graph, 4, 1);
    add_edge(graph, 2, 3);
    add_edge(graph, 3, 1);

    printf("Graph initialized (6 vertices). Edges: 5->2, 5->0, 4->0, 4->1, 2->3, 3->1\n");

    topological_sort(graph);

    printf("\n--- Test Case: Graph with Cycle ---\n");
    struct Graph* cycle_graph = (struct Graph*)malloc(sizeof(struct Graph));
    initialize_graph(cycle_graph, 3);
    add_edge(cycle_graph, 0, 1);
    add_edge(cycle_graph, 1, 2);
    add_edge(cycle_graph, 2, 0);

    topological_sort(cycle_graph);

    free(graph);
    free(cycle_graph);

    return 0;
}
