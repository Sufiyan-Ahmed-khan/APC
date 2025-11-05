#include <stdio.h>
#include <stdlib.h>
#include "apc.h"

int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headQ, Dlist **tailQ,
             Dlist **headR, Dlist **tailR)
{
    if (is_zero(*head2))
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    Dlist *dividendH = NULL, *dividendT = NULL;
    Dlist *divisorH = NULL, *divisorT = NULL;
    Dlist *quotientH = NULL, *quotientT = NULL;

    copy_list(&dividendH, &dividendT, *head1);
    copy_list(&divisorH, &divisorT, *head2);

    // Handle sign
    int sign = 0;
    if (dividendH && dividendH->data == -1)
    {
        sign ^= 1;
        dividendH = dividendH->next;
        free(dividendH->prev);
        dividendH->prev = NULL;
    }
    if (divisorH && divisorH->data == -1)
    {
        sign ^= 1;
        divisorH = divisorH->next;
        free(divisorH->prev);
        divisorH->prev = NULL;
    }

    int decimal_flag = 0;
    int decimal_places = 0, max_dec = 20;

    while (!is_zero(dividendH) && decimal_places <= max_dec)
    {
        int cmp = compare_list(dividendH, divisorH);

        if (cmp < 0)
        {
            if (!decimal_flag)
            {
                insert_at_end(&quotientH, &quotientT, -1); // decimal point marker
                decimal_flag = 1;
            }

            insert_at_end(&quotientH, &quotientT, 0);
            insert_at_end(&dividendH, &dividendT, 0);
            decimal_places++;
            continue;
        }

        int count = 0;
        Dlist *tempR = NULL, *tempRT = NULL;

        while (compare_list(dividendH, divisorH) >= 0)
        {
            subtraction(&dividendH, &dividendT, &divisorH, &divisorT, &tempR, &tempRT);
            delete_list(&dividendH, &dividendT);
            copy_list(&dividendH, &dividendT, tempR);
            delete_list(&tempR, &tempRT);
            count++;
        }

        insert_at_end(&quotientH, &quotientT, count);
        if (decimal_flag)
        {
            insert_at_end(&dividendH, &dividendT, 0);
            decimal_places++;
        }

        if (is_zero(dividendH)) break;
    }

    // Remove leading zeros in quotient
    while (quotientH && quotientH->data == 0 && quotientH->next && quotientH->next->data != -1)
    {
        Dlist *temp = quotientH;
        quotientH = quotientH->next;
        quotientH->prev = NULL;
        free(temp);
    }

    if (!quotientH)
        insert_at_end(&quotientH, &quotientT, 0);

    if (sign)
        insert_at_front(&quotientH, &quotientT, -1);

    *headQ = quotientH;
    *tailQ = quotientT;

    copy_list(headR, tailR, dividendH); // remainder

    delete_list(&dividendH, &dividendT);
    delete_list(&divisorH, &divisorT);

    return SUCCESS;
}
