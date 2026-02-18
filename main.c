/*
Name        :Ghoolappa Patil
Date        :10/12/2025
Description : ***** Arbitrary Precision Calculator *****

              -> This project is an Arbitrary Precision Calculator designed to perform mathematical operations on numbers of virtually unlimited size.
              -> Unlike standard calculators that are restricted by fixed data types, this APC can handle very large integers and high-precision decimal val                 ues without loss of accuracy.
              -> It supports operations such as addition, subtraction, multiplication, division, and modulus on big numbers.
              -> It also allows users to input extremely large numeric values and view the computed results with complete precision.
              -> The APC ensures accurate calculations even for numbers that exceed the limits of built-in data types, making it useful for scientific compu                 ting, cryptography, and mathematical research.
*/

#include <stdio.h>           
#include <stdlib.h>           
#include <string.h>           
#include "apc.h"              

int main(int argc, char *argv[])
{
    if (argc != 4)            // Check argument count
    {
        printf("valid arguments\n");
	 printf("Format: ./a.out <num1> <operator> <num2>\n");
        return FAILURE;       // Exit on error
    }

    // Linked list pointers
    op *head1 = NULL, *tail1 = NULL;
    op *head2 = NULL, *tail2 = NULL;
    op *op_head = NULL, *op_tail = NULL;

    char *num1 = argv[1];     // First number
    char *op = argv[2];       // Operator
    char *num2 = argv[3];     // Second number

    int len1 = strlen(num1);  // Length of num1
    int len2 = strlen(num2);  // Length of num2

    int sign1, sign2;         // Sign values
    int start1, start2;       // Start index after sign

    // Sign check for num1
    if (num1[0] == '-') 
    {
        sign1 = -1; start1 = 1;   // Negative number
    }
    else if (num1[0] == '+')
    {
        sign1 = 1; start1 = 1;    // Explicit positive
    }
    else
    {
        sign1 = 1; start1 = 0;    // Default positive
    }

    // Sign check for num2
    if (num2[0] == '-') 
    {
        sign2 = -1; start2 = 1;
    }
    else if (num2[0] == '+') 
    {
        sign2 = 1; start2 = 1;
    }
    else 
    {
        sign2 = 1; start2 = 0;
    }

    // Convert num1 to list (reverse)
    for (int i = len1 - 1; i >= start1; i--)
    {
        int d = string_to_int(num1[i]);   // Char to digit
        insert_first(&head1, &tail1, d);  // Insert digit
    }

    // Convert num2 to list (reverse)
    for (int i = len2 - 1; i >= start2; i--)
    {
        int d = string_to_int(num2[i]);   // Char to digit
        insert_first(&head2, &tail2, d);  // Insert digit
    }

    int negative = 0;          // Final sign of result

    // Perform operation
    switch (op[0])
    {
        case '+':              // Addition
        {
            if (sign1 == sign2) 
	    {              // Same sign → direct add
                add_numbers(head1, head2, &op_head, &op_tail);
                negative = (sign1 == -1);      // Negative if both negative
            }
            else 
	    {                              // Different signs → subtraction
                int cmp = compare_lists(head1, head2);

                if (cmp == 0) 
		{                 // Equal values
                    insert_first(&op_head, &op_tail, 0);
                    negative = 0;
                }
                else if (cmp > 0) 
		{             // num1 > num2
                    sub_numbers(head1, head2, &op_head, &op_tail);
                    negative = (sign1 == -1);
                }
                else 
		{                           // num2 > num1
                    swap_lists(&head1, &tail1, &head2, &tail2);
                    sub_numbers(head1, head2, &op_head, &op_tail);
                    negative = (sign2 == -1);
                }
            }
            break;
        }

        case '-':               // Subtraction
        {
            sign2 = -sign2;     // Flip sign → a - b = a + (-b)

            if (sign1 == sign2) 
	    {              // Same sign → addition
                add_numbers(head1, head2, &op_head, &op_tail);
                negative = (sign1 == -1);
            }
            else
	    {                              // Otherwise subtraction
                int cmp = compare_lists(head1, head2);

                if (cmp == 0)
	       	{                 // Equal values
                    insert_first(&op_head, &op_tail, 0);
                    negative = 0;
                }
                else if (cmp > 0)
	       	{             // num1 > num2
                    sub_numbers(head1, head2, &op_head, &op_tail);
                    negative = (sign1 == -1);
                }
                else {                           // num2 > num1
                    swap_lists(&head1, &tail1, &head2, &tail2);
                    sub_numbers(head1, head2, &op_head, &op_tail);
                    negative = (sign2 == -1);
                }
            }
            break;
        }

        case 'x':               // Multiplication
        case 'X':
        case '*':
            multiply_numbers(head1, head2, &op_head, &op_tail);
            negative = (sign1 != sign2);       // Negative if signs differ
            break;

        case '/':               // Division
            if (division(head1, head2, &op_head, &op_tail) == SUCCESS)
                negative = (sign1 != sign2);   // Final sign
            break;

        default:
            printf("Invalid operator\n");       // Bad operator
            return FAILURE;
    }

    // Print results
    printf("Num1            : ");
    print_list(head1);

    printf("Num2            : ");
    print_list(head2);

    printf("Result          : ");
    if (negative)
        printf("-");            // Print minus

    remove_leading_zeros(&op_head, &op_tail);   // Strip leading zeros
    print_list(op_head);

    return SUCCESS;
}

