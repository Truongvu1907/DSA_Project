#include<stdio.h>
#include<stdlib.h>

struct node
{
    int u;
    int v;
    int w;
};

typedef struct node Edge;

void inputEdge(Edge edges[], int m)
{
    printf("nhap cach canh theo cau truc: diem dau, diem cuoi, trong so\n");
    for(int i = 0; i < m; i++)
    {
        printf("canh thu %d:", i+1);
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);
    }
}

void printEdge(Edge edges[], int m)
{
    for(int i = 0; i < m; i++)
    {
        printf("%d -> %d: %d\n", edges[i].u, edges[i].v, edges[i].w);
    }    
}

void sort_edge(Edge edges[], int m)
{
    int min_index = 0;
    Edge temp;
    for(int i = 0; i < m; i ++)
    {
        min_index = i;
        for(int j = i+1; j < m; j++)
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
            edges[min_index]= temp;
        }
    }
}

void makeSet(int parent[], int rank[], int n)
{
    for(int i = 0; i < n; i++)
    {
        parent[i] = i;
        rank[i] = 0;
    }
}

int find(int parent[], int value)
{
    if(parent[value] != value)
    {
        parent[value] = find(parent, parent[value]);
    }
    return parent[value];
}

void unionSet(int u, int v, int rank[], int parent[])
{
    u = find(parent, u);
    v = find(parent , v);
    if(u == v)
    {
        return;
    }
    if(rank[u] < rank[v])
    {
        parent[u] = v;
    }
    if(rank[u] > rank[v])
    {
        parent[v] = u;
    }
    if(rank[v] == rank[u])
    {
        parent[v] = u;
        rank[u] ++;
    }
}

int kruskal(Edge edges[], int parent[], int rank[], int m, int n)
{
    makeSet(parent, rank, n);
    sort_edge(edges, m);

    int minCost = 0;
    int count = 0;

    for(int i = 0; i < m; i++)
    {
        int v1 = find(parent, edges[i].u);
        int v2 = find(parent, edges[i].v);
        int w = edges[i].w;

        if(v1 != v2)
        {
            printf("%d -> %d: %d\n", edges[i].u, edges[i].v, edges[i].w);
            unionSet(v1, v2, rank, parent);
            minCost = minCost + w;

            count++;
            if(count == n-1)
            {
                break;
            }
        }
    }

    if(count != n - 1)
    {
        printf("\nDo thi khong lien thong, khong ton tai MST!\n");
        return -1;
    }

    printf("\nTong trong so MST = %d\n", minCost);

    return minCost;
}

int main()
{
    int n, m;

    printf("Nhap so dinh: ");
    scanf("%d", &n);

    printf("Nhap so canh: ");
    scanf("%d", &m);

    Edge edges[m];
    int parent[n];
    int rank[n];

    inputEdge(edges, m);

    printf("\nDanh sach canh ban dau:\n");
    printEdge(edges, m);

    kruskal(edges, parent, rank, m, n);

    return 0;
}

/*6
9
0 1 4
0 2 3
1 2 1
1 3 2
2 3 4
2 4 5
3 4 2
3 5 3
4 5 6*/