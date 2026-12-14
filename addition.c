#include "apc.h"

/* |list1| + |list2| */
int add_abs(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{
	/*Count number of digits in first number*/
	int count1 = list_length(*head1);

	/*Count number of digits in second number*/
	int count2 = list_length(*head2);

	/*Insert zeros at the beginning of the first number until both numbers have equal number of digits*/
    while(count1 < count2)
    {
        if(dl_insert_first(head1, tail1, 0)==FAILURE)
		{
			return FAILURE;
		}
        count1++;
    }

	/*Insert zeros at the beginning of the second number until both numbers have equal number of digits*/
    while(count2 < count1)
    {
        if(dl_insert_first(head2, tail2, 0)==FAILURE)
		{
			return FAILURE;	
		}
        count2++;
    }

	/* Initialise temp pointers to rightmost digit of both operands */
	Dlist *temp1=*tail1;
	Dlist *temp2=*tail2;

	/*Initialise count with 0*/
	int carry=0;

	/*Perform addition from right to left*/
	while(temp1 && temp2)
	{
		int data=0;

		/*Add corresponding digits along with carry*/
		data = temp1->data + temp2->data + carry;

		/*Insert data to beginning of result list*/
		if(dl_insert_first(headR,tailR,data%10)==FAILURE)
		{
			return FAILURE;
		}

		/*Calculate carry for next addition*/
		carry = data/10;

		/*Move pointer to previous digits*/
		temp1 = temp1->prev;
		temp2 = temp2->prev;
	}

	/*If carry remains, add it to the beginning*/
	if(carry)
	{
		if(dl_insert_first(headR,tailR,carry)==FAILURE)
		{
			return FAILURE;
		}
	}

	/*Remove leading zeros*/
	remove_zeroes(headR,tailR);

	return SUCCESS;
}


/* signed addition */
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR,Dlist **tailR)
{
	/* If both operands have same sign */
	if(sign1 == sign2)
	{
        /* Set result sign according to common sign of both operands */
		flag = sign1 < 0 ? 1 : 0;

        /* add their absolute values */
		return add_abs(head1,tail1,head2,tail2,headR,tailR);
	}


	/* If both operands have different signs : (bigger magnitude - smaller magnitude), sign of the bigger one */
	
    /* Compare operands to find which operand has greater magnitude */

    /* If the first operand has the greater or equal magnitude */
	if( list_compare(*head1,*head2) == 1)
	{
        /* Set the result sign same as the first operand */
		flag = sign1 < 0 ? 1 : 0;

        /* Subtract the second operand from the first */
		return sub_abs(head1,tail1,head2,tail2,headR,tailR);
	}

    /* If the second operand has the greater magnitude */ 

	/* Set the result sign same as the second operand */
    flag = sign2 < 0 ? 1 : 0;

    /* subtract the first operand from the second */
	return sub_abs(head2,tail2,head1,tail1,headR,tailR);
}