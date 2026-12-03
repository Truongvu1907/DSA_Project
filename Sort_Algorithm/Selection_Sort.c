#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void selection_sort(int a[], int n)
{
    int min_index=0, tem=0;
    for(int i=0; i<n;i++)
    {
        min_index= i;
        for(int j=i+1; j<n;j++)
        {
            if(a[min_index]>a[j]) // doi dau neu muon xep theo chieu tang dan
            {
                min_index=j;
            }
            else
                continue;
        }
        if(i != min_index)
        {
            tem = a[i];
            a[i]= a[min_index];
            a[min_index]= tem;
        }
        else
            continue;
    }
}
int main()
{
    printf("Sap xep chon\n");
    int arr[5] = {19, 4, 2, 20, 5};
    int n = 5;

    selection_sort(arr, n);
    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
}
