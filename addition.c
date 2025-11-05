#include <stdlib.h>
#include "apc.h"

int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *t1 = *tail1;
    Dlist *t2 = *tail2;
    int carry = 0;

    while (t1 || t2 || carry)
    {
        int sum = carry;

        if (t1)
        {
            if (t1->data >= 0)
                sum += t1->data;
            t1 = t1->prev;
        }

        if (t2)
        {
            if (t2->data >= 0)
                sum += t2->data;
            t2 = t2->prev;
        }

        carry = sum / 10;
        insert_at_front(headR, tailR, sum % 10);
    }

    return SUCCESS;
}
