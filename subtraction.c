#include "apc.h"

/* |list1| - |list2|  (magnitudes only; requires |list1| >= |list2|) */
int sub_abs(Dlist **head1, Dlist **tail1,
            Dlist **head2, Dlist **tail2,
            Dlist **headR, Dlist **tailR)
{
    (void)head1; (void)head2;
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int borrow = 0;
    int data;

    *headR = NULL;
    *tailR = NULL;

    /* Subtract digit by digit from right to left */

    while(temp1 != NULL)
    {
        data = temp1->data - borrow;

        if(temp2 != NULL)
            data = data - temp2->data;

        borrow = 0;

        if(data < 0)
        {
            data = data + 10;
            borrow = 1;
        }

        if(dl_insert_first(headR, tailR, data) == FAILURE)
        {
            dl_delete_list(headR, tailR);
            return FAILURE;
        }

        temp1 = temp1->prev;

        if(temp2 != NULL)
            temp2 = temp2->prev;
    }

    /* Remove leading zeroes */

    remove_zeroes(headR, tailR);

    return SUCCESS;
}

/*
 * Signed subtraction:
 *   |op1| >= |op2| : subtraction(list1 = op1, list2 = op2)     flag = 0
 *   |op1| <  |op2| : subtraction(list1 = op2, list2 = op1)     flag = 1  (swapped)
 * so list1 is always the bigger magnitude. This function sets flag = "result is negative".
 */
int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR)
{
    int swapped = flag;                 /* read main's flag before we overwrite it */

    if(sign1 != sign2)
    {
        /* a - (-b) = a + b      (-a) - b = -(a + b)   -> sign of the first operand */
        flag = sign1 < 0 ? 1 : 0;
        return add_abs(head1, tail1, head2, tail2, headR, tailR);
    }

    /* same signs: magnitude difference.
       not swapped: sign1 ; swapped: opposite of sign1 */
    flag = swapped ? (sign1 > 0) : (sign1 < 0);
    return sub_abs(head1, tail1, head2, tail2, headR, tailR);
}