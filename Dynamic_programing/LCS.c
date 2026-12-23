#include<stdio.h>
#include<string.h>

#define len 100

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

void LCS(int dp [len][len], char X[], char Y[], int n, int m)
{
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            if(X[i-1] == Y[j-1])
            {
                dp[i][j] = dp[i-1][j-1] + 1;
            }
            else
            {
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    printf("Ket qua: %d", dp[n][m]);
}

int main()
{
    printf("LCS\n");
    /*
        Cho 2 dãy, tìm dãy con chung dài nhất 
        Lưu ý: xâu con chung này ko cần liên tiếp
    */
   char X[] = "abccd";
   char Y[] = "bbcade";
   int n = strlen(X), m = strlen(Y);
   int dp[len][len] = {0};
   LCS(dp, X, Y, n, m);
}