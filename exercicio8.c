#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*Desenvolva um programa em C que simule uma PILHA com 20 valores
aleatorios entre 10 e 125. Posteriormente, remova todos os elementos
ímpares da pilha e apresente a pilha final ao usuário. Não esqueça de liberar
a pilha toda ao encerrar o programa*/

typedef struct apelido_no
{

    int dado;
    struct apelido_no *next;

} no;

void enqueue(int item, no **topo_ref)
{

    no *novo = malloc(sizeof(no));
    if (novo == NULL)
    {
        printf("Erro ao alocar memória");
        exit(1);
    }

    novo->dado = item;
    novo->next = *topo_ref;
    *topo_ref = novo;
    printf("\nValor %d empilhado\n", novo->dado);
}

int add_data()
{

    int value;
    printf("Digite o valor a ser adicionado: ");
    scanf("%d", &value);
    return value;
}

void add_random_numbers(no **stack)
{

    int random, i;
    for (i = 0; i < 20; i++)
    {
        random = (rand() % 115) + 10;
        enqueue(random, stack);
    }
}

void pop(no **topo_ref)
{
    if (*topo_ref == NULL)
    {
        printf("\n[ERRO] A pilha ja esta vazia!\n");
        return;
    }

    no *temp = *topo_ref;

    *topo_ref = (*topo_ref)->next;

    free(temp);
}

void print_stack(no *stack)
{

    printf("Imprimindo pilha\n\n");
    while (stack != NULL)
    {

        printf("%d\n", stack->dado);
        stack = stack->next;
    }
    printf("Digite enter para continuar:");
    getchar();
    getchar();
}

void clear_stack(no **stack)
{

    no *temp;
    while (*stack != NULL)
    {
        temp = *stack;
        *stack = (*stack)->next;
        free(temp);
    }
}

void remove_odd_numbers(no **stack, no **stack_even)
{

    no *temp = *stack;

    while (temp != NULL)
    {

        if (temp->dado % 2 == 0)
        {

            enqueue(temp->dado, stack_even);
        }
        else
        {
        }

        temp = temp->next;
    }
}

int main()
{

    srand(time(NULL));

    no *stack1_topo = NULL;
    no *stack_even = NULL;
    int n, opcao;

    do
    {

        system("cls");
        printf("\n\nMenu\n1. Empilhar \n2. Desempilhar\n3. Imprimir\n4. Empilhar 20 valores aleatórios\n5. Remover Impares\n6. Esvaziar Pilha\n7. Sair");
        printf("\nEscolha uma opcao(0-7): ");
        scanf("%d", &opcao);

        switch (opcao)
        {

        case 1:
            n = add_data();
            enqueue(n, &stack1_topo);
            break;
        case 2:
            pop(&stack1_topo);
            system("pause");
            break;
            break;
        case 3:
            print_stack(stack1_topo);
            printf("Stack pares\n");
            print_stack(stack_even);
            break;

        case 4:
            // empilhar 20 numeros aleatório
            add_random_numbers(&stack1_topo);
            break;
        case 5:
            remove_odd_numbers(&stack1_topo, &stack_even);
            break;
        case 6:
        }
    } while (opcao != 7);
    clear_stack(stack1_topo);
    clear_stack(stack_even);
    system("pause");
    return 0;
}
