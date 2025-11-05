#include <string.h>
#include "apc.h"

int string_to_list(Dlist **head, Dlist **tail, const char *str)
{
    int i = 0;

    // Handle negative numbers
    if (str[i] == '-')
    {
        insert_at_end(head, tail, -1);  // -1 denotes negative
        i++;
    }

    int digit_found = 0;
    for (; str[i]; i++)
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            insert_at_end(head, tail, str[i] - '0');
            digit_found = 1;
        }
    }

    return digit_found ? SUCCESS : FAILURE;
}
