#include<stdio.h>
#include<limits.h>

int max_try(int c[], int n)
{
    int max = 0;
    for(int i = 0; i < n; i++)
    {
        if(c[i] > max)
        {
            max = c[i];
        }
    }
    return max;
}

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

void try(int i, int n, int W, int w[], int c[] 
        , int *best_value, int best_choose[], int value, int choose[], int cmax)
{
    if(i == n)
    {
        if(*best_value < value)
        {
            *best_value = max(*best_value, value);
            for(int k = 0; k < n; k++)
            {
                best_choose[k] = choose[k];
            }
        }
        return;
    }
    int g = value + (n-i) * cmax; // cận 
    if(*best_value >= g)         // đánh giá cận để cắt tỉa
    {
        return;
    }

    if(W >= w[i])
    {
        choose[i] = 1;
        try(i+1, n, W-w[i], w, c, best_value, best_choose, 
             value+c[i], choose, cmax);
    }
    choose[i] = 0;
    try(i+1, n, W, w, c, best_value, best_choose, value, choose, cmax);
}

int main()
{
    printf("Bai toan cai tui\n");

    int n = 4, W = 8;
    int w[] = {2, 3, 4, 6};
    int c[] = {40, 50, 65, 70};
    int cmax = max_try(c, n);
    int best_value = 0, choose[n], best_choose[n];
    for(int i = 0; i < n; i++)
    {
        choose[i] = 0;
    }
    try(0, n, W, w, c, &best_value, best_choose, 0, choose, cmax);
    printf("Gia tri chiec tui: %d \n", best_value);
    printf("Cac do vat da chon la: ");
    for(int i = 0; i< n; i++)
    {
        if(best_choose[i] != 0)
        {
            printf("%d ", i +1);
            W = W - w[i];
        }
    }
    printf("\nChiec tui con trong: %d", W);
}