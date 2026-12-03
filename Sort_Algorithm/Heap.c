#include <stdio.h>
#include<stdlib.h>
#include<time.h>

void swap(int *a, int *b) 
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify: duy trì tính chất Max Heap
void heapify(int a[], int n, int i) {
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

        // Heapify tiếp cây con
        heapify(a, n, largest);
    }
}

// Heap Sort
void heapSort(int a[], int n) {
    // Bước 1: Xây dựng Max Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i);

    // Bước 2: Lấy phần tử lớn nhất đưa về cuối mảng
    for (int i = n - 1; i > 0; i--) {
        swap(&a[0], &a[i]);

        // Heapify phần còn lại
        heapify(a, i, 0);
    }
}

int main()
{
    int *arr = (int*)malloc(100000 * sizeof(int));
    if (arr == NULL) {
        printf("Loi cap phat bo nho!\n");
        return 1;
    }

    // Mở tệp để đọc
    FILE *fin = fopen("input.txt", "r");
    if (fin == NULL) 
    {
        printf("Khong tim thay input.txt!\n");
        free(arr);
        return 1;
    }

    int n = 0;
    while (fscanf(fin, "%d", &arr[n]) != EOF) 
    {
        n++;
    }
    fclose(fin);

    clock_t start_time = clock();

    heapSort(arr, n);

    clock_t end_time = clock();
    double time_spent = (double)(end_time - start_time) / CLOCKS_PER_SEC;


    for (int i = 0; i < n; i++) 
    {
        printf("%d ", arr[i]);
    }
    
    printf("\nHoan thanh! Thoi gian thuc hien: %.4f giay\n", time_spent);
    
    // Giải phóng bộ nhớ
    free(arr);
    return 0;
}
