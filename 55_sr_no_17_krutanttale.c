#include <stdio.h>
#define MAX 5
struct Node
{
    int vertex;
    struct Node* next;
};

struct Graph
{
    struct Node* adj_lists[MAX];
    int visited[MAX];
};

int queue[MAX];
int front = -1;
int rear = -1;

void enqueue(int data)
{
    if (rear == MAX - 1)
    {
        return;
    }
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

    newNode = create_node(src);
    newNode->next = graph->adj_lists[dest];
    graph->adj_lists[dest] = newNode;
}

void initialize_graph(struct Graph* graph) {
    int i;
    for (i = 0; i < MAX; i++) {
        graph->adj_lists[i] = NULL;
        graph->visited[i] = 0;
    }
}

void bfs(struct Graph* graph, int start_vertex) {
    int i;
    struct Node* temp;

    for (i = 0; i < MAX;i++) {
        graph->visited[i] = 0;
    }
    front = rear = -1;

    graph->visited[start_vertex] = 1;
    enqueue(start_vertex);

    printf("BFS Traversal: ");

    while (front != -1) {
        int current_vertex = dequeue();
        printf("%d ", current_vertex);

        temp = graph->adj_lists[current_vertex];

        while (temp) {
            int adj_vertex = temp->vertex;
            if (graph->visited[adj_vertex] == 0) {
                graph->visited[adj_vertex] = 1;
                enqueue(adj_vertex);
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

void dfs(struct Graph* graph, int start_vertex) {
    struct Node* temp = graph->adj_lists[start_vertex];

    graph->visited[start_vertex] = 1;
    printf("%d ", start_vertex);

    while (temp != NULL) {
        int adj_vertex = temp->vertex;
        if (graph->visited[adj_vertex] == 0) {
            dfs(graph, adj_vertex);
        }
        temp = temp->next;
    }
}

int main() {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    initialize_graph(graph);

    add_edge(graph, 0, 1);
    add_edge(graph, 0, 2);
    add_edge(graph, 1, 3);
    add_edge(graph, 2, 4);
    add_edge(graph, 3, 4);

    printf("Graph created with vertices 0, 1, 2, 3, 4.\n");

    bfs(graph, 0);

    printf("DFS Traversal: ");
    int i;
    for (i = 0; i < MAX; i++) {
        graph->visited[i] = 0;
    }
    dfs(graph, 0);
    printf("\n");

    return 0;
}
