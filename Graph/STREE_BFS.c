#include<stdio.h>
#include<stdlib.h>

#define max 6

struct Node
{
    int data;
    struct Node *next;
};

typedef struct Node Quene;

int enquene(Quene **head, Quene **tail, int value)
{
    Quene *new = malloc(sizeof(Quene));
    if(new == NULL)
    {
        printf("Khong du bo nho cap phat\n");
        return 0;
    }

    new->data = value;
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
        return 1;
    }

    (*tail)->next = new;
    *tail = new;
    return 1;
}

int dequene(Quene **head, Quene **tail)
{
    if(*head == NULL)
    {
        printf("Quene rong\n");
        return 0;
    }

    int result = (*head)->data;
    Quene *temp = *head;
    *head = (*head)->next;

    if(*head == NULL)
    {
        *tail = NULL;
    } 
    free(temp);
    return result;
}

int font(Quene *head)
{
    if(head == NULL)
    {
        printf("Quene rong\n");
        return 0;
    }

    return head->data;
}

void STREE_BFS(int graph[max][max], int tree[max][max], int res[max], int visited[max], int s, int *index)
{
    Quene *head = NULL, *tail = NULL;
    enquene(&head, &tail, s);
    visited[s] = 1;
    while(head != NULL)
    {
        int curr = dequene(&head, &tail);
        res[*index] = curr ;
        *index = *index + 1;
        for(int i = 0; i < max; i++)
        {
            if(graph[curr][i] == 1 && visited[i] == 0)
            {
                enquene(&head, &tail, i);
                visited[i] = 1;
                tree[curr][i] = 1;
            }
        }
    }
}

int main()
{
    printf("Tim cay khung theo chieu rong\n");
    /*
        Tìm cây khung theo chiều rộng
    */

    int graph[max][max] = 
    {  
                {0, 1, 1, 0, 0, 0},
                {1, 0, 1, 1, 0, 0},
                {1, 1, 0, 1, 1, 0},
                {0, 1, 1, 0, 1, 1},
                {0, 0, 1, 1, 0, 1},
                {0, 0, 0, 1, 1, 0},
    };

    int res[max];
    int visited[max] = {0};
    int index = 0, tree[max][max] = {0};
    STREE_BFS(graph, tree, res, visited, 1, &index);
    for(int i = 0; i < index; i++)
    {
        printf("%d ", res[i] + 1);
    }

    printf("Cac canh da di qua\n");
    for(int i = 0; i < max; i++)
    {
        for(int j = 0; j < max; j++)
        {
            if(tree[i][j] == 1)
            {
                printf("Canh: %d - %d\n", i+1, j+1);
            }
        }
    }
}