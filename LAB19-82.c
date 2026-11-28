#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100   // maximum number of vertices

// Node in adjacency list
typedef struct AdjNode {
    int dest;
    struct AdjNode *next;
} AdjNode;

// Graph structure
typedef struct Graph {
    int V;                        // number of vertices
    AdjNode *adjLists[MAX_VERTICES];
    int visited[MAX_VERTICES];
} Graph;

// Queue for BFS
typedef struct Queue {
    int items[MAX_VERTICES];
    int front;
    int rear;
} Queue;

// Function prototypes
AdjNode* createAdjNode(int dest);
Graph* createGraph(int vertices);
void addEdge(Graph *graph, int src, int dest);
void printGraph(Graph *graph);

void dfsUtil(Graph *graph, int v);
void DFS(Graph *graph, int startVertex);

void BFS(Graph *graph, int startVertex);

Queue* createQueue();
int isEmpty(Queue *q);
void enqueue(Queue *q, int value);
int dequeue(Queue *q);

// Main
int main() {
    int V, E;
    printf("Enter number of vertices: ");
    scanf("%d", &V);
    if (V > MAX_VERTICES) {
        printf("Maximum vertices allowed = %d\n", MAX_VERTICES);
        return 1;
    }

    Graph *graph = createGraph(V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    printf("Enter each edge (src dest) [0-based indices]:\n");
    for (int i = 0; i < E; i++) {
        int src, dest;
        scanf("%d %d", &src, &dest);
        // add edge in both directions for undirected graph
        addEdge(graph, src, dest);
        addEdge(graph, dest, src);
    }

    printf("\nAdjacency List of the Graph:\n");
    printGraph(graph);

    int start;
    printf("\nEnter starting vertex for DFS: ");
    scanf("%d", &start);
    if (start < 0 || start >= V) {
        printf("Invalid start vertex\n");
    } else {
        printf("DFS traversal starting from %d: ", start);
        DFS(graph, start);
        printf("\n");
    }

    printf("Enter starting vertex for BFS: ");
    scanf("%d", &start);
    if (start < 0 || start >= V) {
        printf("Invalid start vertex\n");
    } else {
        printf("BFS traversal starting from %d: ", start);
        BFS(graph, start);
        printf("\n");
    }

    return 0;
}

// Create a new adjacency list node
AdjNode* createAdjNode(int dest) {
    AdjNode *newNode = (AdjNode*) malloc(sizeof(AdjNode));
    if (!newNode) {
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);
    }
    newNode->dest = dest;
    newNode->next = NULL;
    return newNode;
}

// Create a graph with V vertices
Graph* createGraph(int vertices) {
    Graph *graph = (Graph*) malloc(sizeof(Graph));
    if (!graph) {
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);
    }
    graph->V = vertices;
    for (int i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
        graph->visited[i] = 0;
    }
    return graph;
}

// Adds an edge src -> dest
void addEdge(Graph *graph, int src, int dest) {
    AdjNode *newNode = createAdjNode(dest);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;
}

// Print adjacency list representation
void printGraph(Graph *graph) {
    for (int v = 0; v < graph->V; v++) {
        AdjNode *temp = graph->adjLists[v];
        printf("%d: ", v);
        while (temp) {
            printf("%d -> ", temp->dest);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

// Utility for DFS (recursive)
void dfsUtil(Graph *graph, int v) {
    graph->visited[v] = 1;
    printf("%d ", v);
    AdjNode *adj = graph->adjLists[v];
    while (adj) {
        int u = adj->dest;
        if (!graph->visited[u]) {
            dfsUtil(graph, u);
        }
        adj = adj->next;
    }
}

// DFS traversal (handles disconnected graph)
void DFS(Graph *graph, int startVertex) {
    // reset visited
    for (int i = 0; i < graph->V; i++) {
        graph->visited[i] = 0;
    }
    // start from the given vertex
    dfsUtil(graph, startVertex);
    // to traverse disconnected parts
    for (int i = 0; i < graph->V; i++) {
        if (!graph->visited[i]) {
            dfsUtil(graph, i);
        }
    }
}

// BFS traversal
void BFS(Graph *graph, int startVertex) {
    // reset visited
    for (int i = 0; i < graph->V; i++) {
        graph->visited[i] = 0;
    }

    Queue *q = createQueue();

    graph->visited[startVertex] = 1;
    enqueue(q, startVertex);

    while (!isEmpty(q)) {
        int current = dequeue(q);
        printf("%d ", current);

        AdjNode *adj = graph->adjLists[current];
        while (adj) {
            int u = adj->dest;
            if (!graph->visited[u]) {
                graph->visited[u] = 1;
                enqueue(q, u);
            }
            adj = adj->next;
        }
    }

    // to cover disconnected parts
    for (int i = 0; i < graph->V; i++) {
        if (!graph->visited[i]) {
            graph->visited[i] = 1;
            enqueue(q, i);
            while (!isEmpty(q)) {
                int curr = dequeue(q);
                printf("%d ", curr);
                AdjNode *ad = graph->adjLists[curr];
                while (ad) {
                    int uu = ad->dest;
                    if (!graph->visited[uu]) {
                        graph->visited[uu] = 1;
                        enqueue(q, uu);
                    }
                    ad = ad->next;
                }
            }
        }
    }

    free(q);
}

// Queue helper functions
Queue* createQueue() {
    Queue *q = (Queue*) malloc(sizeof(Queue));
    if (!q) {
        fprintf(stderr, "Memory allocation error\n");
        exit(EXIT_FAILURE);
    }
    q->front = 0;
    q->rear = -1;
    return q;
}

int isEmpty(Queue *q) {
    return (q->rear < q->front);
}

void enqueue(Queue *q, int value) {
    if (q->rear == MAX_VERTICES - 1) {
        printf("Queue Overflow\n");
        return;
    }
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }
    int val = q->items[q->front];
    q->front++;
    return val;
}
