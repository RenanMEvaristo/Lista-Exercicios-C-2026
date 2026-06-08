#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*transforme a pilha em fila*/

typedef struct apelido_no
{

    int dado;
    struct apelido_no *next;

} no;

void enqueue(int item, no **topo_ref, no **fim_ref)
{

    no *novo = malloc(sizeof(no));
    if (novo == NULL)
    {
        printf("Erro ao alocar memória");
        exit(1);
    }
    novo->dado = item;
    novo->next = NULL;

    if (*topo_ref == NULL)
    {

        *topo_ref = novo;
    }
    else
    {

        (*fim_ref)->next = novo;
    }
    *fim_ref = novo;
    printf("\nValor %d Enfileirando\n", novo->dado);
}

int add_data()
{

    int value;
    printf("Digite o valor a ser adicionado: ");
    scanf("%d", &value);
    return value;
}

void add_random_numbers(no **queue_ini, no **queue_end)
{

    int random, i;
    for (i = 0; i < 20; i++)
    {
        random = (rand() % 115) + 10;
        // printf("%d\n", random);
        enqueue(random, queue_ini, queue_end);
    }
}

void print_queue(no *queue_ini)
{

    printf("Imprimindo Queue\n\n");
    while (queue_ini != NULL)
    {

        printf("%d\n", queue_ini->dado);
        queue_ini = queue_ini->next;
    }
    printf("Digite enter para continuar:");
    getchar();
    getchar();
}

void dequeue(no **queue_ini, no **queue_end)
{

    printf("Desfilando \n\n");
    if ((*queue_ini) == NULL)
    {
        printf("A fila está vazia\n\n");
    }
    else
    {

        no *temp = *queue_ini;
        (*queue_ini) = (*queue_ini)->next;
        if (*queue_ini == NULL)
        {
            *queue_end = NULL;
        }

        printf("\n%d desenfileirado!\n", temp->dado);
        free(temp);
    }
}

void remove_odd_numbers(no **queue1_ini, no **queue1_end, no **queue_even_ini, no **queue_even_end)
{

    no *temp = *queue1_ini;

    while (temp != NULL)
    {

        if (temp->dado % 2 == 0)
        {

            enqueue(temp->dado, queue_even_ini, queue_even_end);
            temp = temp->next;
        }
        else
        {

            temp = temp->next;
        }
    }
}

void clear_queue(no **ini, no **end)
{

    while (*ini != NULL)
    {

        dequeue(ini, end);
    }
}

int main()
{

    srand(time(NULL));

    no *queue1_topo = NULL;
    no *queue1_end = NULL;
    no *queue_even = NULL;
    no *queue_even_end = NULL;
    int n, opcao;

    do
    {

        system("cls");
        printf("\n\nMenu\n1. Empilhar \n2. Desempilhar\n3. Imprimir\n4. Empilhar 20 valores aleatórios\n5. Remover Impares\n6. Esvaziar fila\n7. Sair");
        printf("\nEscolha uma opcao(0-7): ");
        scanf("%d", &opcao);

        switch (opcao)
        {

        case 1:
            n = add_data();
            enqueue(n, &queue1_topo, &queue1_end);
            break;
        case 2:
            dequeue(&queue1_topo, &queue1_end);
            break;
        case 3:
            print_queue(queue1_topo);
            printf("Queue pares\n");
            print_queue(queue_even);
            break;

        case 4:
            // empilhar 20 numeros aleatório
            add_random_numbers(&queue1_topo, &queue1_end);
            break;
        case 5:
            remove_odd_numbers(&queue1_topo, &queue1_end, &queue_even, &queue_even_end);
            break;
        case 6:
        }
    } while (opcao != 7);
    clear_queue(&queue1_topo, &queue1_end);
    clear_queue(&queue_even, &queue_even_end);
    system("pause");
    return 0;
}
