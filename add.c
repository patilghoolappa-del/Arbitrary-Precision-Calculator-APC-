/*
Name        :Ghoolappa Patil
Date        :10/12/2025
Title       :Addition
Description : ***** Arbitrary Precision Calculator *****                                                                                                                                                                                                                                                                              -> This project is an Arbitrary Precision Calculator designed to perform mathematical operations on numbers of virtually unlimited size.                    -> Unlike standard calculators that are restricted by fixed data types, this APC can handle very large integers and high-precision decimal val                 ues without loss of accuracy.                                                                                                                            -> It supports operations such as addition, subtraction, multiplication, division, and modulus on big numbers.                                              -> It also allows users to input extremely large numeric values and view the computed results with complete precision.                                      -> The APC ensures accurate calculations even for numbers that exceed the limits of built-in data types, making it useful for scientific compu                 ting, cryptography, and mathematical research.
*/

#include "apc.h"
#include <stdio.h>

void add_numbers(op *num1_head, op *num2_head, op **op_head, op **op_tail)
{
    // Carry value for addition
    int carry = 0;

    // Pointer to first number
    op *temp1 = num1_head;

    // Pointer to second number
    op *temp2 = num2_head;

    // Move to last digit of first number
    while (temp1 && temp1->next)
    {
        temp1 = temp1->next;
    }

    // Move to last digit of second number
    while (temp2 && temp2->next)
    {
        temp2 = temp2->next;
    }
    // Clear previous result list
    delete_list(op_head, op_tail);

    // Add digits from right to left
    while (temp1 || temp2)
    {
        // Digit from first number or 0
        int d1 = temp1 ? temp1->data : 0;

        // Digit from second number or 0
        int d2 = temp2 ? temp2->data : 0;

        // Sum of digits with carry
        int sum = d1 + d2 + carry;

        // Compute new carry
        carry = sum / 10;

        // Extract result digit
        sum = sum % 10;

        // Insert digit at beginning of result
        insert_first(op_head, op_tail, sum);

        // Move to previous digit in first number
        if (temp1) temp1 = temp1->prev;

        // Move to previous digit in second number
        if (temp2) temp2 = temp2->prev;
    }

    // Insert remaining carry
    if (carry)
    {
        insert_first(op_head, op_tail, carry);
    }
}

