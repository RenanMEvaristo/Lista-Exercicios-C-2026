#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct alias_node
{
    char symbol;
    struct alias_node *next;
} node;

typedef struct
{
    node *top;
} stack;

void init_stack(stack *stack)
{
    stack->top = NULL;
}

void push(stack *stack, char c)
{
    node *new_node = malloc(sizeof(node));
    if (!new_node)
        exit(1);
    new_node->symbol = c;
    new_node->next = stack->top;
    stack->top = new_node;
}

char pop(stack *stack)
{
    if (stack->top == NULL)
    {
        return '\0';
    }
    node *temp = stack->top;
    char c = temp->symbol;
    stack->top = stack->top->next;
    free(temp);
    return c;
}

int is_balanced(char *exp)
{
    stack stack;
    init_stack(&stack);

    for (int i = 0; exp[i] != '\0'; i++)
    {

        if (exp[i] == '(' || exp[i] == '[' || exp[i] == '{')
        {
            push(&stack, exp[i]);
        }

        else if (exp[i] == ')' || exp[i] == ']' || exp[i] == '}')
        {
            char last = pop(&stack);
            if (last == '\0')
                return 0;

            if (exp[i] == ')' && last != '(')
                return 0;
            if (exp[i] == ']' && last != '[')
                return 0;
            if (exp[i] == '}' && last != '{')
                return 0;
        }
    }

    int result;
    if (stack.top == NULL)
    {
        result = 1;
    }
    else
    {
        result = 0;
    }
    while (stack.top != NULL)
    {
        pop(&stack);
    }
    return result;
}

int main()
{
    char expression[100];
    printf("Enter math expression: ");
    scanf("%[^\n]", expression);

    if (is_balanced(expression) == 1)
    {
        printf("The expression is balanced.\n");
    }
    else
    {
        printf("The expression is NOT balanced.\n");
    }

    return 0;
}