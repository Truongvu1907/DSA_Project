#include<stdio.h>


void Bubble_Sort(int arr[], int n)
{
    int temp = 0;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n-i-1; j++)
        {
            if(arr[j] > arr[j+1])
            {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main()
{
    printf("Thuat toan sap xep noi bot\n");

    int arr[5] = {1, 12, 2, 5, 10};
    int n = 5;
    Bubble_Sort(arr, n);

    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
}