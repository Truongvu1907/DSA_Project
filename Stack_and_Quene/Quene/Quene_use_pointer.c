#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

struct queneNode
{
    int data;
    struct queneNode *next;
};

typedef struct queneNode quene;

void Init(quene **head, quene **tail)
{
    *head = NULL;
    *tail = NULL;
}

bool Isempty(quene *head)
{
    if(head == NULL)
    {
        return true;
    }
    else return false;
}

void enquene(quene **head, quene **tail, int n)
{
    quene *new = malloc(sizeof(quene));
    if(new == NULL)
    {
        printf("Khong du bo nho\n");
        return;
    }
    new->next = NULL;
    new->data = n;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }
}

int dequene(quene **head, quene **tail)
{
    if(Isempty(*head))
    {
        printf("Quene rong khong co gi de xoa\n");
        return 0;
    }
    quene *delete = *head;
    *head = (*head)->next;

    if(Isempty(*head))
    {
        *tail = NULL;
    }
    free(delete);
}

int peek(quene *head)
{
    if(head == NULL)
    {
        printf("Quene rong\n");
        return 0;
    }
    return head->data;
}

int main()
{
    printf("Quene\n");
    quene *head, *tail;
    Init(&head, &tail);
    enquene(&head, &tail, 10);
    enquene(&head, &tail, 20);
    enquene(&head, &tail, 30);

    int out1 = peek(head);
    printf("ket qua 1: %d\n", out1);
    
    dequene(&head, &tail);

    int out2 = peek(head);
    printf("ket qua 2: %d\n", out2);
}