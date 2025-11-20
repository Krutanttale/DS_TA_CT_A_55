#include <stdio.h>
struct Node
{
    int data;
    struct Node* left;
    struct Node* right;
};
struct QNode
{
    struct Node* node;
    struct QNode* next;
};
struct QNode* q_front = NULL;
struct QNode* q_rear = NULL;
void enqueue(struct Node* node)
{
    if (node == NULL) return;
    struct QNode* newNode = (struct QNode*)malloc(sizeof(struct QNode));
    if (newNode == NULL) return;
    newNode->node = node;
    newNode->next = NULL;
    if (q_rear == NULL)
    {
        q_front = q_rear = newNode;
        return;
    }
    q_rear->next = newNode;
    q_rear = newNode;
}
struct Node* dequeue()
{
    if (q_front == NULL) return NULL;
    struct QNode* temp = q_front;
    struct Node* node = temp->node;
    q_front = q_front->next;
    if (q_front == NULL) q_rear = NULL;
    free(temp);
    return node;
}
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

void inorder(struct Node* root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(struct Node* root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct Node* root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

void bfs_level_order(struct Node* root) {
    if (root == NULL) return;
    enqueue(root);

    while (q_front != NULL) {
        struct Node* current = dequeue();
        printf("%d ", current->data);

        if (current->left != NULL) enqueue(current->left);
        if (current->right != NULL) enqueue(current->right);
    }
}

void mirror_tree(struct Node* root) {
    if (root == NULL) return;

    mirror_tree(root->left);
    mirror_tree(root->right);

    struct Node* temp = root->left;
    root->left = root->right;
    root->right = temp;
}

struct Node* search_node(struct Node* root, int target) {
    if (root == NULL || root->data == target) {
        return root;
    }
    if (target < root->data) {
        return search_node(root->left, target);
    }
    return search_node(root->right, target);
}

struct Node* find_parent(struct Node* root, int target) {
    if (root == NULL || root->data == target) return NULL;

    struct Node* current = root;
    struct Node* parent = NULL;

    while (current != NULL) {
        if (current->data == target) break;
        parent = current;
        if (target < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    if (current != NULL) {
        return parent;
    }
    return NULL;
}

void find_children(struct Node* root, int target) {
    struct Node* targetNode = search_node(root, target);
    if (targetNode == NULL) {
        printf("Node %d not found.\n", target);
        return;
    }
    printf("Children of %d: ", target);
    if (targetNode->left != NULL) {
        printf("%d (Left) ", targetNode->left->data);
    }
    if (targetNode->right != NULL) {
        printf("%d (Right) ", targetNode->right->data);
    }
    if (targetNode->left == NULL && targetNode->right == NULL) {
        printf("None");
    }
    printf("\n");
}

struct Node* find_sibling(struct Node* root, int target) {
    struct Node* parent = find_parent(root, target);
    if (parent == NULL || parent->data == target) return NULL;

    if (parent->left && parent->left->data == target) {
        return parent->right;
    }
    if (parent->right && parent->right->data == target) {
        return parent->left;
    }
    return NULL;
}

struct Node* find_grandparent(struct Node* root, int target) {
    struct Node* parent = find_parent(root, target);
    if (parent == NULL) return NULL;
    return find_parent(root, parent->data);
}

struct Node* find_uncle(struct Node* root, int target) {
    struct Node* parent = find_parent(root, target);
    if (parent == NULL) return NULL;

    struct Node* grandparent = find_parent(root, parent->data);
    if (grandparent == NULL) return NULL;

    if (grandparent->left == parent) {
        return grandparent->right;
    } else {
        return grandparent->left;
    }
}

int main() {
    struct Node* root = NULL;

    int elements[] = {50, 30, 70, 20, 40, 60, 80};
    int i;
    for (i = 0; i < 7; i++) {
        root = insert_node(root, elements[i]);
    }

    printf("--- Tree Creation and Traversal ---\n");

    printf("Inorder Traversal: ");
    inorder(root);
    printf("\n");

    printf("Preorder Traversal: ");
    preorder(root);
    printf("\n");

    printf("Postorder Traversal: ");
    postorder(root);
    printf("\n");

    printf("Level Order Traversal: ");
    bfs_level_order(root);
    printf("\n");

    int target = 40;

    printf("\n--- Node Relationships for %d ---\n", target);

    struct Node* parent = find_parent(root, target);
    printf("Parent of %d: %s\n", target, parent ? parent->data : "None/Root");

    find_children(root, target);

    struct Node* sibling = find_sibling(root, target);
    printf("Sibling of %d: %s\n", target, sibling ? sibling->data : "None/Root");

    struct Node* gp = find_grandparent(root, target);
    printf("Grandparent (GP) of %d: %s\n", target, gp ? gp->data : "None");

    struct Node* uncle = find_uncle(root, target);
    printf("Uncle of %d: %s\n", target, uncle ? uncle->data : "None");

    printf("\n--- Mirroring Test ---\n");
    mirror_tree(root);
    printf("Inorder Traversal (After Mirror): ");
    inorder(root);
    printf("\n");

    return 0;
}
