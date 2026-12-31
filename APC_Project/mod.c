
#include "apc.h"

/* Insert digit at last */
static int insert_last(FDLL **head, FDLL **tail, int data)
{
    FDLL *new = malloc(sizeof(FDLL));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*head == NULL)
        *head = new;
    else
        (*tail)->next = new;

    *tail = new;

    return SUCCESS;
}

int modulus(FDLL **head1, FDLL **tail1,
            FDLL **head2, FDLL **tail2,
            FDLL **headR, FDLL **tailR)
{
    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    /* Check division by zero */
    FDLL *temp = *head2;

    while (temp != NULL && temp->data == 0)
        temp = temp->next;

    if (temp == NULL)
        return FAILURE;

    FDLL *r1 = NULL, *r1_tail = NULL;
    FDLL *sub = NULL, *sub_tail = NULL;

    free_list(headR, tailR);

    temp = *head1;

    while (temp != NULL)
    {
        /* Pull down next digit */
        if (insert_last(&r1, &r1_tail, temp->data) == FAILURE)
        {
            free_list(&r1, &r1_tail);
            return FAILURE;
        }

        /* Subtract OP2 until R1 becomes smaller */
        while (r1 != NULL && compare_num(r1, *head2) >= 0)
        {
            sub = NULL;
            sub_tail = NULL;

            if (subtraction(&r1, &r1_tail,
                            head2, tail2,
                            &sub, &sub_tail) == FAILURE)
            {
                free_list(&r1, &r1_tail);
                free_list(&sub, &sub_tail);
                return FAILURE;
            }

            free_list(&r1, &r1_tail);

            r1 = sub;
            r1_tail = sub_tail;

            sub = NULL;
            sub_tail = NULL;
        }

        temp = temp->next;
    }

    /* If remainder is empty, store zero */
    if (r1 == NULL)
    {
        if (insert_value(&r1, &r1_tail, 0) == FAILURE)
            return FAILURE;
    }

    /* Store remainder in final result */
    *headR = r1;
    *tailR = r1_tail;

    return SUCCESS;
}
