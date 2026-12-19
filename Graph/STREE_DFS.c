#include<stdio.h>

#define max 6

void STREE_DFS(int graph[max][max], int visited[max], int res[max], int s, int *index)
{
    visited[s] = 1;
    res[*index] = s;
    *index = *index + 1;
    for(int i = 0; i < max; i++)
    {
        if(graph[s][i] == 1 && visited[i] == 0)
        {
            STREE_DFS(graph, visited, res, i, index);
        }
    }
    
}

int main()
{
    printf("Tim cay khung nho nhat bang DFS\n");
    /*
        Bài toán tìm cây khung bằng tìm kiếm theo chiều sâu
    */

    int graph[max][max] = 
    {  
                {0, 1, 1, 0, 0, 0},
                {1, 0, 1, 1, 0, 0},
                {1, 1, 0, 1, 1, 0},
                {0, 1, 1, 0, 1, 1},
                {0, 0, 1, 1, 0, 1},
                {0, 0, 0, 1, 1, 0},
    };

    int visited[max] = {0}; // danh dau nhung dinh da di qua
    int res[max]; // ghi lai duong di
    int index = 0;
    STREE_DFS(graph, visited, res, 1, &index);

    for(int i = 0; i < index; i++)
    {
        printf("%d ", res[i] + 1);
    }
}