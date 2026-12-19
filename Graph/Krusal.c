#include<stdio.h>

struct Node
{
    int u;
    int v;
    int w;
};

typedef struct Node Edge;

void init(int parent[], int rank[], int n)
{
    for(int i = 0; i < n; i++)
    {
        parent[i] = i;
        rank[i] = 0;
    }
}

int find(int parent[], int x)
{
    if(parent[x] != x)
    {
        parent[x] = find(parent, parent[x]); 
    }
    return parent[x];
}

void Union_set(int parent[], int rank[], int u, int v)
{
    u = find(parent, u);
    v = find(parent, v);

    if(u == v)
    {
        return;
    }
    if(rank[u] > rank[v])
    {
        parent[v] = u;
        return;
    }
    
    if(rank[u] < rank[v])
    {
        parent[u] = v;
        return;
    }

    if(rank[u] == rank[v])
    {
        parent[v] = u;
        rank[u]++;
        return;
    }
}

void sort_edge(Edge edges[], int m)
{
    int min_index = 0;
    Edge temp;
    for(int i = 0; i < m; i++)
    {
        min_index = i;
        for(int j = i; j < m; j++)
        {
            if(edges[min_index].w > edges[j].w)
            {
                min_index = j;
            }
        }

        if(min_index != i)
        {
            temp = edges[i];
            edges[i] = edges[min_index];
            edges[min_index] = temp;
        }
    }
}

int krusal(Edge edges[], int rank[], int parent[], int n, int m)
{
    init(parent, rank, n);
    sort_edge(edges, m);

    int min_cost = 0;
    int count = 0;
    
    for(int i = 0; i < m; i++)
    {
        int v1 = find(parent, edges[i].u);
        int v2 = find(parent, edges[i].v);
        int w = edges[i].w;

        if(v1 != v2)
        {
            printf("%d -> %d: %d\n", edges[i].u, edges[i].v, edges[i].w);
            Union_set(parent, rank, v1, v2);
            min_cost = min_cost + w;
            count ++;
            if(count == n-1)
            {
                break;
            }
        }
    }

    if(count != n-1)
    {
        printf("Do thi khong lien thong, khong co MST\n");
        return -1;
    }

    printf("Tong trong so: %d \n", min_cost);
    return min_cost;
}

int main()
{
    printf("Krusal\n");
    //Bài toán tìm cây khung nhỏ nhất bằng thuật toán krusal


    int n = 6;
    int m = 9;
    Edge edges[] = 
    {
        {0, 1, 4},
        {0, 2, 3},
        {1, 2, 1},
        {1, 3, 2},
        {2, 3, 4},
        {3, 4, 2},
        {4, 5, 6},
        {3, 5, 3},
        {2, 5, 5}
    };

    int parent[100];
    int rank[100];

    int min_cost = krusal(edges, rank, parent, n, m);
}