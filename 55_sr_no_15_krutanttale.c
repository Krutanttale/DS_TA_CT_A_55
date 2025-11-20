#include <stdio.h>
struct Node
{
    int data;
    struct Node* left;
    struct Node* right;
};
struct Node* create_node(int data)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) return NULL;
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node* insert_node(struct Node* root, int data)
{
    if (root == NULL)
    {
        return create_node(data);
    }
    if (data < root->data)
    {
        root->left = insert_node(root->left, data);
    } else if (data > root->data) {
        root->right = insert_node(root->right, data);
    }
    return root;
}

void print_range(struct Node* root, int min, int max)
{
    if (root == NULL)
    {
        return;
    }

    if (root->data > min) {
        print_range(root->left, min, max);
    }

    if (root->data >= min && root->data <= max) {
        printf("%d ", root->data);
    }

    if (root->data < max) {
        print_range(root->right, min, max);
    }
}

int main() {
    struct Node* root = NULL;

    int elements[] = {50, 30, 70, 20, 40, 60, 80};
    int i;
    for (i = 0; i < 7; i++) {
        root = insert_node(root, elements[i]);
    }

    int min_range = 35;
    int max_range = 75;

    printf("BST created with values: 20, 30, 40, 50, 60, 70, 80\n");
    printf("---------------------------------------------------\n");

    printf("Printing nodes in range [%d, %d]:\n", min_range, max_range);

    print_range(root, min_range, max_range);

    printf("\n");

    return 0;
}
