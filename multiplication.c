#include <stdlib.h>
#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR)
{
    Dlist *t1h = NULL, *t1t = NULL;
    Dlist *t2h = NULL, *t2t = NULL;

    copy_list(&t1h, &t1t, *head1);
    copy_list(&t2h, &t2t, *head2);

    // Handle negative sign
    int sign = 0;
    if (t1h && t1h->data == -1)
    {
        sign ^= 1;
        t1h = t1h->next;
        free(t1h->prev);
        t1h->prev = NULL;
    }
    if (t2h && t2h->data == -1)
    {
        sign ^= 1;
        t2h = t2h->next;
        free(t2h->prev);
        t2h->prev = NULL;
    }

    // Get lengths
    int len1 = 0, len2 = 0;
    for (Dlist *t = t1t; t; t = t->prev) len1++;
    for (Dlist *t = t2t; t; t = t->prev) len2++;

    int *result = calloc(len1 + len2, sizeof(int));
    if (!result) return FAILURE;

    // Multiply digits from tail to head
    int i = 0;
    for (Dlist *t1 = t1t; t1; t1 = t1->prev, i++)
    {
        int j = 0;
        for (Dlist *t2 = t2t; t2; t2 = t2->prev, j++)
        {
            result[i + j] += t1->data * t2->data;
        }
    }

    // Handle carry
    for (int k = 0; k < len1 + len2; k++)
    {
        if (result[k] >= 10)
        {
            result[k + 1] += result[k] / 10;
            result[k] %= 10;
        }
    }

    // Store result in linked list (MSB to LSB)
    int started = 0;
    for (int k = len1 + len2 - 1; k >= 0; k--)
    {
        if (!started && result[k] == 0) continue;
        started = 1;
        insert_at_end(headR, tailR, result[k]);
    }

    if (!started)
    {
        insert_at_end(headR, tailR, 0);
    }
    else if (sign)
    {
        insert_at_front(headR, tailR, -1);
    }

    free(result);
    delete_list(&t1h, &t1t);
    delete_list(&t2h, &t2t);

    return SUCCESS;
}
