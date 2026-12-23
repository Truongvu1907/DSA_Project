#include<stdio.h>
#include<limits.h>
#include<stdbool.h>

#define N 4

void Init(bool visited[N], int path[N])
{
    for(int i = 0; i < N; i++)
    {
        visited[i] = false;
        path[i] = -1;
    }

    visited[0] = true;
    path[0] = 0;
}

int min_cost(int graph[N][N])
{
    int min = INT_MAX;
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            if(graph[i][j] < min && graph[i][j] != 0)
            {
                min = graph[i][j];
            }
        }
    }
    return min;
}

int min_value(int a, int b)
{
    if(a < b)
    {
        return a;
    }
    else
    {
        return b;
    }
}

void Tourism(int graph[N][N], int path[], int best_path[],
             int cost, int min, int *best_cost, int count, int curr,
             bool visited[])
{
    
    for(int i = 0; i < N; i++)
    {
        if(!visited[i] && graph[curr][i] != 0)
        {
            visited[i] = true;
            path[count + 1] = i;
            count = count + 1;
            cost = cost + graph[curr][i];

            if(count == N-1)
            {
                if(graph[i][0] != 0)
                {
                    if(min_value(*best_cost, cost + graph[i][0]) != *best_cost)
                    {
                        *best_cost = min_value(*best_cost, cost + graph[i][0]);
                        for(int j = 0; j < N; j++)
                        {
                            best_path[j] = path[j];
                        }
                    }
                }
            }
            else
            {
                if(cost + (N-count)*min < *best_cost)
                {
                    Tourism(graph, path, best_path, cost, min, 
                        best_cost, count, i, visited);
                }
            }

            visited[i] = false;
            path[count] = -1;
            count = count - 1;
            cost = cost - graph[curr][i];
        }
    }
}

int main()
{
    printf("Bai toan nguoi du lich\n");
    /*
    Đề bài: 1 người du lịch muốn đi qua n thành phố và trở về thành phố
    ban đầu với chi phí nhỏ nhất.
    Mọi thành phố đều có thể đi qua lại lẫn nhau với chi phí khác nhau
    (1 đồ thị đầy đủ)
    Từ thành phố A đi đến chính nó có chi phí = 0
    Giải quyết vấn đề bằng nhánh cận
    */

    int graph[N][N] = 
    {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    }; // min cost = 80;
    int count = 0;
    int path[N], best_path[N];
    bool visited[N];
    int cost = 0, best_cost = INT_MAX, min = min_cost(graph);

    Init(visited, path);
    Tourism(graph, path, best_path, cost, min, &best_cost, count, 0, visited);

    printf("Chi phi: %d\n", best_cost);
    for(int i = 0; i < N; i++)
    {
        printf("%d ", best_path[i]);
    }
}