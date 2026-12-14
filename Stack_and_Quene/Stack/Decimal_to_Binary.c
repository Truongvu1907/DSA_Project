#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

typedef struct Node Node;

bool IsEmpty(Node *head)
{
    return (head == NULL);
}

int push(Node **head, int value)
{
    Node *new = malloc(sizeof(Node));
    if(new == NULL)
    {
        printf("Khong du bo nho\n");
        return 0;
    }
    new->data = value;
    new->next = NULL;

    if(IsEmpty(*head))
    {
        *head = new;
    }
    else
    {
        new->next = *head;
        *head = new;
    }
    return 1;
}

void Print(Node *head)
{
    while(head != NULL)
    {
        printf("%d ", head->data);
        head = head->next;
    }
}

void Decimal_to_Binary(int value)
{
    if(value < 0)
    {
        printf("Gia tri nhap vao khong hop le");
        return;
    }

    if(value == 0)
    {
        printf("0");
        return;
    }

    Node *head = NULL;
    int number = 0;
    while(value != 0)
    {
        number = value%2;
        if(number == 0)
        {
            push(&head, 0);
        }
        else
        {
            push(&head, 1);
        }
        value = value/2 ;
    }
    Print(head);
    free(head);
}

int main()
{
    printf("Chuyen doi co so (10) --> (2)\n");
    Decimal_to_Binary(1);
}