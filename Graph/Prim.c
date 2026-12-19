#include<stdio.h>
#include<stdbool.h>
#include<limits.h>

#define V 5

void init(int parent[], bool visited[], int weight[])
{
    for(int i = 0; i < V; i++)
    {
        parent[i] = i;
        weight[i] = INT_MAX;
        visited[i] = false;
    }
    weight[0] = 0;
}

int min_weight(int weight[], bool visited[])
{
    int min_index = -1;
    int min = INT_MAX;
    for(int i = 0; i < V; i++)
    {
        if(visited[i] == false && min > weight[i])
        {
            min = weight[i];
            min_index = i;
        }
    }
    return min_index;
}

void print_MST(int parent[V], int graph[V][V])
{
    int min_cost = 0;
    for(int i = 1; i < V; i++)
    {
        printf("%d -> %d: %d\n", parent[i], i, graph[i][parent[i]]);
        min_cost = min_cost + graph[i][parent[i]];
    }
    printf("Trong so: %d\n", min_cost);
}

void prim_MST(int graph[V][V])
{
    int parent[V], weight[V];
    bool visited[V];

    init(parent, visited, weight);
    for(int i = 0; i < V; i++)
    {
        int u = min_weight(weight, visited);

        if(u == -1)
        {
            printf("Do thi khong lien thong\n");
            return;
        }

        visited[u] = true;
        for(int v = 0; v < V; v++)
        {
            if(graph[u][v] != 0 && visited[v] == false && graph[u][v] < weight[v])
            {
                parent[v] = u;
                weight[v] = graph[u][v];
            }
        }
    }
    print_MST(parent, graph);
}

int main()
{
    printf("Prim\n");
    int graph[V][V] =
    {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };
    prim_MST(graph);
}