#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

struct node
{
    int data;
    struct node *previous;
    struct node *next;
};

typedef struct node phan_tu;

void Init(phan_tu **first, phan_tu **last)
{
    *first = NULL;
    *last = NULL;
}

bool IsEmpty(phan_tu *first, phan_tu *last)
{
    return (first == NULL && last == NULL);
}

phan_tu* TaoNode(int x)
{
    phan_tu *p = malloc(sizeof(phan_tu));
    if(p == NULL)
    {
        printf("Tao node that bai");
        return NULL;
    }
    p->data = x;
    p->previous = NULL;
    p->next = NULL;
    return p;
}

void InsertFirst(phan_tu **first, phan_tu **last, int x)
{
    phan_tu *p = TaoNode(x);
    if(p == NULL)
    {
        return;
    }
    if(*first == NULL && *last == NULL)
    {
        *first = p;
        *last = p;
        return;
    }
    else
    {
        p->next = *first;
        (*first)->previous = p;
        *first = p;
    }
}

void InsertLast(phan_tu **first, phan_tu **last, int x)
{
    phan_tu *p = TaoNode(x);
    if(p == NULL)
    {
        return;
    }
    if(*first == NULL && *last == NULL)
    {
        *first = p;
        *last = p;
        return;
    }
    else
    {
        p->previous = *last;
        (*last)->next = p;
        *last = p;
    }

}

void InsertAfter(phan_tu **first, phan_tu **last, int p, int x)
{
    phan_tu *a = TaoNode(x);
    phan_tu *b = *first;

    if(a == NULL)
    {
        return;
    }

    if(*first == NULL && *last == NULL)
    {
        printf("Danh sach rong, khong tim thay %d", p);
        free(a);
        return;
    }

    while(b != NULL && b->data != p)
    {
        b = b->next;
    }

    if(b == NULL)
    {
        printf("Khong tim thay %d", p);
        free(a);
        return;
    }

    a->next = b->next;
    a->previous = b;
    
    if (b->next != NULL)
    {
        b->next->previous = a;
    }
    else
    {
        *last = a;
    }

    b->next = a;
}

void DeletionFirst(phan_tu **first, phan_tu **last)
{
    phan_tu *p;
    p = *first;

    if(*first == NULL && *last == NULL)
    {
        printf("Danh sach rong, khong co gi de xoa");
        return;
    }

    if(*first == *last)
    {
        free(p);
        *first = NULL;
        *last = NULL;
        return;
    }
    *first = p->next;
    free(p);
    (*first)->previous= NULL;
}

void DeletionLast(phan_tu **first, phan_tu **last)
{
    phan_tu *p;
    p = *last;

    if(*first == NULL && *last == NULL)
    {
        printf("Danh sach rong, khong co gi de xoa");
        return;
    }

    if(*first == *last)
    {
        free(p);
        *first = NULL;
        *last = NULL;
        return;
    }

    *last = p->previous;
    free(p);
    (*last)->next = NULL;
}

void DeletionAfter(phan_tu **first, phan_tu **last, int p)
{
    phan_tu *a;
    phan_tu *b;
    a = *first;
    if(*first == NULL && *last == NULL)
    {
        printf("Danh sach rong, khong co gi de xoa");
        return;
    }

    while (a != NULL && a->data != p)
    {
        a = a->next;
    }

    if(a == NULL)
    {
        printf("Khong tim thay %d", p);
        return;
    }

        if(a == *last)
    {
        printf("Khong co phan tu nao phia sau");
        return;
    }

    b = a->next;

    if(b == *last)
    {
        *last = a;
        (*last)->next = NULL;
        free(b);
        return;
    }

    a->next = b->next;
    b->next->previous = a;
    free(b);
}

void Traversal(phan_tu *head)
{
    phan_tu *p = head;
    while (p != NULL)
    {
        printf("%d ", p->data);
        p = p->next;
    }
}

void TraversalReverse(phan_tu *last)
{
     phan_tu *p = last;
    while (p != NULL)
    {
        printf("%d ", p->data);
        p = p->previous;
    }
}

int main()
{
    phan_tu *first;
    phan_tu *last;

    // =========================
    // 1. Khởi tạo danh sách
    // =========================
    Init(&first, &last);

    printf("=== KHOI TAO ===\n");

    if (IsEmpty(first, last))
    {
        printf("Danh sach dang rong\n");
    }

    // =========================
    // 2. InsertFirst
    // =========================
    printf("\n=== INSERT FIRST ===\n");

    InsertFirst(&first, &last, 20);
    InsertFirst(&first, &last, 10);

    printf("Duyet xuoi: ");
    Traversal(first);

    printf("\nDuyet nguoc: ");
    TraversalReverse(last);

    // Kết quả:
    // 10 20
    // 20 10


    // =========================
    // 3. InsertLast
    // =========================
    printf("\n\n=== INSERT LAST ===\n");

    InsertLast(&first, &last, 30);
    InsertLast(&first, &last, 40);

    printf("Duyet xuoi: ");
    Traversal(first);

    printf("\nDuyet nguoc: ");
    TraversalReverse(last);

    // Kết quả:
    // 10 20 30 40
    // 40 30 20 10


    // =========================
    // 4. InsertAfter
    // =========================
    printf("\n\n=== INSERT AFTER ===\n");

    // Thêm 25 sau 20
    InsertAfter(&first, &last, 20, 25);

    printf("Duyet xuoi: ");
    Traversal(first);

    printf("\nDuyet nguoc: ");
    TraversalReverse(last);

    // Kết quả:
    // 10 20 25 30 40
    // 40 30 25 20 10


    // =========================
    // 5. DeletionFirst
    // =========================
    printf("\n\n=== DELETION FIRST ===\n");

    DeletionFirst(&first, &last);

    printf("Duyet xuoi: ");
    Traversal(first);

    printf("\nDuyet nguoc: ");
    TraversalReverse(last);

    // Kết quả:
    // 20 25 30 40
    // 40 30 25 20


    // =========================
    // 6. DeletionLast
    // =========================
    printf("\n\n=== DELETION LAST ===\n");

    DeletionLast(&first, &last);

    printf("Duyet xuoi: ");
    Traversal(first);

    printf("\nDuyet nguoc: ");
    TraversalReverse(last);

    // Kết quả:
    // 20 25 30
    // 30 25 20


    // =========================
    // 7. DeletionAfter
    // =========================
    printf("\n\n=== DELETION AFTER ===\n");

    // Xóa node phía sau 20
    // 20 <-> 25 <-> 30
    // => 20 <-> 30
    DeletionAfter(&first, &last, 20);

    printf("Duyet xuoi: ");
    Traversal(first);

    printf("\nDuyet nguoc: ");
    TraversalReverse(last);

    // Kết quả:
    // 20 30
    // 30 20


    // =========================
    // 8. Kiểm tra IsEmpty
    // =========================
    printf("\n\n=== KIEM TRA IS EMPTY ===\n");

    if (IsEmpty(first, last))
    {
        printf("Danh sach rong\n");
    }
    else
    {
        printf("Danh sach khong rong\n");
    }


    // =========================
    // 9. Xóa toàn bộ danh sách
    // =========================
    printf("\n=== XOA TOAN BO DANH SACH ===\n");

    while (!IsEmpty(first, last))
    {
        DeletionFirst(&first, &last);
    }

    if (IsEmpty(first, last))
    {
        printf("Da xoa het danh sach\n");
    }


    // =========================
    // 10. Kiểm tra lần cuối
    // =========================
    printf("\n=== KIEM TRA CUOI ===\n");

    printf("Duyet xuoi: ");
    Traversal(first);

    printf("\nDuyet nguoc: ");
    TraversalReverse(last);

    printf("\nDanh sach rong: %s\n",
           IsEmpty(first, last) ? "YES" : "NO");

    return 0;
}
