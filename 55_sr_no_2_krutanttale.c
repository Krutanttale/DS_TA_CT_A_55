#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1;
int rear = -1;

int Empty()
{
    return (front==-1);
}

int Full()
{
    return (rear==MAX-1);
}

void enqueue(int item)
{
    if (Full())
    {
        printf("\nQueue Overflow\n");
        return;
    }

    if (front==-1)
    {
        front=0;
    }
    rear++;
    queue[rear]=item;
    printf("\nEnqueued: %d\n",item);
}

int dequeue()
{
    int deletedItem;
    if (Empty())
    {
        printf("\nQueue is empty.\n");
        return -1;
    }
    deletedItem = queue[front];
    if (front==rear)
    {
        front=-1;
        rear=-1;
    }
    else
    {
        front++;
    }
    printf("\nDequeued: %d\n",deletedItem);
    return deletedItem;
}

void display()
{
    int i;
    if (Empty())
    {
        printf("\nQueue is empty\n");
        return;
    }
    printf("\nQueue elements are: ");
    for (i=front;i<=rear;i++)
    {
        printf("%d ",queue[i]);
    }
    printf("\n");
}

int main()
{
    int choice,value;
    while(1)
        {
        printf("\n\n1. Enqueue (Insert)\n");
        printf("2. Dequeue (Delete)\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch (choice)
        {
            case 1:
                printf("Enter value to enqueue: ");
                scanf("%d",&value);
                enqueue(value);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
