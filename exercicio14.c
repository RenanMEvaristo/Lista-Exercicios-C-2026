/*14. Com base no exercício 12 (PILHA ORIGINAL), construa uma função que
retorne a quantidade de elementos maiores que 50 na pilha.*/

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

void stack_ini(stack *stack)
{

    stack->top = NULL;
}

void stack_push(stack *stack, int value)
{

    node *new = malloc(sizeof(node));
    if (new == NULL)
    {

        printf("Error: memory alocation");
        exit(1);
    }

    new->number = value;
    new->next = stack->top;
    stack->top = new;
    printf("\nStacking Number: %d", new->number);
}

void add_data(stack *stack)
{

    int random = 0;
    int i = 0;

    while (i < 15)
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

void stack_pop(stack *stack)
{

    if (stack->top == NULL)
    {

        printf("\nError: empty stack!");
        return;
    }

    node *temp = stack->top;

    stack->top = stack->top->next;
    free(temp);
}

void stack_redistribute_odd_even(stack *stack_original, stack *stack_odd, stack *stack_even)
{

    int value;
    while (stack_original->top != NULL)
    {

        value = stack_original->top->number;

        if (value % 2 == 0)
        {

            stack_push(stack_even, value);
        }
        else
        {

            stack_push(stack_odd, value);
        }

        stack_pop(stack_original);
    }
}

void stack_print(stack *stck)
{

    node *temp = stck->top;
    while (temp != NULL)
    {

        printf("%d\n", temp->number);
        temp = temp->next;
    }

    printf("Press any key to continue");
    getchar();
    getchar();
}

void stack_clear(stack *stck)
{

    while (stck->top != NULL)
    {

        stack_pop(stck);
    }
}

void upper_50(stack *stack)
{

    node *temp = stack->top;
    int cont = 0;
    while (temp != NULL)
    {

        if (temp->number >= 50)
        {

            printf("%d\n", temp->number);
            cont++;
        }

        temp = temp->next;
    }
    printf("%d elements\n", cont);
}

int main()
{

    srand(time(NULL));

    stack my_stack;
    stack my_stack_odd;
    stack my_stack_even;

    stack_ini(&my_stack);
    stack_ini(&my_stack_even);
    stack_ini(&my_stack_odd);

    add_data(&my_stack);

    printf("\nOriginal stack\n");
    stack_print(&my_stack);
    printf("\n Numbers >= 50\n");
    upper_50(&my_stack);
    printf("--------------------\n\n");

    printf("\n\nRedistribute\n");
    stack_redistribute_odd_even(&my_stack, &my_stack_odd, &my_stack_even);
    printf("Even numbers\n");
    stack_print(&my_stack_even);
    printf("\nOdd numbers\n");
    stack_print(&my_stack_odd);

    stack_clear(&my_stack);
    stack_clear(&my_stack_even);
    stack_clear(&my_stack_odd);
}
