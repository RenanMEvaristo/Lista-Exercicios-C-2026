/*16. Construa um programa em linguagem C que implemente uma PILHA através
de 10 elementos (entre 10 e 100) gerados randomicamente (não repetidos).
Posteriormente, apresente o conteúdo da pilha.*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct alias_node
{
    int number;
    struct alias_node *next;
} node;

typedef struct
{

    node *top;

} stack;

void stack_push(stack *stack, int number)
{

    node *new = malloc(sizeof(node));

    if (new == NULL)
    {

        printf("Error: memory allocation");
        exit(1);
    }

    new->number = number;
    new->next = stack->top;
    stack->top = new;
    printf("Stacking -> Number: %d\n", new->number);
}

void add_data(stack *stack)
{

    int i = 0;
    while (i < 10)
    {

        int random = (rand() % 90) + 10;
        int repeated = 0;

        node *aux = stack->top;
        while (aux != NULL)
        {

            if (aux->number == random)
            {
                repeated = 1;
                break;
            }

            aux = aux->next;
        }

        if (repeated == 0)
        {

            stack_push(stack, random);
            i++;
        }
    }
}

void stack_ini(stack *stack)
{

    stack->top = NULL;
}

void stack_print(stack *stack)
{

    node *temp = stack->top;

    while (temp != NULL)
    {

        printf("%d\n", temp->number);
        temp = temp->next;
    }
}

int main()
{

    stack my_stack;
    stack_ini(&my_stack);

    add_data(&my_stack);
    stack_print(&my_stack);
}