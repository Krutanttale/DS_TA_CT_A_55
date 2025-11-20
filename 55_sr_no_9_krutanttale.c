#include <stdio.h>
struct Node
{
    int data;
    struct Node* next;
};
struct Node* top = NULL;
void push(int data)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Stack Overflow! Memory allocation failed.\n");
        return;
    }
    newNode->data = data;
    newNode->next = top;
    top = newNode;
    printf("Pushed %d onto the stack.\n", data);
}
int pop()
{
    if (top == NULL)
    {
        printf("Stack Underflow! Stack is empty.\n");
        return -1;
    }
    int popped_data = top->data;
    struct Node* temp = top;
    top = top->next;
    free(temp);
    return popped_data;
}
int peek()
{
    if (top == NULL)
    {
        printf("Stack is empty.\n");
        return -1;
    }
    return top->data;
}
void display()
{
    struct Node* current = top;
    if (current == NULL)
    {
        printf("Stack is Empty.\n");
        return;
    }
    printf("\nStack elements (Top to Bottom): \n");
    while (current != NULL)
    {
        printf("| %3d |\n", current->data);
        current = current->next;
    }
    printf("-------\n");
}
int main()
{
    push(10);
    push(20);
    push(30);
    display();
    printf("Peek element: %d\n", peek());
    printf("Popped element: %d\n", pop());
    printf("Popped element: %d\n", pop());
    display();
    push(40);
    display();
    printf("Popped element: %d\n", pop());
    printf("Popped element: %d\n", pop());
    printf("Popped element: %d\n", pop());
    return 0;
}
