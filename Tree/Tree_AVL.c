#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    int height;
    struct node *left;
    struct node *right;
};

typedef struct node Node;

Node* Creat_node(int value)
{
    Node *new_node = malloc(sizeof(Node));
    if(new_node == NULL)
    {
        return NULL;
    }

    new_node->data = value;
    new_node->height = 1;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

int Height(Node *root)
{
    if(root == NULL)
    {
        return 0;
    }

    if(root->left == NULL && root->right == NULL)
    {
        root->height = 1;
        return 1;
    }

    int height_left = 0, height_right = 0;
    height_left = Height(root->left);
    height_right = Height(root->right);
    if(height_left > height_right)
    {
        root->height = height_left + 1;
        return root->height;
    }
    else
    {
        root->height = height_right + 1;
        return root->height;
    }
}

int Get_balance(Node *root)
{
    if(root == NULL)
    {
        return 0;
    }

    int height_left = 0, height_right = 0;
    if(root->left == NULL)
    {
        height_left = 0;
    }
    else
    {
        height_left = root->left->height;
    }

    if(root->right == NULL)
    {
        height_right = 0;
    }
    else
    {
        height_right = root->right->height;
    }
    return height_left - height_right;
}

Node* Rotate_right(Node *root)
{
    if(root == NULL || root->left == NULL)
    {
        return root;
    }

    Node *new_root = root->left;
    root->left = new_root->right;
    new_root->right = root;
    
    Height(root);
    Height(new_root);
    return new_root;
}

Node* Rotate_left(Node *root)
{
    if(root == NULL || root->right == NULL)
    {
        return root;
    }

    Node *new_root = root->right;
    root->right = new_root->left;
    new_root->left = root;
    
    Height(root);
    Height(new_root);
    return new_root;
}

Node* Rotate_LR(Node *root)
{
    if(root == NULL || root->left == NULL)
    {
        return root;
    }

    root->left = Rotate_left(root->left);
    root = Rotate_right(root);
    
    return root;
}

Node* Rotate_RL(Node *root)
{
    if(root == NULL || root->right == NULL)
    {
        return root;
    }

    root->right = Rotate_right(root->right);
    root = Rotate_left(root);
    
    return root;
}

void Update_height(Node *root)
{
    if(root == NULL)
    {
        return;
    }

    int height_left = 0, height_right = 0;
    if(root->left != NULL)
    {
        height_left = root->left->height;
    }

    if(root->right != NULL)
    {
        height_right = root->right->height;
    }

    if(height_left > height_right)
    {
        root->height = height_left + 1;
    }
    else
    {
        root->height = height_right + 1;
    }
}

Node* Rebalance(Node *root)
{
    if (root == NULL)
    {
        return NULL;
    }

    Update_height(root);

    int balance = Get_balance(root);

    if (balance > 1)
    {
        if (Get_balance(root->left) < 0)
        {
            return Rotate_LR(root);
        }

        return Rotate_right(root);
    }

    if (balance < -1)
    {
        if (Get_balance(root->right) > 0)
        {
            return Rotate_RL(root);
        }

        return Rotate_left(root);
    }

    return root;
}

Node* Insert_node(Node *root, int value)
{
    // 1. Tim vi tri chen
    if(root == NULL)
    {
        return Creat_node(value); 
    }
    
    if(root->data > value)
    {
        root->left = Insert_node(root->left, value);
    }
    else
    {
        if(root->data < value)
        {
            root->right = Insert_node(root->right, value);
        }
        else
        {
            printf("Gia tri cua phan tu them vao trung voi phan tu dang co\n");
            return root;
        }
    }

    return Rebalance(root);

}

Node* Search_node(Node *root, int value)
{
    if(root == NULL)
    {
        return NULL;
    }

    if(root->data > value)
    {
        return Search_node(root->left, value);
    }

    if(root->data < value)
    {
        return Search_node(root->right, value);
    }

    if(root->data == value)
    {
        return root;
    }
}

// Duyet cay
// Inoder
void LNR(Node *root)
{
    if(root == NULL)
    {
        return;
    }
    else
    {
        LNR(root->left);
        printf("%d ", root->data);
        LNR(root->right);
    }
}

//preoder
void NLR(Node *root)
{
    if(root == NULL)
    {
        return;
    }
    else
    {
        printf("%d ", root->data);
        NLR(root->left);
        NLR(root->right);
    }
}

// Postoder
void LRN(Node *root)
{
    if(root == NULL)
    {
        return;
    }
    else
    {
        LRN(root->left);
        LRN(root->right);
        printf("%d ", root->data);
    }
}

void Free_tree(Node *root)
{
    if(root == NULL)
    {
        return;
    }

    Free_tree(root->left);
    Free_tree(root->right);
    free(root);
}


void Check_AVL(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    int balance = Get_balance(root);

    printf("Node %d: BF = %d", root->data, balance);

    if (balance < -1 || balance > 1)
    {
        printf(" --> MAT CAN BANG!");
    }
    else
    {
        printf(" --> OK");
    }

    printf("\n");

    Check_AVL(root->left);
    Check_AVL(root->right);
}

Node *Minvalue(Node *node)
{
    while(node->left != NULL)
    {
        node = node->left;
    }
    return node;
}

Node* Delete_node(Node *root, int value)
{
    if(root == NULL)
    {
        return NULL;
    }

    // Tim den nut can xoa
    if(root->data > value)
    {
        root->left = Delete_node(root->left, value);
    }
    else
    {
        if(root->data < value)
        {
            root->right = Delete_node(root->right, value);
        }
        else
        {
            // Nut chi co 1 nhanh hoac khong co nut con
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
            // Truong hop nut co 2 nhanh
            // chon 1 thang lam bo :D => nho nhat trong nhanh phai
            Node *temp = Minvalue(root->right);
            root->data = temp->data;
            
            // Xoa temp
            root->right = Delete_node(root->right, temp->data);
        }
    }
    
    return Rebalance(root);
}


int main()
{
    Node *root = NULL;
    int arr[] = {30, 20, 40, 10, 25, 35, 50};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Chen cac nut vao cay AVL
    for(int i = 0; i < n; i++)
    {
        root = Insert_node(root, arr[i]);
    }

    printf("Cay sau khi chen (LNR): ");
    LNR(root);
    printf("\n");

    printf("Duyet NLR: ");
    NLR(root);
    printf("\n");

    printf("Duyet LRN: ");
    LRN(root);
    printf("\n");

    // Tim kiem
    int value = 25;
    if(Search_node(root, value) != NULL)
        printf("Tim thay %d trong cay.\n", value);
    else
        printf("Khong tim thay %d trong cay.\n", value);

    // Xoa mot nut
    value = 20;
    root = Delete_node(root, value);

    printf("Cay sau khi xoa %d (LNR): ", value);
    LNR(root);
    printf("\n");

    // Kiem tra chieu cao va he so can bang cua goc
    if(root != NULL)
    {
        printf("Chieu cao cay: %d\n", root->height);
        printf("He so can bang goc: %d\n", Get_balance(root));
    }

    // Giai phong bo nho
    Free_tree(root);
    root = NULL;

    return 0;
}

