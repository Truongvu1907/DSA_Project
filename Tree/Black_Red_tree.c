#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef enum
{
    RED, BLACK
} Color;

struct Node
{
    int data;
    Color color;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
};

typedef struct Node RBnode;

/* =====================================================
   1. TAO NUT, TIM KIEM, DUYET CAY VA IN MAU
   ===================================================== */

RBnode *Create_node(int value)
{
    RBnode *node = malloc(sizeof(RBnode));

    if (node == NULL)
    {
        printf("Khong du bo nho!\n");
        return NULL;
    }

    node->data = value;
    node->color = RED;
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;

    return node;
}

RBnode *Search(RBnode *root, int value)
{
    if (root == NULL || root->data == value)
        return root;

    if (value < root->data)
        return Search(root->left, value);

    return Search(root->right, value);
}

void LNR(RBnode *root)
{
    if (root == NULL)
        return;

    LNR(root->left);
    printf("%d ", root->data);
    LNR(root->right);
}

void NLR(RBnode *root)
{
    if (root == NULL)
        return;

    printf("%d ", root->data);
    NLR(root->left);
    NLR(root->right);
}

void LRN(RBnode *root)
{
    if (root == NULL)
        return;

    LRN(root->left);
    LRN(root->right);
    printf("%d ", root->data);
}

/* In gia tri va mau theo thu tu LNR */
void Print_tree(RBnode *root)
{
    if (root == NULL)
        return;

    Print_tree(root->left);

    printf("%d(%s) ",
           root->data,
           root->color == RED ? "RED" : "BLACK");

    Print_tree(root->right);
}

void Print_status(RBnode *root)
{
    printf("Cay theo LNR: ");

    if (root == NULL)
        printf("(rong)");
    else
        Print_tree(root);

    printf("\n");
}

/* =====================================================
   2. CAC PHEP XOAY
   ===================================================== */

RBnode *Rotate_left(RBnode *node)
{
    if (node == NULL || node->right == NULL)
        return node;

    RBnode *new_node = node->right;

    node->right = new_node->left;

    if (node->right != NULL)
        node->right->parent = node;

    new_node->left = node;
    new_node->parent = node->parent;

    if (node->parent != NULL)
    {
        if (node == node->parent->left)
            node->parent->left = new_node;
        else
            node->parent->right = new_node;
    }

    node->parent = new_node;

    return new_node;
}

RBnode *Rotate_right(RBnode *node)
{
    if (node == NULL || node->left == NULL)
        return node;

    RBnode *new_node = node->left;

    node->left = new_node->right;

    if (node->left != NULL)
        node->left->parent = node;

    new_node->right = node;
    new_node->parent = node->parent;

    if (node->parent != NULL)
    {
        if (node == node->parent->left)
            node->parent->left = new_node;
        else
            node->parent->right = new_node;
    }

    node->parent = new_node;

    return new_node;
}

void Rotate_left_tree(RBnode **root, RBnode *node)
{
    RBnode *old_parent = node->parent;
    RBnode *new_subroot = Rotate_left(node);

    if (old_parent == NULL)
        *root = new_subroot;
}

void Rotate_right_tree(RBnode **root, RBnode *node)
{
    RBnode *old_parent = node->parent;
    RBnode *new_subroot = Rotate_right(node);

    if (old_parent == NULL)
        *root = new_subroot;
}

/* =====================================================
   3. SUA CAN BANG SAU KHI CHEN
   ===================================================== */

void Fix_insert(RBnode **root, RBnode *node)
{
    while (node != *root &&
           node->parent != NULL &&
           node->parent->color == RED)
    {
        RBnode *parent = node->parent;
        RBnode *grandparent = parent->parent;

        if (parent == grandparent->left)
        {
            RBnode *uncle = grandparent->right;

            /* Truong hop 1: Chu do */
            if (uncle != NULL && uncle->color == RED)
            {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;

                node = grandparent;
            }
            else
            {
                /* Truong hop 2: Lech trai-phai */
                if (node == parent->right)
                {
                    node = parent;
                    Rotate_left_tree(root, node);
                }

                parent = node->parent;
                grandparent = parent->parent;

                /* Truong hop 3: Trai-trai */
                parent->color = BLACK;
                grandparent->color = RED;

                Rotate_right_tree(root, grandparent);
            }
        }
        else
        {
            RBnode *uncle = grandparent->left;

            /* Truong hop 1 doi xung */
            if (uncle != NULL && uncle->color == RED)
            {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;

                node = grandparent;
            }
            else
            {
                /* Truong hop 2: Lech phai-trai */
                if (node == parent->left)
                {
                    node = parent;
                    Rotate_right_tree(root, node);
                }

                parent = node->parent;
                grandparent = parent->parent;

                /* Truong hop 3: Phai-phai */
                parent->color = BLACK;
                grandparent->color = RED;

                Rotate_left_tree(root, grandparent);
            }
        }
    }

    if (*root != NULL)
    {
        (*root)->color = BLACK;
        (*root)->parent = NULL;
    }
}

/* =====================================================
   4. CHEN NUT
   ===================================================== */

RBnode *Insert_node(RBnode *root, int value, RBnode **new_node)
{
    if (root == NULL)
    {
        *new_node = Create_node(value);
        return *new_node;
    }

    if (value < root->data)
    {
        root->left = Insert_node(root->left, value, new_node);

        if (root->left != NULL)
            root->left->parent = root;
    }
    else if (value > root->data)
    {
        root->right = Insert_node(root->right, value, new_node);

        if (root->right != NULL)
            root->right->parent = root;
    }
    else
    {
        printf("Gia tri %d da ton tai, khong chen.\n", value);
        return root;
    }

    return root;
}

void Insert_value(RBnode **root, int value)
{
    RBnode *new_node = NULL;

    *root = Insert_node(*root, value, &new_node);

    if (new_node != NULL)
    {
        Fix_insert(root, new_node);

        printf("\nSau khi chen %d:\n", value);
        Print_status(*root);
    }
}

/* =====================================================
   5. CAC HAM HO TRO XOA
   ===================================================== */

/* NULL duoc xem la nut BLACK */
Color Get_color(RBnode *node)
{
    if (node == NULL)
        return BLACK;

    return node->color;
}

/* Tim nut nho nhat trong cay con */
RBnode *Minimum(RBnode *node)
{
    if (node == NULL)
        return NULL;

    while (node->left != NULL)
        node = node->left;

    return node;
}

/* Thay cay con u bang cay con v */
void Transplant(RBnode **root, RBnode *u, RBnode *v)
{
    if (u->parent == NULL)
    {
        *root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }

    if (v != NULL)
        v->parent = u->parent;
}

/* =====================================================
   6. SUA CAN BANG SAU KHI XOA
   ===================================================== */

void Fix_delete(RBnode **root, RBnode *node, RBnode *parent)
{
    while (node != *root && Get_color(node) == BLACK)
    {
        if (parent == NULL)
            break;

        if (node == parent->left)
        {
            RBnode *sibling = parent->right;

            /* Truong hop 1: Anh em do */
            if (Get_color(sibling) == RED)
            {
                sibling->color = BLACK;
                parent->color = RED;

                Rotate_left_tree(root, parent);
                sibling = parent->right;
            }

            /* Truong hop 2: Anh em den, hai con den */
            if (sibling != NULL &&
                Get_color(sibling->left) == BLACK &&
                Get_color(sibling->right) == BLACK)
            {
                sibling->color = RED;

                node = parent;
                parent = node->parent;
            }
            else if (sibling == NULL)
            {
                /* Khong co anh em: day viec sua len cha */
                node = parent;
                parent = node->parent;
            }
            else
            {
                /* Truong hop 3: Con xa den, con gan do */
                if (Get_color(sibling->right) == BLACK)
                {
                    if (sibling->left != NULL)
                        sibling->left->color = BLACK;

                    sibling->color = RED;
                    Rotate_right_tree(root, sibling);

                    sibling = parent->right;
                }

                /* Truong hop 4: Con xa do */
                sibling->color = parent->color;
                parent->color = BLACK;

                if (sibling->right != NULL)
                    sibling->right->color = BLACK;

                Rotate_left_tree(root, parent);

                node = *root;
                parent = NULL;
            }
        }
        else
        {
            /* Cac truong hop doi xung */
            RBnode *sibling = parent->left;

            /* Truong hop 1: Anh em do */
            if (Get_color(sibling) == RED)
            {
                sibling->color = BLACK;
                parent->color = RED;

                Rotate_right_tree(root, parent);
                sibling = parent->left;
            }

            /* Truong hop 2: Anh em den, hai con den */
            if (sibling != NULL &&
                Get_color(sibling->left) == BLACK &&
                Get_color(sibling->right) == BLACK)
            {
                sibling->color = RED;

                node = parent;
                parent = node->parent;
            }
            else if (sibling == NULL)
            {
                node = parent;
                parent = node->parent;
            }
            else
            {
                /* Truong hop 3: Con xa den, con gan do */
                if (Get_color(sibling->left) == BLACK)
                {
                    if (sibling->right != NULL)
                        sibling->right->color = BLACK;

                    sibling->color = RED;
                    Rotate_left_tree(root, sibling);

                    sibling = parent->left;
                }

                /* Truong hop 4: Con xa do */
                sibling->color = parent->color;
                parent->color = BLACK;

                if (sibling->left != NULL)
                    sibling->left->color = BLACK;

                Rotate_right_tree(root, parent);

                node = *root;
                parent = NULL;
            }
        }
    }

    if (node != NULL)
        node->color = BLACK;

    if (*root != NULL)
    {
        (*root)->color = BLACK;
        (*root)->parent = NULL;
    }
}

/* =====================================================
   7. XOA NUT
   ===================================================== */

void Delete_node(RBnode **root, int value)
{
    RBnode *z = Search(*root, value);

    if (z == NULL)
    {
        printf("\nKhong tim thay %d de xoa.\n", value);
        return;
    }

    RBnode *y = z;
    RBnode *x = NULL;
    RBnode *x_parent = NULL;

    Color original_color = y->color;

    /* Truong hop 1: z khong co con trai */
    if (z->left == NULL)
    {
        x = z->right;
        x_parent = z->parent;

        Transplant(root, z, z->right);

        if (x != NULL)
            x_parent = x->parent;
    }
    /* Truong hop 2: z khong co con phai */
    else if (z->right == NULL)
    {
        x = z->left;
        x_parent = z->parent;

        Transplant(root, z, z->left);

        if (x != NULL)
            x_parent = x->parent;
    }
    /* Truong hop 3: z co hai con */
    else
    {
        y = Minimum(z->right);
        original_color = y->color;
        x = y->right;

        if (y->parent == z)
        {
            x_parent = y;

            if (x != NULL)
                x->parent = y;
        }
        else
        {
            x_parent = y->parent;

            Transplant(root, y, y->right);

            y->right = z->right;
            y->right->parent = y;
        }

        Transplant(root, z, y);

        y->left = z->left;
        y->left->parent = y;

        y->color = z->color;
    }

    free(z);

    /*
       Chi can sua can bang neu mau cua nut
       thuc su bi lay ra khoi vi tri cu la BLACK.
    */
    if (original_color == BLACK)
        Fix_delete(root, x, x != NULL ? x->parent : x_parent);

    printf("\nSau khi xoa %d:\n", value);
    Print_status(*root);
}

/* =====================================================
   8. KIEM TRA TINH HOP LE CUA CAY DO-DEN
   ===================================================== */

int Check_RB(RBnode *node, RBnode *parent,
             long long min_value, long long max_value,
             int *black_height)
{
    if (node == NULL)
    {
        /* Moi la NIL duoc tinh la mot nut den */
        *black_height = 1;
        return 1;
    }

    if (node->parent != parent)
        return 0;

    if (node->data <= min_value || node->data >= max_value)
        return 0;

    if (node->color != RED && node->color != BLACK)
        return 0;

    /* Nut do khong duoc co con do */
    if (node->color == RED &&
        (Get_color(node->left) == RED ||
         Get_color(node->right) == RED))
    {
        return 0;
    }

    int left_black_height;
    int right_black_height;

    if (!Check_RB(node->left, node,
                  min_value, node->data,
                  &left_black_height))
    {
        return 0;
    }

    if (!Check_RB(node->right, node,
                  node->data, max_value,
                  &right_black_height))
    {
        return 0;
    }

    if (left_black_height != right_black_height)
        return 0;

    *black_height = left_black_height;

    if (node->color == BLACK)
        (*black_height)++;

    return 1;
}

int Validate_RB(RBnode *root)
{
    if (root == NULL)
        return 1;

    if (root->parent != NULL || root->color != BLACK)
        return 0;

    int black_height;

    return Check_RB(root, NULL, LLONG_MIN, LLONG_MAX,
                    &black_height);
}

/* =====================================================
   9. GIAI PHONG BO NHO
   ===================================================== */

void Free_tree(RBnode *root)
{
    if (root == NULL)
        return;

    Free_tree(root->left);
    Free_tree(root->right);
    free(root);
}

/* =====================================================
   10. MAIN: THU NGHIEM 10 GIA TRI
   ===================================================== */

int main(void)
{
    RBnode *root = NULL;

    int values[] = {50, 20, 70, 90, 60, 10, 30, 80, 100, 25};
    int n = sizeof(values) / sizeof(values[0]);

    printf("========== CHEN NUT ==========\n");

    for (int i = 0; i < n; i++)
    {
        Insert_value(&root, values[i]);

        printf("Kiem tra cay: %s\n",
               Validate_RB(root) ? "HOP LE" : "KHONG HOP LE");
    }

    printf("\n========== CAC KIEU DUYET ==========\n");

    printf("LNR: ");
    LNR(root);
    printf("\n");

    printf("NLR: ");
    NLR(root);
    printf("\n");

    printf("LRN: ");
    LRN(root);
    printf("\n");

    printf("\n========== TIM KIEM ==========\n");

    int target = 60;
    RBnode *found = Search(root, target);

    if (found != NULL)
    {
        printf("Tim thay %d, mau %s\n",
               found->data,
               found->color == RED ? "RED" : "BLACK");
    }
    else
    {
        printf("Khong tim thay %d\n", target);
    }

    printf("\n========== XOA NUT ==========\n");

    int delete_values[] = {30, 70, 50};
    int delete_count =
        sizeof(delete_values) / sizeof(delete_values[0]);

    for (int i = 0; i < delete_count; i++)
    {
        Delete_node(&root, delete_values[i]);

        printf("Kiem tra cay: %s\n",
               Validate_RB(root) ? "HOP LE" : "KHONG HOP LE");
    }

    printf("\n========== KET THUC ==========\n");
    printf("Cay cuoi cung: ");
    Print_status(root);

    Free_tree(root);
    root = NULL;

    return 0;
}