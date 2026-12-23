#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int id;
    int start;
    int end;
};

typedef struct Node Node;

void sort(Node List[])
{
    int i = 0, min_index = 0, min = 0;
    for(i = 0; i < 6; i++)
    {
        min_index = i;
        for(int j = i+1; j < 6; j++)
        {
            if(List[j].end < List[min_index].end)
            {
                min_index = j;
            }
        }
        if(min_index != i)
        {
            Node temp = List[i];
            List[i] = List[min_index];
            List[min_index] = temp;
        }
    }
}

void try(Node List[], int n)
{
    if(n == 0)
    {
        printf("Khong co cuoc hop nao\n");
        return;
    }

    sort(List);

    int pick[n];
    pick[0] = List[0].id;
    int last_end = List[0].end;
    int count = 1;

    for(int i = 1; i < 6; i++)
    {
        if(List[i].start >= last_end)
        {
            pick[count] = List[i].id;
            count = count + 1;
            last_end = List[i].end; 
        }
    }

    for(int i = 0; i < count; i++)
    {
        printf("%d ", pick[i]);
    }
}

int main()
{
    printf("Cau 2\n");

    Node *head = NULL, *tail = NULL;

    Node List[6] = 
    {
        {1, 1, 4},
        {2, 3, 5},
        {3, 0, 6},
        {4, 5, 7},
        {5, 8, 9},
        {6, 5, 9},
    };

    try(List, 6);
    
}