/*
Name        :Ghoolappa Patil
Date        :10/12/2025
Title       :Multiplication
Description : ***** Arbitrary Precision Calculator *****                                                                                                                                                                                                                                                                              -> This project is an Arbitrary Precision Calculator designed to perform mathematical operations on numbers of virtually unlimited size.                    -> Unlike standard calculators that are restricted by fixed data types, this APC can handle very large integers and high-precision decimal val                 ues without loss of accuracy.                                                                                                                            -> It supports operations such as addition, subtraction, multiplication, division, and modulus on big numbers.                                              -> It also allows users to input extremely large numeric values and view the computed results with complete precision.                                      -> The APC ensures accurate calculations even for numbers that exceed the limits of built-in data types, making it useful for scientific compu                 ting, cryptography, and mathematical research.
*/

#include "apc.h"        // Include header file for APC functions
#include <stdio.h>      // Include standard I/O library

void multiply_numbers(op *head1, op *head2, op **op_head, op **op_tail)
{
    // Final result head pointer
    op *res1_head = NULL;

    // Final result tail pointer
    op *res1_tail = NULL;

    // Pointer to traverse second number
    op *temp2 = head2;

    // Number of zeros to shift (for place value)
    int shift_count = 0;

    // Move to last digit of second number
    while (temp2 && temp2->next)
        temp2 = temp2->next;

    // Process second number from right to left
    while (temp2)
    {
        // Head of partial product
        op *res2_head = NULL;

        // Tail of partial product
        op *res2_tail = NULL;

        // Pointer to traverse first number
        op *temp1 = head1;

        // Move to last digit of first number
        while (temp1 && temp1->next)
            temp1 = temp1->next;

        // Carry for multiplication
        int carry = 0;

        // Multiply current digit of num2 with entire num1
        while (temp1)
        {
            // Product of digits + carry
            int prod = temp1->data * temp2->data + carry;

            // Update carry
            carry = prod / 10;

            // Extract digit
            int digit = prod % 10;

            // Insert at front of partial product
            insert_first(&res2_head, &res2_tail, digit);

            // Move left in num1
            temp1 = temp1->prev;
        }

        // Insert leftover carry
        if (carry > 0)
            insert_first(&res2_head, &res2_tail, carry);

        // Add zeros for positional shift
        for (int i = 0; i < shift_count; i++)
            insert_last(&res2_head, &res2_tail, 0);

        // If this is the first partial product
        if (!res1_head)
        {
            // Store as initial result
            res1_head = res2_head;

            // Update tail pointer
            res1_tail = res2_tail;
        }
        else
        {
            // Head of sum list
            op *res3_head = NULL;

            // Tail of sum list
            op *res3_tail = NULL;

            // Add new partial product to existing result
            add_numbers(res1_head, res2_head, &res3_head, &res3_tail);

            // Delete old result list
            delete_list(&res1_head, &res1_tail);

            // Delete partial product list
            delete_list(&res2_head, &res2_tail);

            // Update final result head
            res1_head = res3_head;

            // Update final result tail
            res1_tail = res3_tail;
        }

        // Increase shift for next digit
        shift_count++;

        // Move to previous digit in second number
        temp2 = temp2->prev;
    }

    // Set output head pointer
    *op_head = res1_head;

    // Set output tail pointer
    *op_tail = res1_tail;
}

