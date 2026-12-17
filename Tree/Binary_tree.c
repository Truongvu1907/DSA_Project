#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
};

typedef struct Node Node;

struct Quene
{
    Node *data;
    struct Quene *next;
};

typedef struct Quene Quene;

void enquene(Quene **head, Quene **tail, Node *value)
{
    Quene *new = malloc(sizeof(Quene));

    if(new == NULL)
    {
        printf("khong du bo nho\n");
        return;
    }

    new->data = value;
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
        return;
    }

    (*tail)->next = new;
    *tail = new;
}

Node* dequene(Quene **head, Quene **tail)
{
    if(*head == NULL)
    {
        printf("Quene rong\n");
        return NULL;
    }

    Quene *delete;
    delete = *head;
    *head = (*head)->next;
    
    Node *result = delete->data;
    if(*head == NULL)
    {
        *tail = NULL;
    }
    free(delete);
    return result;
}

Node* Insert_node(int value)
{
    Node *new = malloc(sizeof(Node));

    if(new == NULL)
    {
        printf("Khong du bo nho\n");
        return NULL;
    }

    new->data = value;
    new->left = NULL;
    new->right = NULL;
    return new;
}

// Duyet cau theo chieu sau
void Preorder(Node *root) //NLR
{
    if(root != NULL)
    {
        printf("%d ", root->data);
        Preorder(root->left);
        Preorder(root->right);
    }
}

void Inorder(Node *root) // LNR
{
    if(root != NULL)
    {
        Inorder(root->left);
        printf("%d ", root->data);
        Inorder(root->right);
    }
}

void Postorder(Node *root)
{
    if(root != NULL)
    {
        Postorder(root->left);
        Postorder(root->right);
        printf("%d ", root->data);
    }
}

//duyet cay theo chieu rong
void Level_order(Node*root)
{
    Quene *head = NULL, *tail = NULL;
    Node *result;
    if(root == NULL)
    {
        return;
    }

    enquene(&head, &tail, root);

    while(head != NULL)
    {
        result = dequene(&head, &tail);
        printf("%d ", result->data);

        if(result->left != NULL)
        {
            enquene(&head, &tail, result->left);
        }

        if(result->right != NULL)
        {
            enquene(&head, &tail, result->right);
        }
    }
}

int count_leaf(Node *root)
{
    if(root == NULL)
    {
        return 0;
    }
    if(root->left == NULL && root->right == NULL)
    {
        return 1;
    }
    else
    {
        return count_leaf(root->left) + count_leaf(root->right);
    }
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
    if(root == NULL)
    {
        return NULL;
    }

    if(root->data == value)
    {
        return root;
    }

    Node *result;
    result = Search_node(root->left, value);
    if(result != NULL)
    {
        return result;
    }

    result = Search_node(root->right, value);
    if(result != NULL)
    {
        return result;
    }
    return NULL;
}

void Mirror_tree(Node **root)
{
    if(*root == NULL)
    {
        return;
    }
    else
    {
        Node *temp = (*root)->left;
        (*root)->left = (*root)->right;
        (*root)->right = temp;
    }
    Mirror_tree(&(*root)->left);
    Mirror_tree(&(*root)->right);
}

int main()
{
    printf("Binary tree\n");
    Node *root = NULL;
    /*          10
               /  \
              5    6
             / \    \
            12  4    20
    */

    // Thêm các nút tạo cây
    root = Insert_node(10);
    root->left = Insert_node(5);
    root->left->left = Insert_node(12);
    root->left->right = Insert_node(4); 
    root->right = Insert_node(6);
    root->right->right = Insert_node(20);

    // Duyệt cây theo chiều sâu
    Preorder(root);
    printf("\n");
    Inorder(root);
    printf("\n");
    Postorder(root);
    printf("\n");

    // Duyệt cây theo chiều rộng
    printf("Tim kiem theo chieu rong\n");
    Level_order(root);
    printf("\n");

    // Đếm số nút lá
    int k = 0;
    k = count_leaf(root);
    printf("So la cua cay la: %d\n", k);

    //Chieu cao cua cay
    int height = 0;
    height = height_tree(root);
    printf("Chieu cao cua cay la: %d\n", height);

    // Tim kiem
    Node *temp = Search_node(root, 20);
    if(temp != NULL)
    {
        printf("Tim thay ket qua trong cay\n");
    }
    else
    {
        printf("Khong tim thay ket qua\n");
    }

    //Dao nguoc cay 
    Mirror_tree(&root);
    Preorder(root);
}