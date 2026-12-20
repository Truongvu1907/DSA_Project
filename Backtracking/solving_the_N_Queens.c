#include<stdio.h>
#include<stdbool.h>

#define V 8

void Init(bool column[], bool cheo_xuoi[], bool cheo_nguoc[])
{
    for(int i = 0; i < 2 * V; i++)
    {
        column[i] = true;
        cheo_xuoi[i] = true;
        cheo_nguoc[i] = true;
    }
}

void print_result(int x[])
{
    for(int i = 0; i < V; i++)
    {
        printf("Con hau thu %d o hang %d, cot %d\n", i+1, i+1, x[i]+1);
    }
    printf("\n");
}

bool Solving_Queens(int i, int x[], bool column[], bool cheo_xuoi[], bool cheo_nguoc[])
{
    if(i == V)
    {
        print_result(x);
        return true;
    }   

    for(int j = 0; j < V; j++)
    {
        if(column[j] && cheo_xuoi[i-j+V-1] && cheo_nguoc[i+j])
        {
            x[i] = j;
            column[j] = false;
            cheo_xuoi[i-j+V-1] = false;
            cheo_nguoc[i+j] = false;

            if(Solving_Queens(i+1, x, column, cheo_xuoi, cheo_nguoc))
            {
                return true;
            }

            column[j] = true;
            cheo_xuoi[i-j+V-1] = true;
            cheo_nguoc[i+j] = true;
        }
    }
    return false;
}

int main()
{
    printf("Bai toan sap hau\n");

    bool column[V], cheo_xuoi[2 * V], cheo_nguoc[2 * V];
    int x[V];
    Init(column, cheo_xuoi, cheo_nguoc);
    Solving_Queens(0, x, column, cheo_xuoi, cheo_nguoc);
}