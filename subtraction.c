#include <stdlib.h>
#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR)
{
    Dlist *t1 = NULL, *t2 = NULL;
    Dlist *h1 = NULL, *tH1 = NULL;
    Dlist *h2 = NULL, *tH2 = NULL;

    copy_list(&h1, &tH1, *head1);
    copy_list(&h2, &tH2, *head2);

    int sign = 0;

    int cmp = compare_list(h1, h2);
    if (cmp < 0)
    {
        sign = 1;
        Dlist *tempH = h1, *tempT = tH1;
        h1 = h2; tH1 = tH2;
        h2 = tempH; tH2 = tempT;
    }

    t1 = tH1;
    t2 = tH2;
    int borrow = 0;

    while (t1)
    {
        int sub = t1->data - borrow;
        if (t2)
        {
            sub -= t2->data;
            t2 = t2->prev;
        }

        if (sub < 0)
        {
            sub += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_at_front(headR, tailR, sub);
        t1 = t1->prev;
    }

    // Remove leading zeros
    while (*headR && (*headR)->data == 0 && (*headR)->next)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    if (sign)
        insert_at_front(headR, tailR, -1);

    delete_list(&h1, &tH1);
    delete_list(&h2, &tH2);

    return SUCCESS;
}
