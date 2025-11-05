#ifndef APC_H
#define APC_H

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} Dlist;

/* Core Operations */
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR);

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR);

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR);

int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headQ, Dlist **tailQ,
             Dlist **headR, Dlist **tailR);

/* List Utilities */
int insert_at_front(Dlist **head, Dlist **tail, int data);
int insert_at_end(Dlist **head, Dlist **tail, int data);
void print_list(Dlist *head);
void delete_list(Dlist **head, Dlist **tail);
int copy_list(Dlist **destH, Dlist **destT, Dlist *srcH);
int compare_list(Dlist *head1, Dlist *head2);
int is_zero(Dlist *head);

/* Input Parsing */
int string_to_list(Dlist **head, Dlist **tail, const char *str);

#endif
