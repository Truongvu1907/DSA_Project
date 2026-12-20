#include<stdio.h>
#include<stdbool.h>

#define N 5

void Init(int board[N][N])
{
    for(int i = 0; i< N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            board[i][j] = -1;
        }
    }
}

void print_result(int board[N][N])
{
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j ++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

bool Is_safe(int row, int column, int board[N][N])
{
    return(row < N && row >= 0
           && column < N && column >= 0
           && board[row][column] == -1);
}

bool Kinght_tour(int board[N][N], int step, int row[], int column[], int x, int y)
{
    if(step == N*N - 1)
    {
        return true;
    }

    for(int i = 0; i < 8; i++)
    {
        int u = x + row[i];
        int v = y + column[i];
        if(Is_safe(u, v, board))
        {
            board[u][v] = step + 1;
            if(Kinght_tour(board, step+1, row, column, u, v) == true)
            {
                return true;
            }

            board[u][v] = -1;
        }
    }
    return false; 
}

int main()
{
    printf("Bai toan xep ma\n");
    /*
    1 bàn cờ kích thước n*n, 1 quân mã phải đi qua hết tất cả các ô 
    trên bàn cờ. Mã nguồn này giúp sinh ra 1 cấu hình hợp lệ
    */
   
    int board[N][N];
    int row[8]= {-2, -2, -1, -1, 1, 1, 2, 2};
    int column[8] ={-1, 1, -2, 2, -2, 2, -1, 1};

    // Vị trí ban đầu của quân mã
    int x = 0;
    int y = 0;
    Init(board);
    board[x][y] = 0;

    if(Kinght_tour(board, 0, row, column, x, y) == true)
    {
        print_result(board);
    }
    else
    {
        printf("Khong tim thay duong di\n");
    }
}