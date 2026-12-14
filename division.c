#include<stdio.h>
#include "apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    /* Pointers for storing the partial remainder */
	Dlist *head3=NULL, *tail3=NULL;

    /* Pointers for storing the result of each subtraction */
	Dlist *headSub=NULL, *tailSub=NULL;
	Dlist *temp=*head1;
	int count;

    /* Check whether the divisor is zero */
	if(is_zero(*head2))
	{
		printf("Error : Division by zero is not possible\n");
		return FAILURE;
	}

    /* sign of the quotient */
	flag = (sign1 != sign2) ? 1 : 0;         


    /* Traverse dividend digit by digit */
	while(temp!=NULL)
	{
        /* Initialize the quotient digit count */
		count=0;

		/* bring down the next digit of dividend to partial remainder */
		if(dl_insert_last(&head3, &tail3, temp->data)==FAILURE)
			return FAILURE;

        /* Remove leading zeros */
		remove_zeroes(&head3, &tail3);

        /* If the partial remainder is smaller than the divisor, insert zero to the quotient and move to the next dividend digit */
		if(list_compare(head3,*head2) == 0)
		{
			if(dl_insert_last(headR,tailR,0)==FAILURE)
				return FAILURE;
			temp=temp->next;
			continue;
		}

        /* subtract divisor from partial remainder, until remainder becomes smaller than divisor */
		while(list_compare(head3,*head2) == 1)
		{
            /* Reset the subtraction result list */
			headSub = NULL;
			tailSub = NULL;

            /* Subtract the divisor from the current partial remainder */
			if(sub_abs(&head3,&tail3,head2,tail2,&headSub,&tailSub)==FAILURE)
				return FAILURE;

            /* Increment the quotient digit count after each subtraction */
			count++;

            /* Delete the previous partial remainder list */
			dl_delete_list(&head3,&tail3);

            /* Update the partial remainder with the subtraction result */
			head3=headSub;
			tail3=tailSub;
		}

        /* Insert the calculated quotient digit to the result list */
		if(dl_insert_last(headR,tailR,count)==FAILURE)
			return FAILURE;

        /* Move to the next digit of the dividend */
		temp=temp->next;
	}

    /* Remove leading zeros */
	remove_zeroes(headR,tailR);

    /* Delete partial remainder list */
	dl_delete_list(&head3,&tail3);
	return SUCCESS;
}