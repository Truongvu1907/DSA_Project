#include<stdio.h>

void Quick_Sort(int arr[], int left, int right)
{
    int pivot = arr[(left + right)/2];
    int i = left, j = right;
    while(i <= j)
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

int Binary_Search(int arr[], int left, int right, int x)
{
    int mid = left + (right - left)/2;

    if(arr[mid] == x)
    {
        return mid;
    }

    if(arr[mid] > x)
    {
        return Binary_Search(arr, left, mid, x);
    }

    if(arr[mid] < x)
    {
        return Binary_Search(arr, mid, right, x);
    }
    return -1;
}

int main()
{
    printf("Tim kiem nhi phan\n");

    int arr[5] = {10, 3, 7, 5, 8};
    int n = 5;

    Quick_Sort(arr, 0, n-1);
    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");
    
    int index = Binary_Search(arr, 0, n-1, 8);
    if( index == -1)
    {
        printf("Khong tim thay");
    }
    else
    {
        printf("So can tim o vi tri: %d", index);
    }
    return 0;
}