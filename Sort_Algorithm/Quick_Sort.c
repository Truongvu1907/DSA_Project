#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void Quick_Sort(int arr[], int left, int right)
{
    int pivot = arr[(left + right)/2];
    int i = left;
    int j = right;

    while(i < j)
    {
        while(arr[i] < pivot)
        {
            i++;
        }
        while(arr[j] > pivot)
        {
            j--;
        }
        if(i <= j)
        {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    if(i < right)
    {
        Quick_Sort(arr, i, right);
    }
    if(j > left)
    {
        Quick_Sort(arr, left, j);
    }
}

int main()
{
    printf("Sap xep nhanh\n");
    
    int arr[5] = {10, 5, 4, 20, 30};
    int n = 5;

    Quick_Sort(arr, 0, n-1);

    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    return 0;
}

