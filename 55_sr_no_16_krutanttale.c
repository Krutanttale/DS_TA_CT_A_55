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
    }
    else if (data > root->data)
        {
        root->right = insert_node(root->right, data);
    }
    return root;
}

int find_min(struct Node* root) {
    if (root == NULL) {
        printf("Error: BST is empty.\n");
        return -1;
    }

    struct Node* current = root;
    while (current->left != NULL) {
        current = current->left;
    }
    return current->data;
}

int find_max(struct Node* root) {
    if (root == NULL) {
        printf("Error: BST is empty.\n");
        return -1;
    }

    if (root->right == NULL) {
        return root->data;
    }
    return find_max(root->right);
}

int main() {
    struct Node* root = NULL;

    int elements[] = {50, 30, 70, 20, 40, 60, 80};
    int i;
    for (i = 0; i < 7; i++) {
        root = insert_node(root, elements[i]);
    }

    printf("BST created with values: 20, 30, 40, 50, 60, 70, 80\n");
    printf("---------------------------------------------------\n");

    int min_val = find_min(root);
    if (min_val != -1) {
        printf("Minimum element (Leftmost): %d\n", min_val);
    }

    int max_val = find_max(root);
    if (max_val != -1) {
        printf("Maximum element (Rightmost): %d\n", max_val);
    }

    return 0;
}
