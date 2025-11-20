#include <stdio.h>
#define MAX_SIZE 32
int stack[MAX_SIZE];
int top = -1;
void push(int data)
{
    if (top >= MAX_SIZE - 1)
    {
        printf("Stack Overflow\n");
        return;
    }
    top++;
    stack[top] = data;
}
int pop()
{
    if (top < 0)
    {
        return -1;
    }
    int data = stack[top];
    top--;
    return data;
}
void decimalToBinary(int decimal_num)
{
    if (decimal_num == 0)
    {
        printf("Binary equivalent: 0\n");
        return;
    }
    int temp = decimal_num;
    while (temp > 0)
    {
        int remainder = temp % 2;
        push(remainder);
        temp = temp / 2;
    }
    printf("Binary equivalent of %d: ", decimal_num);
    while (top != -1)
    {
        printf("%d", pop());
    }
    printf("\n");
}
int main()
{
    int decimal;
    printf("Enter a non-negative decimal integer: ");
    scanf("%d", &decimal);
    if (decimal < 0)
    {
        printf("Error: Please enter a non-negative integer.\n");
        return 1;
    }
    decimalToBinary(decimal);
    return 0;
}
