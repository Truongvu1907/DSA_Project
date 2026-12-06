#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

struct node
{
    int data;
    struct node* next;
};
typedef struct node phan_tu;

void Init(phan_tu **head, phan_tu **tail)
{
    *head=NULL;
    *tail=NULL;
}

bool Isempty(phan_tu *head)
{
    return(head==NULL);
}

phan_tu *taonode(int data)
{
    phan_tu *a= malloc(sizeof(phan_tu));
    if(a== NULL)
    {
        return NULL;
    }
    a->data = data;
    a->next = NULL;
    return a;
}

void InsertFirst(phan_tu **head, phan_tu **tail, int x)
{
    phan_tu *p= taonode(x);
    if(p == NULL)
    {
        return;
    }
    p->next = *head;
    *head = p;
    if((*head)->next == NULL)
    {
        *tail = *head;
    }

}

void InsertLast(phan_tu **head, phan_tu **tail, int x)
{
    phan_tu *p = taonode(x);

    if(p == NULL)
    {
        return;
    }
    if(*head == NULL)
    {
        *head = p;
        *tail = p;
    }
    else
    {
        (*tail)->next = p;
        *tail= p;
    }
}

void Traverse(phan_tu *head)
{
    if(head == NULL)
    {
        printf("Danh sach rong");
        return;
    }
    while (head != NULL)
    {
        printf("| %d ", head->data);
        head= head->next;
    }
}

int themcothutu(phan_tu **head, phan_tu **tail, int x)
{
    phan_tu *p = *head;
    phan_tu *old = NULL;
    phan_tu *new = taonode(x);
    
    if(new == NULL)
    {
        return 0;
    }

    if(Isempty(*head))
    {
        *head = new;
        *tail = new;
        return 1;
    }

    if(p->data >= x)
    {
        new->next = p;
        *head = new;
        return 1;
    }

    while(p != NULL && p->data < x)
    {
        old = p;
        p = p->next;
    }

    if( p == NULL)
    {
        old->next = new;
        *tail = new;
        return 1;
    }

    old->next = new;
    new->next = p;
    return 1;
}

void Search (phan_tu *head, int p)
{
    if(head == NULL)
    {
        printf("danh sach rong");
        return;
    }
    
    int i = 0;
    while (head != NULL && head->data != p)
    {
        head = head->next;
        i++;
    }
    if(head != NULL)
    {
        printf("Tim thay phan %d o vi tri node %d\n", p, i+1);
    }
    else
    {
        printf("Khong tim thay p\n");
    }
}

void DeleteValue(phan_tu **head, phan_tu**tail, int p)
{
   phan_tu *a;
   phan_tu *b;
    a = *head;
    if(*head == NULL)
    {
        printf("Danh sach rong");
        *tail = NULL;
        return;
    }

    while( a != NULL && a->data !=p)
    {
        b = a;
        a = a->next;
    }
    if(a == NULL)
    {
        printf("Khong tim thay %d", p);
        return;
    }

    if(*head == *tail)
    {
        *head = NULL;
        *tail = NULL;
        free(a);
        return;
    }

    if(a == *head)
    {
        *head = a->next;
        free(a);
        return;
    }

    b->next = a->next;
    if(a == *tail)
    {
        *tail = b;
    }
    free(a);
}

int main()
{
    phan_tu *head;
    phan_tu *tail;
    Init(&head, &tail);
    themcothutu(&head, &tail, 2);
    themcothutu(&head, &tail, 5);
    themcothutu(&head, &tail, 8);
    themcothutu(&head, &tail, 12);
    themcothutu(&head, &tail, 20);
    themcothutu(&head, &tail, 25);
    Traverse(head);
    printf("\n");
    Search(head, 8);
    DeleteValue(&head, &tail, 8);
    Traverse(head);
}