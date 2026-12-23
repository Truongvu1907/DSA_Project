#include<stdio.h>

int Fibonaci(int n)
{
    int F[n];
    F[0] = 0;
    F[1] = 1;

    for(int i = 2; i <= n; i++)
    {
        F[i] = F[i-1] + F[i-2];
    }
    return F[n];
}

int main()
{
    printf("Tinh Fibonaci ki thuat quy hoach dong\n");
    /*
        +, F(0) = 0, F(1) = 1
        +, F(n) = F(n-1) + F(n-2)

        Độ phức tạp theo thời gian: O(n)
        Độ phức tạp theo không gian: O(n)
    */
   int result = 0;

   result = Fibonaci(10);
   printf("Ket qua: %d\n", result);
}