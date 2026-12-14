#include<stdlib.h>
#include "apc.h"

/* |list1| - |list2| */
int sub_abs(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    /* Initialize temp pointers to the rightmost digits of both operands */
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    /* Initialize borrow and data variable for storing the difference */
    int borrow = 0;
    int data;

    /* Initialise result list as empty */
    *headR = NULL;
    *tailR = NULL;

    /* Subtract digit by digit from right to left */
    while(temp1 != NULL)
    {
        /* Subtract the borrow from the current digit of the first operand */
        data = temp1->data - borrow;

        /* Subtract the corresponding digit of the second operand, if available */
        if(temp2 != NULL)
            data = data - temp2->data;

        /* Reset borrow before checking the current difference */
        borrow = 0;

        /* If the difference is negative, borrow from the next higher digit */
        if(data < 0)
        {
            data = data + 10;
            borrow = 1;
        }

        /* Insert the difference digit at the beginning of the result list */
        if(dl_insert_first(headR, tailR, data) == FAILURE)
        {
            /* Free the allocated result list if insertion fails */
            dl_delete_list(headR, tailR);
            return FAILURE;
        }

        /* Move to the previous digit of the first operand */
        temp1 = temp1->prev;

        /* Move to the previous digit of the second operand, if available */
        if(temp2 != NULL)
            temp2 = temp2->prev;
    }

    /* Remove leading zeroes */
    remove_zeroes(headR, tailR);

    return SUCCESS;
}

/* Signed subtraction */
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    /*Store flag before updating it*/
    int swapped = flag;                 

    /* If the operands have different signs, add their absolute values */
    if(sign1 != sign2)
    {
        /* a - (-b) = a + b  , (-a) - b = -(a + b) */

        /*Result takes sign of first operand */
        flag = sign1 < 0 ? 1 : 0;

        /* Add absolute values*/
        return add_abs(head1, tail1, head2, tail2, headR, tailR);
    }

    /* same signs: magnitude difference.
    not swapped: sign1 ; swapped: opposite of sign1 */
    flag = swapped ? (sign1 > 0) : (sign1 < 0);

    /* Perform subtraction of the absolute values */
    return sub_abs(head1, tail1, head2, tail2, headR, tailR);
}