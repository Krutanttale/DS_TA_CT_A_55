#include <stdio.h>
#include <string.h>
#define MAX_SIZE 100
int opd_stack[MAX_SIZE];
int opd_top = -1;
void opd_push(int item)
{
    if (opd_top >= MAX_SIZE - 1)
    {
        printf("Operand Stack Overflow\n");
        exit(1);
    }
    opd_stack[++opd_top] = item;
}
int opd_pop()
{
    if (opd_top < 0)
    {
        printf("Operand Stack Underflow\n");
        exit(1);
    }
    return opd_stack[opd_top--];
}
char opr_stack[MAX_SIZE];
int opr_top = -1;
void opr_push(char item)
{
    if (opr_top >= MAX_SIZE - 1)
    {
        printf("Operator Stack Overflow\n");
        exit(1);
    }
    opr_stack[++opr_top] = item;
}
char opr_pop()
{
    if (opr_top < 0)
    {
        printf("Operator Stack Underflow\n");
        exit(1);
    }
    return opr_stack[opr_top--];
}
char opr_peek()
{
    if (opr_top < 0)
    {
        return '\0';
    }
    return opr_stack[opr_top];
}
int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}
int apply_op(int a, int b, char op)
{
    switch(op)
    {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) {
                printf("Error: Division by zero.\n");
                exit(1);
            }
            return a / b;
    }
    return 0;
}
void evaluate_op()
{
    char op = opr_pop();
    int op2 = opd_pop();
    int op1 = opd_pop();
    opd_push(apply_op(op1, op2, op));
}
int evaluate_expression(char* expression)
{
    int i;
    for (i = 0; i < strlen(expression); i++)
    {
        char current_char = expression[i];
        if (current_char == ' ')
        {
            continue;
        }
        if (isdigit(current_char))
        {
            opd_push(current_char - '0');
        }
        else if (current_char == '(')
        {
            opr_push(current_char);
        }
        else if (current_char == ')')
        {
            while (opr_top != -1 && opr_peek() != '(')
            {
                evaluate_op();
            }
            if (opr_top != -1)
            {
                opr_pop();
            }
        }
        else if (precedence(current_char) > 0)
        {
            while (opr_top != -1 && precedence(opr_peek()) >= precedence(current_char))
            {
                if (opr_peek() == '(') break;
                evaluate_op();
            }
            opr_push(current_char);
        }
    }
    while (opr_top != -1)
    {
        evaluate_op();
    }
    return opd_pop();
}
int main()
{
    char expression[] = "3 + 5 * (9 - 4) / 5";
    int result;
    printf("Expression: %s\n", expression);
    result = evaluate_expression(expression);
    printf("Result: %d\n", result);
    opd_top = -1;
    opr_top = -1;
    char expression2[] = "8 * (3 + 1)";
    printf("\nExpression: %s\n", expression2);
    result = evaluate_expression(expression2);
    printf("Result: %d\n", result);
    return 0;
}
