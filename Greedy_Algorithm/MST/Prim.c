
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define V 5

void printMST(int parent[], int graph[V][V])
{
    int totalWeight = 0;

    printf("Edge \tWeight\n");

    for (int i = 1; i < V; i++)
    {
        printf("%d - %d \t%d\n",
               parent[i], i, graph[i][parent[i]]);

        totalWeight += graph[i][parent[i]];
    }

    printf("Tong trong so MST: %d\n", totalWeight);
}

void initMST(int parent[], int weight[], bool visited[])
{
    for (int i = 0; i < V; i++)
    {
        weight[i] = INT_MAX;
        visited[i] = false;
        parent[i] = -1;
    }

    weight[0] = 0;
}

int min_weight(int weight[], bool visited[])
{
    int min = INT_MAX;
    int min_index = -1;

    for (int i = 0; i < V; i++)
    {
        if (visited[i] == false && weight[i] < min)
        {
            min = weight[i];
            min_index = i;
        }
    }

    return min_index;
}

void primMST(int graph[V][V])
{
    int parent[V], weight[V];
    bool visited[V];

    initMST(parent, weight, visited);

    for (int count = 0; count < V; count++)
    {
        int u = min_weight(weight, visited);
        if (u == -1)
        {
            printf("Do thi khong lien thong!\n");
            return;
        }

        visited[u] = true;

        for (int v = 0; v < V; v++)
        {
            if (graph[u][v] != 0 && visited[v] == false && graph[u][v] < weight[v])
            {
                parent[v] = u;
                weight[v] = graph[u][v];
            }
        }
    }

    printMST(parent, graph);
}

int main()
{
    int graph[V][V] =
    {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };

    primMST(graph);

    return 0;
}
