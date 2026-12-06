#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

struct Node
{
    int data;
    struct Node* next;
};

typedef struct Node phan_tu;

void Init(phan_tu **first, phan_tu **last)
{
    *first = NULL;
    *last = NULL;
}

bool IsEmpty(phan_tu *first)
{
    return(first == NULL);
}

phan_tu* Taonode(int x)
{
    phan_tu *p = malloc(sizeof(phan_tu));
    if(p == NULL)
    {
        return NULL;
    }
    else
    {
        p->data = x;
        p->next = NULL;
        return p;
    }
}

void InsertFirst(phan_tu **first, phan_tu **last, int x)
{
    phan_tu *p = Taonode(x);
    if(p == NULL)
    {
        return;
    }

    if(*first == NULL && *last ==NULL)
    {
        *first = p;
        *last = p;
        (*last)->next = *first;
    }
    else
    {
        p->next = *first;
        *first = p;
        (*last)->next = *first;
    }
}

void InsertLast(phan_tu **first, phan_tu **last, int x)
{
    phan_tu *p = Taonode(x);
    if(p == NULL)
    {
        return;
    }

    if(*first == NULL && *last ==NULL)
    {
        *first = p;
        *last = p;
        (*last)->next = *first;
    }
    else
    {
        (*last)->next = p;
        p->next = *first;
        *last = p;
    }
}

void InserAfter(phan_tu **first, phan_tu **last, int p, int x)
{
    phan_tu *a = Taonode(x);
    phan_tu *b = *first;

    if(a == NULL)
    {
        return;
    }

    if(*first == NULL)
    {
        printf("Danh sach rong\n");
        free(a);
        return;
    }

    while(b->data != p && b->next != *first)
    {
        b = b->next;
    }

    if(b->data != p)
    {
        printf("Khong tim thay %d\n", p);
        free(a);
        return;
    }

    a->next = b->next;
    b->next = a;

    if(b == *last)
    {
        *last = a;
    }
}

void DeletFirst(phan_tu **first, phan_tu **last)
{
    phan_tu *p;
    p = *first;
    if(*first == NULL && *last ==NULL)
    {
        printf("Danh sach rong");
        return;
    }

    if(*first == *last)
    {
        *first = NULL;
        *last = NULL;
        free(p);
        return;
    }
    *first = p->next;
    (*last)->next = *first;
    free(p);
}

void DeleteLast(phan_tu **first, phan_tu **last)
{
    if (*first == NULL && *last == NULL)
    {
        printf("Danh sach rong\n");
        return;
    }

    if (*first == *last)
    {
        free(*last);
        *first = NULL;
        *last = NULL;
        return;
    }

    phan_tu *p = *first;

    while (p->next != *last)
    {
        p = p->next;
    }

    p->next = *first;
    free(*last);
    *last = p;
}

void DeleteAfter(phan_tu **first, phan_tu **last, int x)
{
    if (*first == NULL)
    {
        printf("Danh sach rong\n");
        return;
    }

    phan_tu *p = *first;

    do
    {
        if (p->data == x)
        {
            if (p == *last)
            {
                printf("Khong the xoa sau node cuoi\n");
                return;
            }

            phan_tu *q = p->next;

            if (q == *last)
            {
                *last = p;
            }

            p->next = q->next;

            free(q);
            return;
        }

        p = p->next;

    } while (p != *first);

    printf("Khong tim thay %d\n", x);
}

void Traverse(phan_tu *first)
{
    if (first == NULL)
    {
        printf("Danh sach rong\n");
        return;
    }

    phan_tu *p = first;

    do
    {
        printf("%d ", p->data);
        p = p->next;

    } while (p != first);

    printf("\n");
}
int main()
{
    phan_tu *first;
    phan_tu *last;

    // =========================
    // 1. KHỞI TẠO
    // =========================
    Init(&first, &last);

    printf("=== KHOI TAO ===\n");

    if (IsEmpty(first))
    {
        printf("Danh sach dang rong\n");
    }

    Traverse(first);


    // =========================
    // 2. INSERT FIRST
    // =========================
    printf("\n=== INSERT FIRST ===\n");

    InsertFirst(&first, &last, 10);
    InsertFirst(&first, &last, 20);
    InsertFirst(&first, &last, 30);

    printf("Danh sach sau khi InsertFirst:\n");
    Traverse(first);


    // =========================
    // 3. INSERT LAST
    // =========================
    printf("\n=== INSERT LAST ===\n");

    InsertLast(&first, &last, 40);
    InsertLast(&first, &last, 50);

    printf("Danh sach sau khi InsertLast:\n");
    Traverse(first);


    // =========================
    // 4. INSERT AFTER
    // =========================
    printf("\n=== INSERT AFTER ===\n");

    InserAfter(&first, &last, 20, 25);
    InserAfter(&first, &last, 50, 60);

    printf("Danh sach sau khi InsertAfter:\n");
    Traverse(first);


    // =========================
    // 5. DELETE FIRST
    // =========================
    printf("\n=== DELETE FIRST ===\n");

    DeletFirst(&first, &last);

    printf("Danh sach sau khi DeleteFirst:\n");
    Traverse(first);


    // =========================
    // 6. DELETE LAST
    // =========================
    printf("\n=== DELETE LAST ===\n");

    DeleteLast(&first, &last);

    printf("Danh sach sau khi DeleteLast:\n");
    Traverse(first);


    // =========================
    // 7. DELETE AFTER
    // =========================
    printf("\n=== DELETE AFTER ===\n");

    DeleteAfter(&first, &last, 20);

    printf("Danh sach sau khi DeleteAfter 20:\n");
    Traverse(first);


    // =========================
    // 8. KIEM TRA DANH SACH
    // =========================
    printf("\n=== KIEM TRA ===\n");

    if (IsEmpty(first))
    {
        printf("Danh sach rong\n");
    }
    else
    {
        printf("Danh sach khong rong\n");
    }

    printf("First = %d\n", first->data);
    printf("Last  = %d\n", last->data);
    printf("Last->next = %d\n", last->next->data);


    // =========================
    // 9. XOA TOAN BO DANH SACH
    // =========================
    printf("\n=== XOA TOAN BO ===\n");

    while (!IsEmpty(first))
    {
        DeletFirst(&first, &last);
    }

    printf("Danh sach sau khi xoa het:\n");
    Traverse(first);


    return 0;
}