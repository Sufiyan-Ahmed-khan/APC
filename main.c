/******************************************************************************************
 *  Problem       : Arbitrary Precision Calculator
 *  Author        : Sufiyan Ahmed Khan
 *  Course Code   : ECEP25001
 *  Roll No       : 25001_015
 ******************************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include "apc.h"

int main(int argc, char *argv[])
{
    
    if (argc != 4)
    {
        printf("Usage: ./apc <num1> <operator> <num2>\n");
        return FAILURE;
    }

    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;
    Dlist *headQ = NULL, *tailQ = NULL;

    char operator = argv[2][0];

    if (argv[2][1] != '\0')
    {
        printf("Error: Operator must be a single character (+, -, x, /)\n");
        return FAILURE;
    }

    if (string_to_list(&head1, &tail1, argv[1]) == FAILURE ||
        string_to_list(&head2, &tail2, argv[3]) == FAILURE)
    {
        printf("Error: Invalid number format\n");
        return FAILURE;
    }

    switch (operator)
    {
        case '+':
            addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;
        case '-':
            subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;
        case 'x':
        case 'X':
        case '*':
            multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;
        case '/':
            if (is_zero(head2))
            {
                printf("Error: Division by zero\n");
                return FAILURE;
            }
            division(&head1, &tail1, &head2, &tail2, &headR, &tailR, &headQ, &tailQ);
            break;
        default:
            printf("Invalid operator. Use one of + - * /\n");
            return FAILURE;
    }

    printf("Result: ");
    print_list(headR);
    printf("\n");

    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);
    delete_list(&headQ, &tailQ);

    return SUCCESS;
}
/* 
 * ----------------------------------------------------------------------------
 * Project Description:
 * This APC (Arbitrary Precision Calculator) was developed by Sufiyan Ahmed Khan 
 * as part of the course ECEP25001. The calculator supports arbitrary-length 
 * numbers using a Doubly Linked List where each node stores a single digit. 
 * This overcomes the limitations of standard C data types when handling 
 * extremely large or precise numbers.
 *
 * The calculator supports:
 *   - Positive and negative integers
 *   - Decimal numbers (floating point support)
 *   - Arithmetic operations: Addition, Subtraction, Multiplication, Division
 *
 * ----------------------------------------------------------------------------
 * Algorithms Used:
 * 
 * 1. Addition:
 *    - Traverse both number lists from tail (least significant digit).
 *    - Add corresponding digits and carry.
 *    - Store result from LSB to MSB using `insert_at_front`.
 *
 * 2. Subtraction:
 *    - Determine which number is greater.
 *    - Perform digit-wise subtraction with borrow if required.
 *    - Store results similarly, trimming leading zeros.
 *
 * 3. Multiplication:
 *    - Multiply each digit from number 1 with all digits of number 2.
 *    - Use an integer array to store intermediate values.
 *    - Manage carries, and convert array to linked list in forward order.
 *
 * 4. Division:
 *    - Uses long division logic with repeated subtraction.
 *    - Calculates quotient digit-by-digit.
 *    - Decimal precision is handled by extending the operation after decimal.
 *
 * ----------------------------------------------------------------------------
 * Input Format:
 * 
 * Run from terminal or command line with the following format:
 *     ./a.exe <num1> <operator> <num2>
 * 
 * Where:
 *     <num1>     - First large number (can be negative or decimal)
 *     <operator> - One of: +, -, x (for multiplication), / (division)
 *     <num2>     - Second large number (can be negative or decimal)
 *
 * Example Usage:
 *     ./a.exe 98765432109876543210 x -123456789
 *     ./a.exe 100.25 / 2
 *
 * ----------------------------------------------------------------------------
 */
