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

phan_tu* taonode(int data)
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

void InsertAfter(phan_tu **head, phan_tu **tail, int p, int x)
{
    phan_tu *a;
    phan_tu *b;
    b = taonode(x);
    a = *head;
    if(b == NULL)
    {
        return;
    }
    while(a != NULL)
    {
        if(a->data == p)
        {
            break;
        }
        
        a = a->next;
    }

    if(a == NULL)
    {
        free(b);
        return;
    }

    b->next = a->next;
    a->next = b;

    if(a == *tail)
    {
        *tail = b;
    }
}

void DeleteFirts(phan_tu **head, phan_tu **tail)
{
    phan_tu *p;
    if(*head == NULL)
    {
        printf("Danh sach rong, ko co phan tu de xoa");
        *tail = NULL;
        return;
    }
    else
    {
        p = *head;
        *head= (*head)->next;
        free(p);
    }
    if(*head == NULL)
    {
        *tail = NULL;
    }
}

void DeleteLast(phan_tu **head, phan_tu **tail)
{
    phan_tu *p;

    if(*head == NULL)
    {
        printf("Danh sach rong");
        *tail = NULL;
        return;
    }
    p = *head;

    if(*head == *tail)
    {
        free(*head);
        *head = NULL;
        *tail = NULL;
        return;
    }

    while (p->next != *tail)
    {
        p = p->next;
    }
    free(*tail);
    *tail = p;
    p->next = NULL;
}

void DeleteAfter(phan_tu **head, phan_tu**tail, int p)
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
    while (a != NULL && a->data != p)
    {
        a = a->next;
    }

    if(a == NULL)
    {
        printf("Khong tim thay %d\n", p);
        return;
    }

    if(a == *tail)
    {
        printf("Khong co phan tu nao sau %d", p);
        return;
    }

    b = a->next;
    a->next = b->next;

    if(b == *tail)
    {
        *tail = a;
    }

    free(b);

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

void ClearAll (phan_tu **head, phan_tu**tail)
{
    phan_tu *p;
    while (*head != NULL)
    {
        p = *head;
        *head= (*head)->next;
        free(p);
    }
    *tail= NULL;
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

void Search (phan_tu *head, int p)
{
    if(head == NULL)
    {
        printf("danh sach rong");
        return;
    }
    while (head != NULL && head->data != p)
    {
        head = head->next;
    }
    if(head != NULL)
    {
        printf("Tim thay phan phan tu: %d", p);
    }
    else
    {
        printf("Khong tim thay p");
    }
}


int main()
{
    phan_tu *head;
    phan_tu *tail;

    Init(&head, &tail);

    printf("===== 1. KIEM TRA INIT =====\n");
    Traverse(head);
    printf("\n");

    printf("\n===== 2. INSERT FIRST =====\n");
    InsertFirst(&head, &tail, 30);
    InsertFirst(&head, &tail, 20);
    InsertFirst(&head, &tail, 10);

    printf("Danh sach: ");
    Traverse(head);
    printf("\n");

    printf("Head = %d\n", head->data);
    printf("Tail = %d\n", tail->data);


    printf("\n===== 3. INSERT LAST =====\n");
    InsertLast(&head, &tail, 40);
    InsertLast(&head, &tail, 50);

    printf("Danh sach: ");
    Traverse(head);
    printf("\n");

    printf("Head = %d\n", head->data);
    printf("Tail = %d\n", tail->data);


    printf("\n===== 4. INSERT AFTER =====\n");
    printf("Them 25 sau 20\n");
    InsertAfter(&head, &tail, 20, 25);

    printf("Danh sach: ");
    Traverse(head);
    printf("\n");

    printf("Them 60 sau 50\n");
    InsertAfter(&head, &tail, 50, 60);

    printf("Danh sach: ");
    Traverse(head);
    printf("\n");

    printf("Tail = %d\n", tail->data);


    printf("\n===== 5. SEARCH =====\n");

    printf("Tim 25: ");
    Search(head, 25);
    printf("\n");

    printf("Tim 100: ");
    Search(head, 100);
    printf("\n");


    printf("\n===== 6. DELETE FIRST =====\n");
    DeleteFirts(&head, &tail);

    printf("Danh sach sau khi xoa dau: ");
    Traverse(head);
    printf("\n");

    printf("Head = %d\n", head->data);


    printf("\n===== 7. DELETE AFTER =====\n");
    printf("Xoa node sau 25\n");

    DeleteAfter(&head, &tail, 25);

    printf("Danh sach: ");
    Traverse(head);
    printf("\n");


    printf("\n===== 8. DELETE VALUE =====\n");
    printf("Xoa node co gia tri 40\n");

    DeleteValue(&head, &tail, 40);

    printf("Danh sach: ");
    Traverse(head);
    printf("\n");


    printf("\n===== 9. DELETE LAST =====\n");
    DeleteLast(&head, &tail);

    printf("Danh sach sau khi xoa cuoi: ");
    Traverse(head);
    printf("\n");

    printf("Tail = %d\n", tail->data);


    printf("\n===== 10. DELETE VALUE O DAU =====\n");
    printf("Xoa node dau bang gia tri 20\n");

    DeleteValue(&head, &tail, 20);

    printf("Danh sach: ");
    Traverse(head);
    printf("\n");


    printf("\n===== 11. DELETE VALUE O CUOI =====\n");
    printf("Xoa node cuoi bang gia tri 50\n");

    DeleteValue(&head, &tail, 50);

    printf("Danh sach: ");
    Traverse(head);
    printf("\n");

    printf("Tail = %d\n", tail->data);


    printf("\n===== 12. DELETE FIRST DEN KHI RONG =====\n");

    while(!Isempty(head))
    {
        DeleteFirts(&head, &tail);

        printf("Danh sach: ");
        Traverse(head);
        printf("\n");
    }


    printf("\n===== 13. CLEAR ALL =====\n");

    InsertLast(&head, &tail, 100);
    InsertLast(&head, &tail, 200);
    InsertLast(&head, &tail, 300);

    printf("Truoc ClearAll: ");
    Traverse(head);
    printf("\n");

    ClearAll(&head, &tail);

    printf("Sau ClearAll: ");
    Traverse(head);
    printf("\n");


    printf("\n===== 14. KIEM TRA ISEMPTY =====\n");

    if(Isempty(head))
    {
        printf("Danh sach dang rong\n");
    }
    else
    {
        printf("Danh sach khong rong\n");
    }

    return 0;
}
