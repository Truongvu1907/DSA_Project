#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<string.h>

// chua hoan thien 
// Cai dat stack bang link list
struct Node
{
    char data;
    struct Node *next;
};

typedef struct Node Node;

#define Max 5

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
        return 1;
    }
    else
    {
        new->next = *head;
        *head = new;
        return 1;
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

int delete(Node **head, Node**tail)
{
    if(IsEmpty(*head))
    {
        return 0;
    }

    Node *delete = *head;
    *head = (*head)->next;

    if(*head == NULL)
    {
        *tail == NULL;
    }

    free(delete);
    return 1;
}

int prec(char c)
{
    if(c == '^')
    {
        return 3;
    }

    if(c == '*' || c =='/')
    {
        return 2;
    }

    if(c == '+' || c == '-')
    {
        return 1;
    }

    return -1;
}

bool Isoperator(char c)
{
    return(c == '^' || c == '*'
          || c == '/' || c == '+' || c == '-'
          || c == '(' || c == ')');
}

void Infix_to_Postfix(char input[], char output[])
{
    Node *head = NULL, *tail = NULL;
    int i = 0, k = 0, len = strlen(input);
    for(i; i < len; i++)
    {
        if(!Isoperator(input[i]))
        {
            output[k] = input[i];
            k++;
        }
        else
        {
            if(input[i] == '(')
            {
                push(&head, &tail, input[i]);
                continue;
            }

            if(input[i] == ')')
            {
                while(!IsEmpty(head) && head->data != '(')
                {
                    pop(&head, &tail, &output[k]);
                    k++;
                }
                
                if(IsEmpty(head))
                {
                    printf("Thieu mo ngoac\n");
                    return;
                }

                char temp;
                pop(&head, &tail, &temp);
                continue;
            }

            while(!IsEmpty(head) && head->data != '(' 
                && (prec(input[i]) <= prec(head->data)))
            {
                pop(&head, &tail, &output[k]);
                k++;
            }
            push(&head, &tail, input[i]);
        }   
    }

    while(!IsEmpty(head))
    {
        if(head->data == '(')
        {
            printf("Thieu dong ngoac\n");
            return;
        }
        pop(&head, &tail, &output[k]);
        k++;
    }
}

int main()
{
    printf("Chuyen doi bieu thuc\n"); // Chuyển từ trung tố sang hậu tố
    char input[] = "A/(B+C)";
    int len = strlen(input);
    char output[len + 1];

    Infix_to_Postfix(input, output);

    for(int i = 0; i < len; i++)
    {
        printf("%c ", output[i]);
    }
    
}