#include<stdio.h>
#include<stdlib.h>
#include<time.h>
 

void Merge(int arr[], int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 =  r - m;
    int L[n1], R[n2];
    for (i = 0; i < n1; i++)
    {
    	L[i] = arr[l + i];
	}  
    for (j = 0; j < n2; j++)
    {
    	R[j] = arr[m + 1 + j];
	}
    i = 0;
    j = 0; 
    k = l; 
    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j]){
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }
    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}
void Merge_sort(int a[], int l, int r){
    if (l < r)
    {
        int m = l + (r - l) / 2;
        Merge_sort(a, l, m);
        Merge_sort(a, m + 1, r);
        Merge(a, l, m, r);
    }
}
 
void Print_array(int a[], int n)
{
    for (int i = 0; i < n; i++)
    {
    	printf("%d  ",a[i]);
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

    Merge_sort(arr, 0, n-1);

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

