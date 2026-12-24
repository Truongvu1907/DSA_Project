#include<stdio.h>

struct Node
{
    int id_job;
    int deadline;
    int profit;
};

typedef struct Node Node;

void sort(Node list[], int n)
{
    int max_index = 0;
    for(int i = 0 ; i < n; i++)
    {
        max_index = i;
        for(int j = i+1; j < n; j++)
        {
            if(list[max_index].profit < list[j].profit)
            {
                max_index = j;
            }
        }

        if( i != max_index)
        {
            Node temp = list[i];
            list[i] = list[max_index];
            list[max_index] = temp;
        }
    }
}

void try(Node list[], int n)
{
    if(n == 0)
    {
        printf("Khong co cong viec nao\n");
        return;
    }

    sort(list, n);

    int picked[n], count = 0;
    picked[0] = list[0].id_job;
    count++;
    for(int i = 1; i < n; i++)
    {
        if(count < list[i].deadline)
        {
            picked[count] = list[i].id_job;
            count++;
        }
    }

    printf("so cong viec: %d\n", count);
    for(int i =0; i < count; i++)
    {
        printf("%d ", picked[i]);
    }
}

int main()
{
    printf("Sap xep cong viec\n");
    /*cho N công việc, mỗi công việc có deadline(thời hạn cần hoàn thiện)
      lợi nhuận của công việc ấy. 
      Thời gian hoàn thiện 1 job bằng đúng 1 đơn vị tgian
      Sử dụng giải thuật tham lam chọn ra các công việc phù hợp
      Ý tưởng: sắp xếp công việc theo lợi nhuận giảm dần,
      Chọn các công việc có lợi nhuận cao để làm trước, 
      còn tgian thì làm các công việc tiếp theo*/

    // data
    Node list[] = 
    {
        {1, 2, 100},
        {2, 1, 19},
        {3, 2, 27},
        {4, 1, 25},
        {5, 3, 15}
    };

    int n = sizeof(list)/sizeof(list[0]);
    try(list, n);
}