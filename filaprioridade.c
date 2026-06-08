#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct no
{
    int idade;
    struct no *proximo;
} No;

typedef struct
{
    No *frente;
    No *fim;
} Fila;

void inicializar(Fila *f)
{
    f->frente = NULL;
    f->fim = NULL;
}

void enqueue_prioridade(Fila *f, int idade, int num_fila)
{
    No *novo = malloc(sizeof(No));
    if (novo == NULL)
        return;
    novo->idade = idade;
    novo->proximo = NULL;

    if (f->frente == NULL || idade > f->frente->idade)
    {
        novo->proximo = f->frente;
        f->frente = novo;
        if (f->fim == NULL)
            f->fim = novo;
    }
    else
    {

        No *aux = f->frente;
        while (aux->proximo != NULL && aux->proximo->idade >= idade)
        {
            aux = aux->proximo;
        }
        novo->proximo = aux->proximo;
        aux->proximo = novo;

        if (novo->proximo == NULL)
        {
            f->fim = novo;
        }
    }
    printf("\nPessoa de %d anos ingressada na Fila %d.", idade, num_fila);
}

int dequeue(Fila *f)
{
    if (f->frente == NULL)
        return -1;
    No *temp = f->frente;
    int idade = temp->idade;
    f->frente = f->frente->proximo;
    if (f->frente == NULL)
        f->fim = NULL;
    free(temp);
    return idade;
}

void separar_filas(Fila *f1, Fila *f2)
{
    int contador = 0;

    while (f1->frente != NULL && f1->frente->idade >= 60)
    {
        int idade_extraida = dequeue(f1);
        enqueue_prioridade(f2, idade_extraida, 2);
        contador++;
    }
    if (contador > 0)
        printf("\n\nSucesso: %d pessoas movidas para a Fila de Prioridade.", contador);
    else
        printf("\nNenhuma pessoa com 60+ anos encontrada na Fila 1.");
}

void imprimir(Fila f, char *nome)
{
    printf("\n%s: ", nome);
    No *aux = f.frente;
    if (aux == NULL)
    {
        printf("VAZIA");
    }
    else
    {
        while (aux != NULL)
        {
            printf("[%d] ", aux->idade);
            aux = aux->proximo;
        }
    }
    printf("\n");
}

int main()
{
    Fila geral, fila_prioridade;
    inicializar(&geral);
    inicializar(&fila_prioridade);

    int opcao, idade_input, result;

    // testes, preguiça de ficar digitando
    // enqueue_prioridade(&geral, 40, 1);
    // enqueue_prioridade(&geral, 61, 1);
    // enqueue_prioridade(&geral, 19, 1);
    // enqueue_prioridade(&geral, 60, 1);
    // enqueue_prioridade(&geral, 73, 1);
    // enqueue_prioridade(&geral, 27, 1);
    // enqueue_prioridade(&geral, 69, 1);

    do
    {

        system("clear");

        printf("\n=========== FILA DE PRIORIDADE ===========");
        printf("\n1. Enfileirar Fila 1 (Geral - com prioridade interna)");
        printf("\n2. Desenfileirar Fila 1 (Geral)");
        printf("\n3. Desenfileirar Fila 2 (Prioridade)");
        printf("\n4. Separar Filas (Mover 60+ da Fila 1 para Fila 2)");
        printf("\n5. Imprimir Fila 1 (Geral)");
        printf("\n6. Imprimir Fila 2 (Prioridade)");
        printf("\n7. Sair");
        printf("\n==========================================");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            printf("\nDigite a idade da pessoa: ");
            scanf("%d", &idade_input);
            enqueue_prioridade(&geral, idade_input, 1);
            break;

        case 2:
            result = dequeue(&geral);
            if (result != -1)
                printf("\nPessoa de %d anos saiu da Fila 1.", result);
            else
                printf("\nFila 1 ja esta vazia.");
            break;

        case 3:
            result = dequeue(&fila_prioridade);
            if (result != -1)
                printf("\nPessoa de %d anos saiu da Fila 2 (Prioridade).", result);
            else
                printf("\nFila de Prioridade ja esta vazia.");
            break;

        case 4:
            separar_filas(&geral, &fila_prioridade);
            break;

        case 5:
            imprimir(geral, "Pessoas Fila 1 (GERAL)");
            break;

        case 6:
            imprimir(fila_prioridade, "Pessas Fila 2 (PRIORIDADE)");
            break;

        case 7:
            printf("\nEncerrando programa...");
            break;

        default:
            printf("\nOpcao invalida!");
        }
        if (opcao != 7)
        {
            printf("\n\nPressione ENTER para voltar ao menu...");
            getchar();
            getchar();
        }

    } while (opcao != 7);

    return 0;
}