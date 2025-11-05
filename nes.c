#include <stdio.h>
#include <stdlib.h>
#include "apc.h"

int insert_at_front(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new) return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head)
        (*head)->prev = new;
    else
        *tail = new;

    *head = new;
    return SUCCESS;
}

int insert_at_end(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new) return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail)
        (*tail)->next = new;
    else
        *head = new;

    *tail = new;
    return SUCCESS;
}

void delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;
    while (*head)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *tail = NULL;
}

int copy_list(Dlist **destH, Dlist **destT, Dlist *srcH)
{
    while (srcH)
    {
        if (insert_at_end(destH, destT, srcH->data) == FAILURE)
            return FAILURE;
        srcH = srcH->next;
    }
    return SUCCESS;
}

int compare_list(Dlist *head1, Dlist *head2)
{
    // Skip signs
    if (head1 && head1->data == -1) head1 = head1->next;
    if (head2 && head2->data == -1) head2 = head2->next;

    int len1 = 0, len2 = 0;
    Dlist *t1 = head1, *t2 = head2;

    while (t1) { len1++; t1 = t1->next; }
    while (t2) { len2++; t2 = t2->next; }

    if (len1 > len2) return 1;
    if (len1 < len2) return -1;

    while (head1 && head2)
    {
        if (head1->data > head2->data) return 1;
        if (head1->data < head2->data) return -1;
        head1 = head1->next;
        head2 = head2->next;
    }
    return 0;
}

int is_zero(Dlist *head)
{
    while (head)
    {
        if (head->data > 0)
            return 0;
        head = head->next;
    }
    return 1;
}

void print_list(Dlist *head)
{
    if (!head) {
        printf("0\n");
        return;
    }

    while (head)
    {
        if (head->data == -1)
            printf(".");
        else
            printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}
