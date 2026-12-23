#include<stdio.h>

#define maxn 1000
#define maxw 1000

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

void Knapsack(int dp[maxn][maxw], int weight[], int value[], int n, int W)
{
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= W; j++)
        {
            dp[i][j] = dp[i-1][j];
            if(weight[i] <= j)
            {
                dp[i][j] = max(dp[i][j], dp[i-1][j - weight[i]] + value[i]);
            }
        }
    }
}

void print_result(int dp[maxn][maxw], int weight[], int n, int W)
{
    printf("Gia tri cua chiec tui: %d\n", dp[n][W]);
    printf("Do vat da chon la: ");
    int j = W;
    for(int i = n; i >= 1; i--)
    {
        if(dp[i][j] != dp[i-1][j])
        {
            printf("%d ", i +1);
            j = j - weight[i];
        }
    }
}

int main()
{
    printf("Bai toan cai tui bang quy hoac dong\n");
    /*
        +, Có n đồ vật, đồ vật i có trọng lượng là weight[i] 
        và giá trị là value[i]
        +, Cái túi có sức chứa tối đa W
        +, Chọn các đồ vật sao cho chiếc túi có giá trị cao nhất 

        Độ phức tạp theo thời gian: O(nxW)
        Độ phức tạp theo không gian: O(nxW)
    */
    int n = 20, W = 100;
    int weight[maxn]= {12, 24, 7, 13, 11, 23, 8, 15, 9, 16, 15, 
                        30, 6, 12, 14, 28, 10, 18, 5, 10}; 
    int value[maxn]= {13, 25, 4, 8, 16, 32, 3, 5, 18, 35, 2, 
                        4, 17, 31, 20, 40, 1, 2, 19, 36}; 
    int dp[maxn][maxw] = {0};

    Knapsack(dp, weight, value, n, W);
    
    print_result(dp, weight, n, W);
}