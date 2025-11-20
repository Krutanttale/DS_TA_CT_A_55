#include <stdio.h>
#include <string.h>
#define MAX_SIZE 100
char stack[MAX_SIZE];
int top = -1;
void push(char item)
{
    if (top >= MAX_SIZE - 1)
    {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = item;
}
char pop()
{
    if (top < 0)
    {
        return '\0';
    }
    return stack[top--];
}
char peek()
{
    if (top < 0)
    {
        return '\0';
    }
    return stack[top];
}
void reverse_string(char* str)
{
    int n = strlen(str);
    int i, j;
    char temp;
    for (i = 0, j = n - 1; i < j; i++, j--)
    {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}
int is_operator(char symbol)
{
    return (symbol == '+' || symbol == '-' || symbol == '*' || symbol == '/' || symbol == '^');
}
int precedence(char symbol)
{
    if (symbol == '^')
        return 3;
    else if (symbol == '*' || symbol == '/')
        return 2;
    else if (symbol == '+' || symbol == '-')
        return 1;
    else
        return 0;
}
void infix_to_prefix(char* infix, char* prefix)
{
    int i, j;
    char next_char;
    char temp_postfix[MAX_SIZE];
    reverse_string(infix);
    for (i = 0; i < strlen(infix); i++)
        {
        if (infix[i] == '(')
        {
            infix[i] = ')';
        }
    else if (infix[i] == ')')
        {
            infix[i] = '(';
        }
    }
    j = 0;
    for (i = 0; i < strlen(infix); i++)
    {
        next_char = infix[i];
        if (next_char == ' ' || next_char == '\t')
        {
            continue;
        }
        if (isalnum(next_char))
        {
            temp_postfix[j++] = next_char;
        }
        else if (next_char == '(')
        {
            push(next_char);
        }
        else if (next_char == ')')
        {
            while (top != -1 && peek() != '(')
            {
                temp_postfix[j++] = pop();
            }
            if (top == -1)
            {
                printf("Error: Unmatched closing parenthesis.\n");
                return;
            }
            pop();
        }
        else if (is_operator(next_char))
        {
            while (top != -1 && precedence(peek()) > precedence(next_char))
            {
                if (peek() == '(') break;
                temp_postfix[j++] = pop();
            }
            push(next_char);
        }
    }
    while (top != -1)
    {
        if (peek() == '(')
        {
             printf("Error: Unmatched opening parenthesis.\n");
             return;
        }
        temp_postfix[j++] = pop();
    }
    temp_postfix[j] = '\0';
    strcpy(prefix, temp_postfix);
    reverse_string(prefix);
}
int main()
{
    char infix_exp[MAX_SIZE] = "A * B + C";
    char prefix_exp[MAX_SIZE];
    printf("Infix Expression: %s\n", infix_exp);
    infix_to_prefix(infix_exp, prefix_exp);
    if (strlen(prefix_exp) > 0)
    {
        printf("Prefix Expression: %s\n", prefix_exp);
    }
    return 0;
}
