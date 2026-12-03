#include<stdio.h>
#include<stdlib.h>
#include<time.h>

void quickSort(int a[], int l, int r)
{
	int p = a[(l+r)/2];
	int i = l, j = r;
	while (i < j){
		while (a[i] < p)
		{
			i++;
		}
		while (a[j] > p)
		{
			j--;
		}
		if (i <= j)
		{
			int temp = a[i];
			a[i] = a[j];
			a[j] = temp;
			i++;
			j--;
		}
	}
	if (i < r)
	{
		quickSort(a, i, r);
	}
	if (l < j)
	{
		quickSort(a, l, j);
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

    quickSort(arr, 0, n-1);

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

