#include<stdio.h>
#include<stdbool.h>

void Init(int broad[9][9])
{
    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            broad[i][j] = 0;
        }
    }
}

void print_result(int broad[9][9])
{
    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            printf("%d ", broad[i][j]);
        }
        printf("\n");
    } 
}

bool Is_safe(int broad[9][9], int value, int x, int y)
{
    for(int i = 0; i < 9; i++)
    {
        if(broad[x][i] == value || broad[i][y] == value)
        {
            return false;
        }
    }

    int a = (x/3)*3, b = (y/3)*3;
    for(int i = a; i < a+3; i++)
    {
        for(int j = b; j < b+3; j++)
        {
            if(broad[i][j] == value)
            {
                return false;
            }
        }
    }
    return true;
}

bool Solving_Sudoku(int board[9][9], int x, int y)
{
    if(y == 9)
    {
        if(x == 8)
        {
            return true;
        }
        else
        {
            return Solving_Sudoku(board, x + 1, 0);
        }
    }

    if(board[x][y] != 0)
    {
        return Solving_Sudoku(board, x, y+1);
    }

    for(int k = 1; k <= 9; k++)
    {
        if(Is_safe(board, k, x, y) == true)
        {
            board[x][y] = k;

            if(Solving_Sudoku(board, x, y+1) == true)
            {
                return true;
            }
            else
            {
                board[x][y] = 0;
            }
        }
    }
    return false;
}

int main()
{
    printf("Bai toan sudoku\n");
    int broad[9][9];
    Init(broad);
    if(Solving_Sudoku(broad, 0, 0))
    {
        print_result(broad);
    }
    else
    {
        printf("Khong giai duoc\n");
    }
}

