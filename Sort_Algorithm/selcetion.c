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

    selection_sort(arr, n);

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
