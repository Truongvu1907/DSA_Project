#include<stdio.h>

int Bubble_sort(int arr[], int n)
{
    int i, j, index;
    for(i = 0; i < n-1; i++)
    {
        for(j = 0; j < n-i+1; j++)
        {
            if(arr[j] > arr [j+1])
            {
                index = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = index;
            }
        }
    }
}

int main()
{
    int arr[10] = {4, 9, 2, 10, 5, 30, 22, 24, 1, 5};
    int n = 0, i = 0;
    do
    {
        n++;
        i++;
    } while (arr[i] == 0);
    
    Bubble_sort(arr, n);
    for(i= 0; i < n-1; i++)
    {
        printf("%d ", arr[i]);
    }
}