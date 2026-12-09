#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

// Cai dat stack bang link list
struct Node
{
    char data;
    struct Node *next;
};

typedef struct Node Node;

#define Max 10

bool IsEmpty(Node *head)
{
    return(head == NULL);
}

int push(Node **head, Node **tail, char s)
{
    Node *new = malloc(sizeof(Node));
    if(new == NULL)
    {
        printf("Khong du bo nho\n");
        return 0;
    }

    new->data = s;
    new->next = NULL;

    if(IsEmpty(*head))
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->next = *head;
        *head = new;
    }
}

int pop(Node **head, Node **tail, char *s)
{
    if(IsEmpty(*head))
    {
        printf("Stack rong\n");
        return 0;
    }

    Node *delete = *head;
    *head = (*head)->next;
    *s = delete->data;

    if(IsEmpty(*head))
    {
        *tail = NULL;
    }

    free(delete);
    return 1;
}

bool vaild_parentheses(Node **head, Node **tail, char string[])
{
    for(int i = 0; i < Max; i++)
    {
        if(string[i] == '(' || string[i] == '[' || string[i] == '{')
        {
            push(head, tail, string[i]);
        }
        else if (string[i] == ')' || string[i] == ']' || string[i] == '}')
        {
            if(IsEmpty(*head))
            {
                return false;
            }

            char char_check;
            pop(head, tail, &char_check);

            if(string[i] == ')' && char_check != '(' ||
               string[i] == ']' && char_check != '[' ||
               string[i] == '}' && char_check != '{')
               {
                return false;
               }
        } 
    }

    if(IsEmpty(*head))
    {
        return true;
    }
    else
    {
        return false;
    }
}

int main()
{
    printf("Kiem tra dau ngoac hop le\n");
    Node *head = NULL, *tail = NULL;

    char delete;
    char s[Max] = {'(','[','{','}',']'}; 
    
    if(vaild_parentheses(&head, &tail, s))
    {
        printf("Chuoi hop le\n");
    }
    else
    {
        printf("Chuoi khong hop le\n");
    }
}