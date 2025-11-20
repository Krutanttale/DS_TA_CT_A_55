#include <stdio.h>
#define MAX_SIZE 10
int arr[MAX_SIZE];
int front1 = -1;
int rear1 = -1;
int front2 = MAX_SIZE;
int rear2 = MAX_SIZE;
void enqueue1(int data)
{
    if (rear1 + 1 == rear2)
    {
        printf("Queue 1 Overflow.\n");
        return;
    }
    if (front1 == -1)
    {
        front1 = 0;
    }
    rear1++;
    arr[rear1] = data;
    printf("Enqueued %d into Queue 1.\n", data);
}
int dequeue1()
{
    if (front1 == -1)
    {
        printf("Queue 1 Underflow - Queue is empty.\n");
        return -1;
    }
    int data = arr[front1];
    if (front1 == rear1)
    {
        front1 = -1;
        rear1 = -1;
    }
    else
    {
        front1++;
    }
    return data;
}
void enqueue2(int data)
{
    if (rear2 - 1 == rear1)
    {
        printf("Queue 2 Overflow - Array is full.\n");
        return;
    }
    if (front2 == MAX_SIZE)
    {
        front2 = MAX_SIZE - 1;
    }
    rear2--;
    arr[rear2] = data;
    printf("Enqueued %d into Queue 2.\n", data);
}
int dequeue2()
{
    if (front2 == MAX_SIZE)
    {
        printf("Queue 2 Underflow - Queue is empty.\n");
        return -1;
    }
    int data = arr[front2];
    if (front2 == rear2)
    {
        front2 = MAX_SIZE;
        rear2 = MAX_SIZE;
    }
    else
    {
        front2--;
    }
    return data;
}
void display()
{
    printf("\n--- Current Array State ---\n");
    int i;
    printf("Queue 1: ");
    if (front1 != -1)
    {
        for (i = front1; i <= rear1; i++)
        {
            printf("%d ", arr[i]);
        }
    }
    else
    {
        printf("Empty");
    }
    printf("\nQueue 2: ");
    if (front2 != MAX_SIZE)
    {
        for (i = front2; i >= rear2; i--)
        {
            printf("%d ", arr[i]);
        }
    }
    else
    {
        printf("Empty");
    }
    printf("\n---------------------------\n");
}
int main()
{
    enqueue1(10);
    enqueue2(50);
    enqueue1(20);
    enqueue2(60);
    display();
    printf("Dequeued from Queue 1: %d\n", dequeue1());
    printf("Dequeued from Queue 2: %d\n", dequeue2());
    display();
    enqueue1(30);
    enqueue2(70);
    enqueue1(40);
    enqueue2(80);
    enqueue1(90);
    enqueue2(100);
    enqueue1(110);
    display();
    return 0;
}
