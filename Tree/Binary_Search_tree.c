#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
};

typedef struct Node Node;

void Insert_Node(Node **root, int value)
{
    Node *temp, *temp1;
    if(*root == NULL)
    {
        *root = malloc(sizeof(Node));
        if(*root == NULL)
        {
            printf("Khong du bo nho cap phat\n");
            return;
        }

        (*root)->data = value;
        (*root)->left = NULL;
        (*root)->right = NULL;
        return;
    }
    else
    {
        temp = *root;
        while(temp != NULL)
        {
            temp1 = temp;
            if(temp->data == value) // loai bo phan tu trung lap
            {
                return;
            }
            else
            {
                if(temp->data < value)
                {
                    temp = temp->right;
                }
                else
                {
                    temp = temp->left;
                }
            }
        }

        if(temp1->data < value)
        {
            temp1->right = malloc(sizeof(Node));
            if(temp1->right == NULL)
            {
                printf("Khong du bo nho cap phat\n");
                return;
            }
            
            temp1 = temp1->right;
            temp1->data = value;
            temp1->left = NULL;
            temp1->right = NULL;
            return;
        }
        else
        {
            temp1->left = malloc(sizeof(Node));
            if(temp1->left == NULL)
            {
                printf("Khong du bo nho cap phat\n");
                return;
            }
            temp1 = temp1->left;
            temp1->data = value;
            temp1->left = NULL;
            temp1->right = NULL;
            return;
        }
    }
}

void Pre_order(Node *root)
{
    if(root != NULL)
    {
        printf("%d ", root->data);
        Pre_order(root->left);
        Pre_order(root->right);
    }
}

void In_order(Node *root)
{
    if(root != NULL)
    {
        In_order(root->left);
        printf("%d ", root->data);
        In_order(root->right);
    }
}

void Post_order(Node *root)
{
    if(root != NULL)
    {
        Post_order(root->left);
        Post_order(root->right);
        printf("%d ", root->data);
    }
}

void Count_node(Node *root, int *count)
{
    if(root != NULL)
    {
        *count = *count + 1;
        Count_node(root->left, count);
        Count_node(root->right, count);
    }
}

Node* Min_node(Node *root)
{
    while(root != NULL && root->left != NULL)
    {
        root = root->left;
    }
    return root;
}

Node* Max_node(Node *root)
{
    while(root != NULL && root->right != NULL)
    {
        root = root->right;
    }
    return root;
}

int max(int a, int b)
{
    if(a > b)
    {
        return a;
    }
    else
    {
        return b;
    }
}

int height_tree(Node *root)
{
    if(root == NULL)
    {
        return 0;
    }
    else
    {
        return 1 + max(height_tree(root->left), height_tree(root->right));
    }
}

Node* Search_node(Node *root, int value)
{
    while(root != NULL)
    {
        if(root->data == value)
        {
            return root;
        }
        else
        {
            if(root->data < value)
            {
                root = root->right;
            }
            else
            {
                root = root->left;
            }
        }
    }
    return NULL;
}

Node* delete_node(Node *root, int value)
{
    if(root == NULL)
    {
        return root;
    }

    if(root->data < value)
    {
        root->right = delete_node(root->right, value);
    }
    else
    {
        if(root->data > value)
        {
            root->left = delete_node(root->left, value);
        }
        else
        {
            //Truong hop node can xoa chi co 1 con
            if(root->left == NULL)
            {
                Node *temp = root->right;
                free(root);
                return temp;
            }
            else
            {
                if(root->right == NULL)
                {
                    Node *temp = root->left;
                    free(root);
                    return temp;
                }
            }

            // Nút cần xóa có 2 nút con, ta chọn nút con nhỏ nhất
            // bên phải làm cha mới
            Node *temp = Min_node(root->right);
            root->data = temp->data;
            root->right = delete_node(root->right, root->data);
        }
    }
    return root;
}

int main()
{
    printf("Cay nhi phan tim kiem\n");

    Node *root = NULL;
    Insert_Node(&root, 10);
    Insert_Node(&root, 20);
    Insert_Node(&root, 5);
    Insert_Node(&root, 3);
    Insert_Node(&root, 7);
    Insert_Node(&root, 30);
    Insert_Node(&root, 15); 
    Insert_Node(&root, 10);
    Insert_Node(&root, 30);

    // duyet cay
    printf("Pre order: ");
    Pre_order(root);
    printf("\n");

    printf("In order: ");
    In_order(root);
    printf("\n");

    printf("Post order: ");
    Post_order(root);
    printf("\n");

    // Dem so nut
    int counter = 0;
    Count_node(root, &counter);
    printf("So nut trong cay la: %d\n", counter);

    // Min node va max node
    Node *min_node, *max_node;
    min_node = Min_node(root);
    max_node = Max_node(root);
    printf("Node co gia tri nho nhat la: %d\n", min_node->data);
    printf("Node co gia tri lon nhat la: %d\n", max_node->data);

    // Chieu cao cua cay
    int height = height_tree(root);
    printf("Chieu cao cua cay la: %d\n", height);

    //Tim kiem node
    Node *Search = Search_node(root, 30);
    if(Search != NULL)
    {
        printf("Da tim thay node %d \n", Search->data);
    }
    else
    {
        printf("Khong tim thay node\n");
    }

    // xoa node
    root = delete_node(root, 20);
    In_order(root);
}