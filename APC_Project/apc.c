
#include "apc.h"

int compare_num(FDLL *head1, FDLL *head2)
{
    int len1 = 0, len2 = 0;

    FDLL *temp1 = head1;
    FDLL *temp2 = head2;

    while (temp1 != NULL)
    {
        len1++;
        temp1 = temp1->next;
    }

    while (temp2 != NULL)
    {
        len2++;
        temp2 = temp2->next;
    }

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

int swap_number(FDLL **head1, FDLL **tail1,
                FDLL **head2, FDLL **tail2)
{
    FDLL *temp;

    temp = *head1;
    *head1 = *head2;
    *head2 = temp;

    temp = *tail1;
    *tail1 = *tail2;
    *tail2 = temp;

    return SUCCESS;
}
