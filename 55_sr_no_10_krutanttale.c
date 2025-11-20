#include <stdio.h>
struct Node
{
    int data;
    struct Node* next;
};
struct Node* front = NULL;
struct Node* rear = NULL;
void enqueue(int data)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Queue Overflow! Memory allocation failed.\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    if (rear == NULL)
    {
        front = rear = newNode;
    } else
    {
        rear->next = newNode;
        rear = newNode;
    }
    printf("Enqueued %d into the queue.\n", data);
}
int dequeue()
{
    if (front == NULL)
    {
        printf("Queue Underflow! Queue is empty.\n");
        return -1;
    }
    int dequeued_data = front->data;
    struct Node* temp = front;
    front = front->next;
    if (front == NULL)
    {
        rear = NULL;
    }
    free(temp);
    return dequeued_data;
}
void display()
{
    struct Node* current = front;
    if (current == NULL)
    {
        printf("Queue is Empty.\n");
        return;
    }
    printf("\nQueue elements (Front to Rear): \n");
    while (current != NULL)
    {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}
int main()
{
    enqueue(100);
    enqueue(200);
    enqueue(300);
    display();
    printf("Dequeued element: %d\n", dequeue());
    printf("Dequeued element: %d\n", dequeue());
    display();
    enqueue(400);
    display();
    printf("Dequeued element: %d\n", dequeue());
    printf("Dequeued element: %d\n", dequeue());
    printf("Dequeued element: %d\n", dequeue());
    display();
    return 0;
}
