#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void Bubble_sort(int c[], int n)
{
    int i, j, index=0;
    for(i=0; i<n; i++)
    {
        for(j=0; j<n-i-1; j++)
    {
        if(c[j]>c[j+1])
        {
            index= c[j];
            c[j]= c[j+1];
            c[j+1]= index;
        }
        else
        {
            continue;
        }
    }
    }
}



int main()
{
    int n;
    printf("Nhap vao so phan tu muon sap xep");
    scanf("%d", &n);
    int *arr = (int*)malloc(n* sizeof(int));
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

    int i=0;
    while (i < n && fscanf(fin, "%d", &arr[i]) != EOF) 
    {
        i++;
    }
    fclose(fin);

    clock_t start_time = clock();

    Bubble_sort(arr, n);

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
