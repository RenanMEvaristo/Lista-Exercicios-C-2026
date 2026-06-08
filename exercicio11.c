#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Desenvolva um programa denominado PILHA1 em linguagem C que
implemente as operações de uma stack (pop, push e imprimir) cujo nó deverá
conter nome[30] e idade. O usuário deverá ter a opção de empilhar,
desempilhar, mostrar stack e sair.*/

typedef struct apelido_no
{

    int age;
    char name[30];
    struct apelido_no *next;

} no;

typedef struct
{

    no *top;

} stack;

void stack_ini(stack *stck)
{

    stck->top = NULL;
}

void clear_stack(stack *stack)
{

    no *temp;
    while (stack->top != NULL)
    {

        temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
}

void print_stack(stack *stck)
{

    no *temp = stck->top;
    printf("Imprimindo pilha\n\n");
    while (temp != NULL)
    {

        printf("Idade: %d | Nome: %s\n", temp->age, temp->name);
        temp = temp->next;
    }
    printf("Digite enteder para continuar!");
    getchar();
    getchar();
}

void push(stack *stack, char *name, int age)
{

    no *new = malloc(sizeof(no));
    if (new == NULL)
    {
        printf("erro ao alocar memoria");
        exit(1);
    }

    new->age = age;
    strcpy(new->name, name);
    new->next = stack->top;
    stack->top = new;
    printf("\n Stacking -> Name: %s | Age: %d", new->name, new->age);
}

void add_data(stack *stack)
{

    int i = 0;
    int age = 0;
    char name[30];

    printf("Digite o nome da pessoa: \n");
    scanf(" %29[^\n]", name);
    printf("Digite a idade da pessoa: \n");
    scanf("%d", &age);
    push(stack, name, age);
}

void pop(stack *stack)
{

    no *temp;

    if (stack->top == NULL)
    {
        printf("A piilha está vazia!");
        return;
    }

    temp = stack->top;
    if (stack->top != NULL)
    {
        printf("Desempilhando -> Nome: %s | Idade: %d\n", stack->top->name, stack->top->age);
        stack->top = stack->top->next;
        free(temp);
    }
}

int main()
{

    stack my_stack;
    int option = 0;
    stack_ini(&my_stack);

    // testes
    push(&my_stack, "Juvenal", 30);
    push(&my_stack, "Juvencio", 25);
    push(&my_stack, "Jurandir", 50);

    do
    {

        printf("\n---MENU---\n");
        printf("\n\n1 - Empilhar\n2 - Desempilhar\n3 - Imprimir\n4 - Sair");
        printf("\nOpcao: ");
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            add_data(&my_stack);
            break;

        case 2:
            pop(&my_stack);
            break;

        case 3:
            print_stack(&my_stack);
            break;

        case 4:
            printf("Saindo do sistema!");
            clear_stack(&my_stack);
            break;
        default:
            printf("Opcao nao existe!!");
            break;
        }
    } while (option != 4);
}