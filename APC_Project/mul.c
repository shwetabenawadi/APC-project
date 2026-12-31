
#include "apc.h"

int multiplication(FDLL **head1, FDLL **tail1,
                   FDLL **head2, FDLL **tail2,
                   FDLL **headR, FDLL **tailR)
{
    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    /* Check multiplication by zero */
    if ((*head1)->data == 0 && (*head1)->next == NULL)
    {
        free_list(headR, tailR);
        return insert_value(headR, tailR, 0);
    }

    if ((*head2)->data == 0 && (*head2)->next == NULL)
    {
        free_list(headR, tailR);
        return insert_value(headR, tailR, 0);
    }

    FDLL *r1 = NULL, *r1_tail = NULL;
    FDLL *r2 = NULL, *r2_tail = NULL;
    FDLL *r3 = NULL, *r3_tail = NULL;

    FDLL *temp1, *temp2;

    int carry, result, count = 0;

    free_list(headR, tailR);

    temp2 = *tail2;

    while (temp2 != NULL)
    {
        carry = 0;

        /* Insert zeros according to position */
        for (int i = 0; i < count; i++)
        {
            if (insert_value(&r2, &r2_tail, 0) == FAILURE)
            {
                free_list(&r1, &r1_tail);
                free_list(&r2, &r2_tail);
                return FAILURE;
            }
        }

        temp1 = *tail1;

        /* Multiply OP1 with one digit of OP2 */
        while (temp1 != NULL)
        {
            result = (temp1->data * temp2->data) + carry;

            carry = result / 10;
            result = result % 10;

            if (insert_value(&r2, &r2_tail, result) == FAILURE)
            {
                free_list(&r1, &r1_tail);
                free_list(&r2, &r2_tail);
                return FAILURE;
            }

            temp1 = temp1->prev;
        }

        /* Insert remaining carry */
        if (carry > 0)
        {
            if (insert_value(&r2, &r2_tail, carry) == FAILURE)
            {
                free_list(&r1, &r1_tail);
                free_list(&r2, &r2_tail);
                return FAILURE;
            }
        }

        /* First partial product */
        if (r1 == NULL)
        {
            r1 = r2;
            r1_tail = r2_tail;

            r2 = NULL;
            r2_tail = NULL;
        }
        else
        {
            /* Add R1 and R2 and store in R3 */
            if (addition(&r1, &r1_tail,
                         &r2, &r2_tail,
                         &r3, &r3_tail) == FAILURE)
            {
                free_list(&r1, &r1_tail);
                free_list(&r2, &r2_tail);
                free_list(&r3, &r3_tail);
                return FAILURE;
            }

            free_list(&r1, &r1_tail);
            free_list(&r2, &r2_tail);

            r1 = r3;
            r1_tail = r3_tail;

            r2 = NULL;
            r2_tail = NULL;
            r3 = NULL;
            r3_tail = NULL;
        }

        count++;
        temp2 = temp2->prev;
    }

    /* Remove leading zeros */
    while (r1 != NULL && r1->data == 0 && r1->next != NULL)
    {
        FDLL *del = r1;

        r1 = r1->next;
        r1->prev = NULL;

        free(del);
    }

    /* Store final result */
    *headR = r1;
    *tailR = r1_tail;

    return SUCCESS;
}
