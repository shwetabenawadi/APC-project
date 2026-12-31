
#include "apc.h"

FDLL *head1 = NULL;
FDLL *tail1 = NULL;
FDLL *head2 = NULL;
FDLL *tail2 = NULL;
FDLL *headR = NULL;
FDLL *tailR = NULL;

int insert_number(char *num, FDLL **head, FDLL **tail, int start)
{
    for (int i = strlen(num) - 1; i >= start; i--)
    {
        if (insert_value(head, tail, num[i] - '0') == FAILURE)
        {
            printf("Memory allocation failed\n");
            free_list(head, tail);
            return FAILURE;
        }
    }

    /* Remove leading zeros */
    while (*head != NULL && (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        FDLL *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    return SUCCESS;
}

int insert_value(FDLL **head, FDLL **tail, int data)
{
    FDLL *new = malloc(sizeof(FDLL));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;

    if (*head == NULL)
    {
        new->next = NULL;
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    new->next = *head;
    (*head)->prev = new;
    *head = new;

    return SUCCESS;
}

void print_list(FDLL *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}

void free_list(FDLL **head, FDLL **tail)
{
    FDLL *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
}
