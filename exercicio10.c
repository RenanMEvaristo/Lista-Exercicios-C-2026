/*10.Construma um progama em linguagem C que implemente uma FILA
contendo o nome e idade de 10 pessoas fornecidas pelo usuário.
Posteriormente, monte mais duas filas (FILA2 e FILA3) onde a primeira
deverá conter as pessoas até 30 anos e a segunda acima de 30. Apresente
as duas novas filas ao usuário e posteriormente encerre o programa,
liberando a memória das três filas. Obs. A fila inicial deverá ser esvaziada ao
final do processo.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct apelido_no
{

    int idade;
    char nome[20];
    struct apelido_no *next;

} no;

typedef struct
{

    no *frente;
    no *fim;

} fila;

void inicializar_fila(fila *fila)
{

    fila->frente = NULL;
    fila->fim = NULL;
}

void enqueue(fila *fila, int idade, char *nome)
{

    no *novo = malloc(sizeof(no));
    if (novo == NULL)
    {
        printf("Erro ao alocar memoria");
        exit(1);
    }
    novo->idade = idade;
    strcpy(novo->nome, nome);
    novo->next = NULL;

    if (fila->frente == NULL)
    {

        fila->frente = novo;
        fila->fim = novo;
    }
    else
    {

        fila->fim->next = novo;
        fila->fim = novo;
    }
}

void preencher_fila1(fila *fila)
{

    int i = 0;
    int idade = 0;
    char nome[20];

    for (i = 0; i < 10; i++)
    {

        printf("Digite o nome da pessoa: \n");
        scanf(" %19[^\n]", nome);
        printf("Digite a idade da pessoa: \n");
        scanf("%d", &idade);
        enqueue(fila, idade, nome);
    }
}

void dequeue(fila *fila)
{

    if (fila->frente == NULL)
    {
        printf("A fila está vazia!");
        return;
    }

    no *temp = fila->frente;

    fila->frente = fila->frente->next;
    if (fila->frente == NULL)
    {

        fila->fim = NULL;
    }
    printf("Removendo: %s\n", temp->nome);
    free(temp);
}

void dividir_filas(fila *fila1, fila *fila2, fila *fila3)
{

    while (fila1->frente != NULL)
    {

        int idade_atual = fila1->frente->idade;
        char nome_atual[20];
        strcpy(nome_atual, fila1->frente->nome);

        if (idade_atual <= 30)
        {

            enqueue(fila2, idade_atual, nome_atual);
        }
        else
        {

            enqueue(fila3, idade_atual, nome_atual);
        }

        dequeue(fila1);
    }
}

void imprimir_fila(fila *fila)
{

    no *temp = fila->frente;

    while (temp != NULL)
    {

        printf("Nome: %s\n", temp->nome);
        printf("Idade: %d\n", temp->idade);
        temp = temp->next;
    }
}

int main()
{

    fila fila1, fila2, fila3;
    inicializar_fila(&fila1);
    inicializar_fila(&fila2);
    inicializar_fila(&fila3);

    /*testes*/
    enqueue(&fila1, 45, "Juvenal");
    enqueue(&fila1, 18, "Juvencio");
    enqueue(&fila1, 60, "Jair");
    enqueue(&fila1, 22, "Jurandir");
    enqueue(&fila1, 65, "Joaquim");
    enqueue(&fila1, 30, "Josefa");
    enqueue(&fila1, 72, "Judas");
    enqueue(&fila1, 19, "Julia");
    enqueue(&fila1, 58, "Jorge");
    enqueue(&fila1, 80, "Jeremias");

    int opcao = 0;

    do
    {

        printf("----Listas----\n");
        printf("1 - Enfileirar\n");
        printf("2 - Separar listas por idade\n");
        printf("3 - Imprimir lista principal\n");
        printf("4 - Imprimir fila 2 e 3\n");
        printf("5 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:

            break;
        case 2:
            printf("Dividindo as filas por idade\n\n");
            dividir_filas(&fila1, &fila2, &fila3);
            break;
        case 3:
            imprimir_fila(&fila1);
            break;
        case 4:
            printf("Imprimindo lista 2:\n");
            imprimir_fila(&fila2);
            printf("\n\n");
            printf("Imprimindo lista 3\n");
            imprimir_fila(&fila3);

            break;

        case 5:
            printf("Saindo do sistema!");
            while (fila2.frente != NULL)
            {
                dequeue(&fila2);
            }
            while (fila3.frente != NULL)
            {
                dequeue(&fila3);
            }
            exit(0);
        default:
            printf("Opcao nao existe!");
            break;
        }

    } while (opcao != 5);
}