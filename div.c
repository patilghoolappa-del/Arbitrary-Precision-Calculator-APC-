/*
Name        :Ghoolappa Patil
Date        :10/12/2025                                                                                                                                     Description : ***** Arbitrary Precision Calculator *****                                                                                                                                                                                                                                                                              -> This project is an Arbitrary Precision Calculator designed to perform mathematical operations on numbers of virtually unlimited size.                    -> Unlike standard calculators that are restricted by fixed data types, this APC can handle very large integers and high-precision decimal val                 ues without loss of accuracy.                                                                                                                            -> It supports operations such as addition, subtraction, multiplication, division, and modulus on big numbers.                                              -> It also allows users to input extremely large numeric values and view the computed results with complete precision.                                      -> The APC ensures accurate calculations even for numbers that exceed the limits of built-in data types, making it useful for scientific compu                 ting, cryptography, and mathematical research.
*/


#include "apc.h"
#include <stdio.h>

int division(op *head1, op *head2, op **op_head, op **op_tail)
{
    // Check division by zero
    if (!head2 || (head2->data == 0 && !head2->next))
    {
        printf("Division by zero is not allowed\n");

        // Insert 0 as result
        insert_first(op_head, op_tail, 0);

        // Indicate failure
        return FAILURE;
    }

    // Accumulator for repeated addition
    op *temp_h = NULL, *temp_t = NULL;

    // Initialize accumulator to 0
    insert_first(&temp_h, &temp_t, 0);

    // Quotient counter
    op *count_h = NULL, *count_t = NULL;

    // Initialize quotient to 0
    insert_first(&count_h, &count_t, 0);

    // Constant value 1
    op *one_h = NULL, *one_t = NULL;

    // Store digit 1
    insert_first(&one_h, &one_t, 1);

    // Repeated addition loop
    while (1)
    {
        // Temporary result: temp + divisor
        op *new_temp_h = NULL, *new_temp_t = NULL;

        // Add divisor to accumulator
        add_numbers(temp_h, head2, &new_temp_h, &new_temp_t);

        // Stop if accumulator becomes > dividend
        if (compare_lists(new_temp_h, head1) == 1)
        {
            // Free unused temp list
            delete_list(&new_temp_h, &new_temp_t);

            // End loop
            break;
        }

        // Temporary quotient: count + 1
        op *new_count_h = NULL, *new_count_t = NULL;

        // Increment quotient
        add_numbers(count_h, one_h, &new_count_h, &new_count_t);

        // Replace accumulator
        delete_list(&temp_h, &temp_t);
        temp_h = new_temp_h;
        temp_t = new_temp_t;

        // Replace count
        delete_list(&count_h, &count_t);
        count_h = new_count_h;
        count_t = new_count_t;
    }

    // Copy quotient digits to output list
    op *p = count_h;
    while (p)
    {
        // Insert quotient digit in result
        insert_last(op_head, op_tail, p->data);

        // Move to next digit
        p = p->next;
    }

    // Division successful
    return SUCCESS;
}

