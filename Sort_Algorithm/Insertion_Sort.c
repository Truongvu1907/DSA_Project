#include<stdio.h>

void Insertion_Sort(int arr[], int n)
{
    int key = 0, j = 0;
    for(int i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;
        while(j >= 0 && arr[j] > key)
        {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

int main()
{
    printf("Sap xep chon\n");

    int arr[10] = {10, 3, 20, 4, 6, 3, 9, 1, 2, 0};
    int n = 10; 

    Insertion_Sort(arr, n);
    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
}