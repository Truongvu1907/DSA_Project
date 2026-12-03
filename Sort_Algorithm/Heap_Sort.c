#include <stdio.h>
#include<stdlib.h>
#include<time.h>

void swap(int *a, int *b) 
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void Heapify(int a[], int n, int i) {
    int largest = i;          
    int left = 2 * i + 1;     
    int right = 2 * i + 2;    

    if (left < n && a[left] > a[largest])
        largest = left;

    if (right < n && a[right] > a[largest])
        largest = right;

    if (largest != i) 
    {
        swap(&a[i], &a[largest]);
        Heapify(a, n, largest);
    }
}


void HeapSort(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        Heapify(a, n, i);

    for (int i = n - 1; i > 0; i--) {
        swap(&a[0], &a[i]);
        Heapify(a, i, 0);
    }
}

int main()
{
    int arr[5] = {10, 20, 5, 9, 4};
    int n = 5;
    HeapSort(arr, n);

    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    return 0;
}
