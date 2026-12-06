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

int xoa_trung(phan_tu *head, phan_tu **tail)
{
    if(head == NULL)
    {
        printf("Danh sach rong, khong co gi de xoa\n");
        return 0;
    }
    phan_tu *curr = head;
    phan_tu *temp = NULL;
    while(curr != NULL && curr->next != NULL)
    {
        if(curr->next != NULL && curr->data == curr->next->data)
        {
            temp = curr->next;
            curr->next = temp->next;
            
            if(temp == *tail)
            {
                *tail = curr;
            }
            free(temp);
        }
        else
        {
            curr = curr->next;
        }
    }
    return 1;
}

int Reversed(phan_tu **head, phan_tu **tail)
{
    if(*head == NULL)
    {
        printf("Danh sach rong, khong co gi de dao nguoc\n");
        return 0;
    }

    phan_tu *previous = NULL;
    phan_tu *curr = *head;
    phan_tu *next = (*head)->next;

    while(next != NULL)
    {
        curr->next = previous;

        previous = curr;
        curr = next;
        next = next->next;
    }
    curr->next = previous;
    *tail = *head;
    *head = curr;
    return 1;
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
    themcothutu(&head, &tail, 25);
    themcothutu(&head, &tail, 20);

    if(Reversed(&head, &tail) == 1)
    {
        Traverse(head);
    }
    else
    {
        printf("ket thuc chuong trinh\n");
    }
}
