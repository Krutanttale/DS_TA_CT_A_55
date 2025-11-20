#include <stdio.h>
#define MAX 5

int stack[MAX];
int top = -1;

void push(int data);
void pop();
void display();

int main()
{
    int choice, value;
    do
        {
        printf("\n---Stack Operations---\n");
        printf("1.Push\n");
        printf("2.Pop\n");
        printf("3.Display\n");
        printf("4.Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("Enter value to push: ");
                scanf("%d",&value);
                push(value);
                break;
            case 2:
                pop();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice!=4);

    return 0;
}

void push(int data)
{
    if (top>=MAX-1)
    {
        printf("\nSTACK OVERFLOW\n");
    }
    else
    {
        top++;
        stack[top]=data;
        printf("Pushed %d onto the stack.\n",data);
    }
}
void pop()
{
    if (top==-1)
    {
        printf("\nSTACK UNDERFLOW\n");
    }
    else
    {
        int popped_value = stack[top];
        top--;
        printf("Popped element: %d\n", popped_value);
    }
}
void display()
{
    if (top==-1)
    {
        printf("\nStack is empty.\n");
    }
    else
    {
        printf("\nStack elements:\n");
        for (int i=top;i>=0;i--)
        {
            printf("|%d|\n",stack[i]);
            printf("-------\n");
        }
    }
}
