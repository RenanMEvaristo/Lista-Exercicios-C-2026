/*18. Construa uma FILA contendo 20 valores aleatórios entre 1 e 100.
Posteriormente:
• remova os valores múltiplos de 5;
• apresente a fila final.*/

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
    node *ini;
    node *end;

} queue;

void queue_ini(queue *queue)
{

    queue->ini = NULL;
    queue->end = NULL;
}

void queue_push(queue *queue, int number)
{

    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        printf("Error: memory allocation");
        exit(1);
    }

    new->number = number;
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

    int i, random;

    for (i = 0; i < 20; i++)
    {

        random = (rand() % 100) + 1;
        queue_push(queue, random);
    }
}

void queue_print(queue *queue)
{

    node *temp = queue->ini;

    while (temp != NULL)
    {

        printf("%d\n", temp->number);
        temp = temp->next;
    }
}

void dequeue(queue *queue)
{

    if (queue->ini == NULL)
    {

        printf("Empty queue");
        return;
    }

    node *temp = queue->ini;
    queue->ini = queue->ini->next;

    if (queue->ini == NULL)
    {

        queue->end = NULL;
    }

    // printf("Deleted Number -> %d\n", temp->number);
    free(temp);
}

void queue_remove_mult_5(queue *queue1, queue *queue2)
{

    node *aux = queue1->ini;

    if (aux == NULL)
    {
        printf("Empty queue!");
        return;
    }

    while (queue1->ini != NULL)
    {
        int number = 0;
        number = queue1->ini->number;

        if (number % 5 != 0)
        {

            queue_push(queue2, number);
        }

        dequeue(queue1);
    }
}

int main()
{

    srand(time(NULL));

    queue my_queue;
    queue my_new_queue;

    queue_ini(&my_queue);
    queue_ini(&my_new_queue);

    add_data(&my_queue);
    printf("1st Queue\n");
    queue_print(&my_queue);
    printf("Remove mult 5\n");
    queue_remove_mult_5(&my_queue, &my_new_queue);
    printf("New Queue:\n");
    queue_print(&my_new_queue);
}