
#include "apc.h"

int main(int argc, char *argv[])
{
    int sign1 = 1, sign2 = 1;
    int start1 = 0, start2 = 0;
    int ret = FAILURE;

    if (argc != 4)
    {
        printf("Usage: ./apc operand1 operator operand2\n");
        return FAILURE;
    }

    if (argv[2][1] != '\0')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    if (argv[1][0] == '-')
    {
        sign1 = -1;
        start1 = 1;
    }
    else if (argv[1][0] == '+')
        start1 = 1;

    if (argv[3][0] == '-')
    {
        sign2 = -1;
        start2 = 1;
    }
    else if (argv[3][0] == '+')
        start2 = 1;

    if (argv[1][start1] == '\0' || argv[3][start2] == '\0')
    {
        printf("Invalid number\n");
        return FAILURE;
    }

    for (int i = start1; argv[1][i] != '\0'; i++)
    {
        if (argv[1][i] < '0' || argv[1][i] > '9')
        {
            printf("Invalid number\n");
            return FAILURE;
        }
    }

    for (int i = start2; argv[3][i] != '\0'; i++)
    {
        if (argv[3][i] < '0' || argv[3][i] > '9')
        {
            printf("Invalid number\n");
            return FAILURE;
        }
    }

    if (insert_number(argv[1], &head1, &tail1, start1) == FAILURE)
        return FAILURE;

    if (insert_number(argv[3], &head2, &tail2, start2) == FAILURE)
    {
        free_list(&head1, &tail1);
        return FAILURE;
    }

    switch (argv[2][0])
    {
        case '+':
            if (sign1 == sign2)
            {
                ret = addition(&head1, &tail1, &head2, &tail2,
                               &headR, &tailR);

                if (ret == SUCCESS)
                {
                    if (sign1 == -1 && headR->data != 0)
                        printf("-");
                    print_list(headR);
                }
            }
            else
            {
                int cmp = compare_num(head1, head2);

                if (cmp >= 0)
                {
                    ret = subtraction(&head1, &tail1, &head2, &tail2,
                                      &headR, &tailR);

                    if (ret == SUCCESS)
                    {
                        if (sign1 == -1 && headR->data != 0)
                            printf("-");
                        print_list(headR);
                    }
                }
                else
                {
                    ret = subtraction(&head2, &tail2, &head1, &tail1,
                                      &headR, &tailR);

                    if (ret == SUCCESS)
                    {
                        if (sign2 == -1 && headR->data != 0)
                            printf("-");
                        print_list(headR);
                    }
                }
            }
            break;

        case '-':
            if (sign1 != sign2)
            {
                ret = addition(&head1, &tail1, &head2, &tail2,
                               &headR, &tailR);

                if (ret == SUCCESS)
                {
                    if (sign1 == -1 && headR->data != 0)
                        printf("-");
                    print_list(headR);
                }
            }
            else
            {
                int cmp = compare_num(head1, head2);

                if (cmp >= 0)
                {
                    ret = subtraction(&head1, &tail1, &head2, &tail2,
                                      &headR, &tailR);

                    if (ret == SUCCESS)
                    {
                        if (sign1 == -1 && headR->data != 0)
                            printf("-");
                        print_list(headR);
                    }
                }
                else
                {
                    ret = subtraction(&head2, &tail2, &head1, &tail1,
                                      &headR, &tailR);

                    if (ret == SUCCESS)
                    {
                        if (sign1 == 1 && headR->data != 0)
                            printf("-");
                        print_list(headR);
                    }
                }
            }
            break;

        case '*':
        case 'x':
        case 'X':
            ret = multiplication(&head1, &tail1, &head2, &tail2,
                                 &headR, &tailR);

            if (ret == SUCCESS)
            {
                if (sign1 != sign2 && headR->data != 0)
                    printf("-");
                print_list(headR);
            }
            break;

        case '/':
            if (head2->data == 0 && head2->next == NULL)
            {
                printf("Division by zero is not allowed\n");
                ret = FAILURE;
                break;
            }

            ret = division(&head1, &tail1, &head2, &tail2,
                           &headR, &tailR);

            if (ret == SUCCESS)
            {
                if (sign1 != sign2 && headR->data != 0)
                    printf("-");
                print_list(headR);
            }
            break;

        case '%':
            if (head2->data == 0 && head2->next == NULL)
            {
                printf("Modulus by zero is not allowed\n");
                ret = FAILURE;
                break;
            }

            ret = modulus(&head1, &tail1, &head2, &tail2,
                        &headR, &tailR);

            if (ret == SUCCESS)
            {
                if (sign1 == -1 && !(headR->data == 0 && headR->next == NULL))
                    printf("-");

                print_list(headR);
            }
            break;

        default:
            printf("Invalid operator\n");
            ret = FAILURE;
    }

    free_list(&head1, &tail1);
    free_list(&head2, &tail2);
    free_list(&headR, &tailR);

    return ret;
}
