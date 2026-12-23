#include<stdio.h>

#define n 9

int max(int a, int b)
{
    if(a > b)
    {
        return a;
    }
    else
    {
        return b;
    }
}

void print_result(int maxS[], int a[], int s, int e)
{
    printf("Day con co tong lon nhat la: %d\n", maxS[n-1]);
    for(int i = s; i <= e; i++)
    {
        printf("%d ", a[i]);
    }
}

void max_subarray_sum(int a[n], int maxS[n], int maxE[n])
{
    int s = 0, e = 0, s1 = 0;
    maxS[0] = maxE[0] = a[0];

    for(int i = 1; i < 9; i++)
    {
        if(maxE[i-1] > 0)
        {
            maxE[i] = maxE[i-1] + a[i];
        }
        else
        {
            maxE[i] = a[i];
            s1 = i;
        }

        if(maxE[i] > maxS[i-1])
        {
            maxS[i] = maxE[i];
            s = s1;
            e = i;
        }
        else
        {
            maxS[i] = maxS[i-1];
        }
    }
    print_result(maxS, a, s, e);
}

int main()
{
    printf("Day con co tong dai nhat\n");

    int a[n]= {13, -15, 2, 18, 4, 8, 0, -5, -8};
    int maxS[n], maxE[n];
    max_subarray_sum(a, maxS, maxE);
}