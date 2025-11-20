#include <stdio.h>
#include <string.h>
struct Node
{
    char data;
    struct Node* next;
};
struct Node* top = NULL;
void push(char data)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Stack Overflow\n");
        return;
    }
    newNode->data = data;
    newNode->next = top;
    top = newNode;
}
char pop()
{
    if (top == NULL)
    {
        return '\0';
    }
    struct Node* temp = top;
    char popped_data = temp->data;
    top = top->next;
    free(temp);
    return popped_data;
}
int is_matching(char char1, char char2)
{
    if (char1 == '(' && char2 == ')')
        return 1;
    else if (char1 == '[' && char2 == ']')
        return 1;
    else if (char1 == '{' && char2 == '}')
        return 1;
    else
        return 0;
}
int check_parenthesis_matching(char* exp)
{
    int i = 0;
    char popped_char;
    while (exp[i] != '\0')
    {
        if (exp[i] == '(' || exp[i] == '[' || exp[i] == '{')
        {
            push(exp[i]);
        }
    else if (exp[i] == ')' || exp[i] == ']' || exp[i] == '}')
        {
            if (top == NULL)
            {
                return 0;
            }
            popped_char = pop();
            if (!is_matching(popped_char, exp[i]))
            {
                return 0;
            }
        }
        i++;
    }
    if (top == NULL)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
int main()
{
    char exp1[] = "{[()]()}";
    char exp2[] = "{[(])}";
    char exp3[] = "(((";
    printf("Expression: %s\n", exp1);
    if (check_parenthesis_matching(exp1))
    {
        printf("Result: Matched (Balanced)\n");
    }
    else
    {
        printf("Result: Not Matched (Unbalanced)\n");
    }
    top = NULL;
    printf("\nExpression: %s\n", exp2);
    if (check_parenthesis_matching(exp2))
    {
        printf("Result: Matched (Balanced)\n");
    }
    else
    {
        printf("Result: Not Matched (Unbalanced)\n");
    }
    top = NULL;
    printf("\nExpression: %s\n", exp3);
    if (check_parenthesis_matching(exp3))
    {
        printf("Result: Matched (Balanced)\n");
    }
    else
    {
        printf("Result: Not Matched (Unbalanced)\n");
    }
    return 0;
}
