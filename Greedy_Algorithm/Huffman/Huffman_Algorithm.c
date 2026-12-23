#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define CHAR_COUNT 256
#define MAX_CODE_LEN 256

char huffman_codes[CHAR_COUNT][MAX_CODE_LEN];

struct node
{
    char ch;
    int fred;
    struct node *left;
    struct node *right;
};

typedef struct node node;

node *createNode(char ch, int fred)
{
    node *new = malloc(sizeof(node));
    if(new == NULL)
    {
        printf("Khong du bo nho\n");
        return NULL;
    }
    new->ch = ch;
    new->fred = fred;
    new->left = NULL;
    new->right = NULL;
    return new;
}

int isLeaf(node *f)
{
    if(f == NULL)
    {
        return 0;
    }

    if(f->left == NULL && f->right == NULL)
    {
        return 1;
    }
    return 0;
}

void freeTree(node *root)
{
    if (root == NULL)
    {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int find_min(node *arr[], int n)
{
    int min_fred = arr[0]->fred, min_index = 0, i = 0;

    for(i = 1; i < n; i++)
    {
        if(min_fred >= arr[i]->fred)
        {
            min_fred = arr[i]->fred;
            min_index = i;
        }
    }
    return min_index;
}

node *buildHuffman(node *arr[], int n)
{
    if (n <= 0)
    {
        return NULL;
    }

    int count = n;

    while (count > 1)
    {
        int min1 = find_min(arr, count);

        node *left = arr[min1];

        for (int i = min1; i < count - 1; i++)
        {
            arr[i] = arr[i + 1];
        }
        count--;

        int min2 = find_min(arr, count);

        node *right = arr[min2];

        for (int i = min2; i < count - 1; i++)
        {
            arr[i] = arr[i + 1];
        }
        count--;

        node *parent = createNode('\0', left->fred + right->fred);

        if (parent == NULL)
        {
            freeTree(left);
            freeTree(right);

            for (int i = 0; i < count; i++)
                freeTree(arr[i]);

            return NULL;
        }

        parent->left = left;
        parent->right = right;

        arr[count] = parent;
        count++;
    }

    return arr[0];
}

void generateCodes(node *root, char code[], int depth)
{
    if(root == NULL)
    {
        return;
    }

    if(isLeaf(root))
    {
        code[depth] = '\0';
        printf("%c: %s\n", root->ch, code);

        unsigned char ch = (unsigned char)root->ch;
        strcpy(huffman_codes[ch], code);
        return;
    }

    code[depth] = '0';
    generateCodes(root->left, code, depth + 1);

    code[depth] = '1';
    generateCodes(root->right, code, depth + 1);
}

char *encode(const char *input)
{
    if (input == NULL)
    {
        return NULL;
    }

    size_t capacity = 1;
    size_t length = 0;

    for (size_t i = 0; input[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)input[i];

        if (huffman_codes[ch][0] == '\0')
        {
            printf("Khong co ma Huffman cho ky tu: %c\n", ch);
            return NULL;
        }

        capacity += strlen(huffman_codes[ch]);
    }

    char *encoded = malloc(capacity);

    if (encoded == NULL)
    {
        printf("Khong du bo nho\n");
        return NULL;
    }

    // Tra bang ma va noi cac ma Huffman
    for (size_t i = 0; input[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)input[i];
        size_t code_len = strlen(huffman_codes[ch]);

        memcpy(encoded + length, huffman_codes[ch], code_len);
        length += code_len;
    }

    encoded[length] = '\0';

    return encoded;
}

char *decode(const char *encoded, node *root)
{
    if (encoded == NULL || root == NULL)
    {
        return NULL;
    }

    size_t encoded_len = strlen(encoded);

    if (isLeaf(root))
    {
        char *decoded = malloc(encoded_len + 1);

        if (decoded == NULL)
        {
            return NULL;
        }

        for (size_t i = 0; i < encoded_len; i++)
        {
            if (encoded[i] != '0')
            {
                free(decoded);
                return NULL;
            }

            decoded[i] = root->ch;
        }

        decoded[encoded_len] = '\0';
        return decoded;
    }

    char *decoded = malloc(encoded_len + 1);

    if (decoded == NULL)
    {
        return NULL;
    }

    size_t out_index = 0;
    node *current = root;

    for (size_t i = 0; i < encoded_len; i++)
    {
        if (encoded[i] == '0')
        {
            current = current->left;
        }
        else if (encoded[i] == '1')
        {
            current = current->right;
        }
        else
        {
            free(decoded);
            return NULL;
        }

        if (current == NULL)
        {
            free(decoded);
            return NULL;
        }

        if (isLeaf(current))
        {
            decoded[out_index] = current->ch;
            out_index ++;
            current = root;
        }
    }

    if (current != root)
    {
        free(decoded);
        return NULL;
    }

    decoded[out_index] = '\0';
    return decoded;
}

char *readfile(const char *filename, size_t *length)
{
    FILE *fp = fopen(filename, "rb");
    if(fp == NULL)
    {
        printf("Khong mo duoc file\n");
        return NULL;
    }

    size_t capacity = 1024;
    size_t len = 0;
    char *data = malloc(capacity);
    if(data == NULL)
    {
        fclose(fp);
        return NULL;
    }

    int ch;
    while((ch = fgetc(fp)) != EOF)
    {
        if(len + 1 >= capacity)
        {
            capacity = capacity * 2;

            char *temp = realloc(data, capacity);
            if(temp == NULL)
            {
                free(data);
                fclose(fp);
                return NULL;
            }
            data = temp;
        }
        data[len++] = (char)ch;
        
    }
    if(ferror(fp))
    {
        free(data);
        fclose(fp);
        return NULL;
    }

    data[len] = '\0';
    fclose(fp);
    *length = len;
    return data;
}

int main(void)
{
    size_t length = 0;
    char *input = readfile("data_huffman.txt", &length);

    if (input == NULL)
        return 1;

    if (length == 0)
    {
        printf("File rong!\n");
        free(input);
        return 1;
    }

    // Bang tan suat
    int freq[CHAR_COUNT] = {0};

    for (size_t i = 0; i < length; i++)
    {
        unsigned char ch = (unsigned char)input[i];
        freq[ch]++;
    }

    //tao nut
    node *arr[CHAR_COUNT];
    int n = 0;

    for (int i = 0; i < CHAR_COUNT; i++)
    {
        if (freq[i] > 0)
        {
            arr[n] = createNode((char)i, freq[i]);

            if (arr[n] == NULL)
            {
                for (int j = 0; j < n; j++)
                    free(arr[j]);

                free(input);
                return 1;
            }

            n++;
        }
    }

    // xay cay huffman
    node *root = buildHuffman(arr, n);

    if (root == NULL)
    {
        free(input);
        return 1;
    }

    //sinh bang ma
    memset(huffman_codes, 0, sizeof(huffman_codes));

    char code[MAX_CODE_LEN];
    generateCodes(root, code, 0);

    // ma hoa
    char *encoded = encode(input);

    if (encoded == NULL)
    {
        freeTree(root);
        free(input);
        return 1;
    }

    printf("\nMa Huffman:\n%s\n", encoded);

    //giai ma
    char *decoded = decode(encoded, root);

    if (decoded == NULL)
    {
        printf("\nGiai ma that bai!\n");

        free(encoded);
        freeTree(root);
        free(input);
        return 1;
    }

    printf("\nDu lieu sau khi giai ma:\n%s\n", decoded);

    // so sanh kqua
    if (strcmp(input, decoded) == 0)
    {
        printf("\nKiem tra: THANH CONG!\n");
        printf("Du lieu giai ma trung khop voi du lieu ban dau.\n");
    }
    else
    {
        printf("\nKiem tra: THAT BAI!\n");
        printf("Du lieu giai ma khong trung khop.\n");
    }

    // Giai phong bo nho
    free(decoded);
    free(encoded);
    free(input);
    freeTree(root);

    return 0;
}