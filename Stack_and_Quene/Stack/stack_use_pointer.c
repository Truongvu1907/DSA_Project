#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>


struct Node
{
    int data;
    struct Node* next;
};

typedef struct Node Node;

bool IsEmpty(Node *top)
{
    return(top == NULL);
}

int push(Node **top, int x)
{
    Node *new = malloc(sizeof(Node));
    if(new == NULL)
    {
        printf("Khong du bo nho\n");
        return 0;
    }

    new->data = x;
    new->next = NULL;

    if(IsEmpty(*top))
    {
        *top = new;
        return 1;
    }
    else
    {
        new->next = *top;
        *top = new;
        return 1;
    }

}

int pop(Node **top)
{
    if(IsEmpty(*top))
    {
        printf("Stack rong, khong co gi de xoa\n");
        return 0;
    }

    Node *delete = *top;
    (*top) = (*top)->next;
    int val = delete->data;
    free(delete);
    return val;
}

int peek(Node *top)
{
    if(IsEmpty(top))
    {
        printf("Stack rong\n");
        return 0;
    }

    return top->data;
}

void Print(Node *top)
{
    while(top != NULL)
    {
        printf("%d ", top->data);
        top = top->next;
    }
    printf("\n");
}

int main()
{
    printf("Stack su dung con tro\n");

    Node *top = NULL;

    push(&top, 10);
    push(&top, 20);
    push(&top, 30);
    printf("Phan tu vua xoa la: %d \n", pop(&top));

    Print(top);
    printf("Phan tu dau tien cua stack: %d\n", peek(top));
}