#include<stdio.h>

int Linear_Search(int arr[], int n, int x)
{
    for(int i = 0; i < n; i++)
    {
        if(arr[i] == x)
        {
            return i;
        }
        else
        {
            return -1;
        }
    }
}

int main()
{
    printf("Tim kiem tuan tu\n");

    int arr[5] = {1, 8, 3, 5, 9};
    int n = 5;
    int index = Linear_Search(arr, n, 10);
    if(index == -1)
    {
        printf("Khong tim thay\n");
    }
    else
    {
        printf("So can tim o vi tri: %d", index);
    }
}