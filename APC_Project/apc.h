
#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} FDLL;

/* Global pointers */
extern FDLL *head1;
extern FDLL *tail1;
extern FDLL *head2;
extern FDLL *tail2;
extern FDLL *headR;
extern FDLL *tailR;

/* List functions */
int insert_number(char *num, FDLL **head, FDLL **tail, int start);
int insert_value(FDLL **head, FDLL **tail, int num);
void print_list(FDLL *head);
void free_list(FDLL **head, FDLL **tail);

/* Comparison and swapping */
int compare_num(FDLL *head1, FDLL *head2);

int swap_number(FDLL **head1, FDLL **tail1,
                FDLL **head2, FDLL **tail2);

/* Arithmetic operations */
int addition(FDLL **head1, FDLL **tail1,
             FDLL **head2, FDLL **tail2,
             FDLL **headR, FDLL **tailR);

int subtraction(FDLL **head1, FDLL **tail1,
                FDLL **head2, FDLL **tail2,
                FDLL **headR, FDLL **tailR);

int multiplication(FDLL **head1, FDLL **tail1,
                   FDLL **head2, FDLL **tail2,
                   FDLL **headR, FDLL **tailR);

int division(FDLL **head1, FDLL **tail1,
             FDLL **head2, FDLL **tail2,
             FDLL **headR, FDLL **tailR);

int modulus(FDLL **head1, FDLL **tail1,
            FDLL **head2, FDLL **tail2,
            FDLL **headR, FDLL **tailR);

#endif
