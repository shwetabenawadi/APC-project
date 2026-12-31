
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

int division(FDLL **head1, FDLL **tail1,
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
    FDLL *r2 = NULL, *r2_tail = NULL;
    FDLL *sub = NULL, *sub_tail = NULL;

    free_list(headR, tailR);

    temp = *head1;

    while (temp != NULL)
    {
        /* Pull down next digit */
        if (insert_last(&r1, &r1_tail, temp->data) == FAILURE)
        {
            free_list(&r1, &r1_tail);
            free_list(&r2, &r2_tail);
            return FAILURE;
        }

        /* Remove leading zeros from remainder */
        while (r1 != NULL && r1->data == 0 &&
               r1->next != NULL)
        {
            FDLL *del = r1;
            r1 = r1->next;
            r1->prev = NULL;
            free(del);
        }

        int count = 0;

        /* Subtract OP2 from R1 */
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
                free_list(&r2, &r2_tail);
                return FAILURE;
            }

            free_list(&r1, &r1_tail);

            r1 = sub;
            r1_tail = sub_tail;

            sub = NULL;
            sub_tail = NULL;

            count++;
        }

        /* Store quotient digit in R2 */
        if (insert_last(&r2, &r2_tail, count) == FAILURE)
        {
            free_list(&r1, &r1_tail);
            free_list(&r2, &r2_tail);
            return FAILURE;
        }

        temp = temp->next;
    }

    /* Remove leading zeros from quotient */
    while (r2 != NULL && r2->data == 0 &&
           r2->next != NULL)
    {
        FDLL *del = r2;
        r2 = r2->next;
        r2->prev = NULL;
        free(del);
    }

    /* Store quotient in final result */
    *headR = r2;
    *tailR = r2_tail;

    /* Remainder is not needed in division */
    free_list(&r1, &r1_tail);

    return SUCCESS;
}
