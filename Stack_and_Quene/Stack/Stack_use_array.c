#include<stdio.h>
#include<stdbool.h>

#define Max 100

bool IsEmpty(int stackpointer)
{
    return (stackpointer == -1);
}

int push(int stack[], int *stackpointer, int x)
{
    if(*stackpointer == Max - 1)
    {
        printf("Stack is full\n");
        return 0;
    }
    *stackpointer = *stackpointer + 1;
    stack[*stackpointer] = x;
    return 1;
}

int pop(int stack[], int *stackpointer)
{
    if(IsEmpty(*stackpointer))
    {
       printf("Stack rong, khong co gi de xoa\n");
       return 0; 
    }

    stack[*stackpointer] = 0;
    *stackpointer = *stackpointer - 1;
}

int peek(int stack[], int stackpointer)
{
    if(IsEmpty(stackpointer))
    {
        printf("Stack rong, khong co gi de xem\n");
        return 0;
    }

    return stack[stackpointer];
}

int main()
{
    printf("Cai dat stack bang mang\n");

    int stack[Max];
    int stackpointer = -1;

    push(stack, &stackpointer, 10);
    push(stack, &stackpointer, 20);
    pop(stack, &stackpointer);
    push(stack, &stackpointer, 30);

    for(int i = stackpointer; i >= 0; i--)
    {
        printf("%d ", stack[i]);
    }

    printf("\n");

    printf("%d ", peek(stack, stackpointer));
}