#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    char letter;
    struct node *next;
} node;

typedef struct
{
    node *top;
} stack;

void init_stack(stack *stack)
{
    stack->top = NULL;
}

void push(stack *stack, char l)
{
    node *new_node = malloc(sizeof(node));
    if (new_node == NULL)
    {
        printf("Error: Memory alocation");
        exit(1);
    }
    new_node->letter = l;
    new_node->next = stack->top;
    stack->top = new_node;
}

char pop(stack *stack)
{
    if (stack->top == NULL)
    {
        return;
    }
    node *temp = stack->top;
    char l = temp->letter;
    stack->top = stack->top->next;
    free(temp);
    return l;
}

int is_palindrome(char *word)
{
    stack stack;
    init_stack(&stack);
    int len = strlen(word);

    for (int i = 0; i < len; i++)
    {
        push(&stack, word[i]);
    }

    for (int i = 0; i < len; i++)
    {
        if (word[i] != pop(&stack))
        {
            while (stack.top != NULL)
                pop(&stack);
            return 0;
        }
    }
    return 1;
}

int main()
{
    char word[100];
    printf("Enter a word: ");
    scanf("%s", word);

    if (is_palindrome(word))
    {
        printf("The word is a palindrome.\n");
    }
    else
    {
        printf("The word is not a palindrome.\n");
    }

    return 0;
}