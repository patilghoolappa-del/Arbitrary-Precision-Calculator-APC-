/*
Name        :Ghoolappa Patil
Date        :10/12/2025
Title       :Subtraction
Description : ***** Arbitrary Precision Calculator *****                                                                                                                                                                                                                                                                              -> This project is an Arbitrary Precision Calculator designed to perform mathematical operations on numbers of virtually unlimited size.                    -> Unlike standard calculators that are restricted by fixed data types, this APC can handle very large integers and high-precision decimal val                 ues without loss of accuracy.                                                                                                                            -> It supports operations such as addition, subtraction, multiplication, division, and modulus on big numbers.                                              -> It also allows users to input extremely large numeric values and view the computed results with complete precision.                                      -> The APC ensures accurate calculations even for numbers that exceed the limits of built-in data types, making it useful for scientific compu                 ting, cryptography, and mathematical research.
*/

#include "apc.h"              // Include APC header file
#include <stdio.h>            // Include standard I/O functions

void sub_numbers(op *num1_head, op *num2_head, op **op_head, op **op_tail)
{
    // Borrow value for subtraction
    int borrow = 0;

    // Pointer to first number
    op *temp1 = num1_head;

    // Pointer to second number
    op *temp2 = num2_head;

    // Move to last digit of first number
    while (temp1 && temp1->next)
        temp1 = temp1->next;

    // Move to last digit of second number
    while (temp2 && temp2->next)
        temp2 = temp2->next;

    // Subtract digits until both lists end
    while (temp1 != NULL || temp2 != NULL)
    {
        // Digits from both numbers
        int d1, d2;

        // Get digit from first number or 0
        if (temp1 != NULL)
            d1 = temp1->data;
        else
            d1 = 0;

        // Get digit from second number or 0
        if (temp2 != NULL)
            d2 = temp2->data;
        else
            d2 = 0;

        // Final digit after subtraction
        int sub = 0;

        // Apply previous borrow
        d1 = d1 - borrow;

        // Check for borrow requirement
        if (d1 < d2)
        {
            // Borrow for next iteration
            borrow = 1;

            // Adjust current digit
            d1 = d1 + 10;
        }
        else
        {
            // No borrow needed
            borrow = 0;
        }

        // Compute final digit
        sub = d1 - d2;

        // Insert digit at beginning of result
        insert_first(op_head, op_tail, sub);

        // Move to previous digit in first number
        if (temp1)
            temp1 = temp1->prev;

        // Move to previous digit in second number
        if (temp2)
            temp2 = temp2->prev;
    }
}

