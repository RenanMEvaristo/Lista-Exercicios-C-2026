/*
15. Utilizando linguagem C, construa um programa que possua um menu (inserir,
remover, imprimir e sair) e contemple uma FILA contendo nome e idade. O
nome não poderá ter tamanho fixo, ou seja, deverá ser alocado
dinamicamente
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct alias_node
{

    char *name;
    int age;
    struct alias_node *next;

} node;

typedef struct
{

    node *ini;
    node *end;

} queue;

void queue_push(queue *queue, int age, char *name)
{

    node *new = malloc(sizeof(node));

    if (new == NULL)
    {

        printf("Error: memory allocation");
        exit(1);
    }

    new->age = age;
    new->name = name;
    new->next = NULL;

    if (queue->ini == NULL)
    {

        queue->ini = new;
        queue->end = new;
    }
    else
    {

        queue->end->next = new;
        queue->end = new;
    }
}

void add_data(queue *queue)
{

    char buffer[100];
    char *final_name;

    printf("Name: ");
    scanf(" %99[^\n]", buffer);
    final_name = malloc((strlen(buffer) + 1) * sizeof(char));
    printf("\nAge: ");
    int age = 0;
    scanf("%d", &age);

    if (final_name != NULL)
    {

        strcpy(final_name, buffer);
        queue_push(queue, age, final_name);
    }
    else
    {
        printf("Error: memoroly allocation!\n");
        exit(1);
    }
}

void dequeue(queue *queue)
{

    if (queue->ini == NULL)
    {
        printf("Empty queue!");
        return;
    }

    node *temp = queue->ini;
    queue->ini = queue->ini->next;

    if (queue->ini == NULL)
    {

        queue->end = NULL;
    }
    printf("Deleted | Name: %s | Age: %d\n", temp->name, temp->age);
    free(temp->name);
    free(temp);
}

void print_queue(queue *queue)
{

    node *temp = queue->ini;

    if (temp == NULL)
    {
        printf("Empty queue!");
        return;
    }

    while (temp != NULL)
    {
        printf("Name: %s| Age: %d\n", temp->name, temp->age);
        temp = temp->next;
    }
}

void queue_clear(queue *queue)
{

    while (queue->ini != NULL)
    {

        dequeue(queue);
    }
}

void ini_queue(queue *queue)
{

    queue->ini = NULL;
    queue->end = NULL;
}

int main()
{

    int option;

    queue my_queue;
    ini_queue(&my_queue);

    do
    {
        printf("---MENU---\n");
        printf("1 - Insert\n2 - Remove\n3 - Print\n4 - Exit\n");
        printf("Option: ");
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            add_data(&my_queue);
            break;
        case 2:
            dequeue(&my_queue);
            break;
        case 3:
            print_queue(&my_queue);
            break;
        default:
            printf("Ending System!");
            queue_clear(&my_queue);
            break;
        }
    } while (option != 4);
    return 0;
}