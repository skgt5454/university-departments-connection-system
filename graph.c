#include <stdio.h>
#include <string.h>
#include "functions.h"

#define MAX_DEPARTMENTS 50
#define GRAPH_FILE "graph.dat"

typedef struct {
    int matrix[MAX_DEPARTMENTS][MAX_DEPARTMENTS];
} Graph;

static int loadGraph(Graph *g)
{
    FILE *fp;
    size_t readCount;

    memset(g, 0, sizeof(*g));
    fp = fopen(GRAPH_FILE, "rb");
    if (fp == NULL) return 1; /* First run: empty graph */

    readCount = fread(g, sizeof(*g), 1, fp);
    fclose(fp);

    if (readCount != 1) {
        memset(g, 0, sizeof(*g));
        printf("Warning: graph data was invalid; starting with an empty graph.\\n");
        return 0;
    }
    return 1;
}

static int saveGraph(const Graph *g)
{
    FILE *fp = fopen(GRAPH_FILE, "wb");
    if (fp == NULL) {
        printf("Could not save graph data.\\n");
        return 0;
    }
    if (fwrite(g, sizeof(*g), 1, fp) != 1) {
        printf("Could not write graph data.\\n");
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}

static int validDepartmentId(int id)
{
    if (id < 1 || id > MAX_DEPARTMENTS) {
        printf("Department ID must be between 1 and %d.\\n", MAX_DEPARTMENTS);
        return 0;
    }
    if (!departmentExists(id)) {
        printf("Department ID %d does not exist. Add the department first.\\n", id);
        return 0;
    }
    return 1;
}

void addDepartmentConnection(void)
{
    Graph g;
    int first, second;

    printf("\\n--- Connect Two Departments (Undirected Graph) ---\\n");
    first = readInt("First department ID: ");
    if (!validDepartmentId(first)) return;

    second = readInt("Second department ID: ");
    if (!validDepartmentId(second)) return;

    if (first == second) {
        printf("A department cannot be connected to itself.\\n");
        return;
    }

    loadGraph(&g);
    g.matrix[first - 1][second - 1] = 1;
    g.matrix[second - 1][first - 1] = 1;

    if (saveGraph(&g))
        printf("Connection added between Department %d and Department %d.\\n",
               first, second);
}

void displayAdjacencyMatrix(void)
{
    Graph g;
    Department d;
    int ids[MAX_DEPARTMENTS] = {0};
    int count = 0, i, j;
    FILE *fp;

    loadGraph(&g);
    fp = fopen("departments.dat", "rb");
    if (fp == NULL) {
        printf("No departments found. Add departments first.\\n");
        return;
    }

    while (count < MAX_DEPARTMENTS &&
           fread(&d, sizeof(Department), 1, fp) == 1) {
        ids[count++] = d.id;
    }
    fclose(fp);

    if (count == 0) {
        printf("No departments found.\\n");
        return;
    }

    printf("\\n--- Department Graph: Adjacency Matrix ---\\n");
    printf("Rows and columns are Department IDs. 1 = connected, 0 = not connected.\\n\\n");
    printf("%8s", "Dept");
    for (i = 0; i < count; i++) printf("%5d", ids[i]);
    printf("\\n");
    for (i = 0; i < count; i++) {
        printf("%8d", ids[i]);
        for (j = 0; j < count; j++)
            printf("%5d", g.matrix[ids[i] - 1][ids[j] - 1]);
        printf("\\n");
    }
}

static void printDepartment(int id)
{
    Department d;
    FILE *fp = fopen("departments.dat", "rb");
    if (fp == NULL) {
        printf("%d", id);
        return;
    }
    while (fread(&d, sizeof(Department), 1, fp) == 1) {
        if (d.id == id) {
            printf("%s(ID:%d)", d.name, id);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
    printf("Department(ID:%d)", id);
}

static void breadthFirstFrom(Graph *g, int start)
{
    int visited[MAX_DEPARTMENTS] = {0};
    int queue[MAX_DEPARTMENTS];
    int front = 0, rear = 0, i, current;

    visited[start - 1] = 1;
    queue[rear++] = start;

    printf("BFS order: ");
    while (front < rear) {
        current = queue[front++];
        printDepartment(current);
        printf("  ");

        for (i = 0; i < MAX_DEPARTMENTS; i++) {
            if (g->matrix[current - 1][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i + 1;
            }
        }
    }
    printf("\\n");
}

void breadthFirstTraversal(void)
{
    Graph g;
    int start;

    printf("\\n--- Breadth First Search (BFS) ---\\n");
    start = readInt("Starting department ID: ");
    if (!validDepartmentId(start)) return;
    loadGraph(&g);
    breadthFirstFrom(&g, start);
}

static void dfsVisit(Graph *g, int id, int visited[MAX_DEPARTMENTS])
{
    int i;
    visited[id - 1] = 1;
    printDepartment(id);
    printf("  ");

    for (i = 0; i < MAX_DEPARTMENTS; i++) {
        if (g->matrix[id - 1][i] && !visited[i])
            dfsVisit(g, i + 1, visited);
    }
}

void depthFirstTraversal(void)
{
    Graph g;
    int start;
    int visited[MAX_DEPARTMENTS] = {0};

    printf("\\n--- Depth First Search (DFS) ---\\n");
    start = readInt("Starting department ID: ");
    if (!validDepartmentId(start)) return;
    loadGraph(&g);

    printf("DFS order: ");
    dfsVisit(&g, start, visited);
    printf("\\n");
}
