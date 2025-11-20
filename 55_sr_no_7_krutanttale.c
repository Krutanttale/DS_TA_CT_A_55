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
    if (top < 0) {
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
void infix_to_postfix(char* infix, char* postfix)
{
    int i, j;
    char next_char;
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
            postfix[j++] = next_char;
        }
        else if (next_char == '(')
        {
            push(next_char);
        }
        else if (next_char == ')')
        {
            while (top != -1 && peek() != '(')
            {
                postfix[j++] = pop();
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
            while (top != -1 && precedence(peek()) >= precedence(next_char))
            {
                if (peek() == '(') break;
                postfix[j++] = pop();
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
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
}
int main()
{
    char infix_exp[MAX_SIZE] = "A + B * (C - D) / E";
    char postfix_exp[MAX_SIZE];
    printf("Infix Expression: %s\n", infix_exp);
    infix_to_postfix(infix_exp, postfix_exp);
    if (strlen(postfix_exp) > 0)
    {
        printf("Postfix Expression: %s\n", postfix_exp);
    }
    return 0;
}
