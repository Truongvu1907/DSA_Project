#include<stdio.h>
#include<stdbool.h>
#include<limits.h>

#define max 5

void Init(int distance[], int parent[], bool visited[])
{
    for(int i = 0; i < max; i++)
    {
        parent[i] = i;
        distance[i] = INT_MAX;
        visited[i] = false;
    }
    distance[0] = 0;
}

int min_distance(int distance[], bool visited[])
{
    int min = INT_MAX, min_index = 0;
    for(int i = 0; i < max; i++)
    {
        if(visited[i] == false && distance[i] < min)
        {
            min_index = i;
            min = distance[i];
        }
    }
    return min_index;
}

void print(int parent[], int distance[], int v)
{
    if(distance[v] == INT_MAX)
    {
        printf("Khong ton tai duong di!\n");
        return;
    }

    int path[max];
    int count = 0;

    int current = v;

    while(parent[current] != current)
    {
        path[count++] = current;
        current = parent[current];
    }

    path[count++] = current;

    printf("Duong di ngan nhat: ");

    for(int i = count - 1; i >= 0; i--)
    {
        printf("%d", path[i]);

        if(i > 0)
            printf(" -> ");
    }

    printf("\nTrong so: %d\n", distance[v]);
}

void Dijkstra(int graph[max][max], int v)
{
    int distance[max], parent[max];
    bool visited[max]; 
    Init(distance, parent, visited);

    for(int i = 0; i < max; i++)
    {
        int u = min_distance(distance, visited);
        if(u == v)
        {
            break;
        }

        visited[u] = true;
        for(int x = 0; x < max; x++)
        {
            if(graph[u][x] != 0 && visited[x] == false && graph[u][x] + distance[u] < distance[x])
            {
                distance[x] = graph[u][x];
                parent[x] = u;
            }
        }   
    }
    print(parent, distance, v);
}

int main()
{
    printf("Thuat toan dijkstra\n");
    // Giai thuat tim duong di ngan nhat

    int graph[max][max] = 
    {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };

    Dijkstra(graph, 4);
}