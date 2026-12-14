#include "apc.h"

/*
 * Division using the original algorithm:
 *   bring down one digit of the dividend into head3 (the running remainder),
 *   subtract the divisor repeatedly, count the subtractions -> one quotient digit.
 * The quotient is truncated; flag is set when the quotient is negative.
 */
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	(void)tail1;
	Dlist *head3=NULL, *tail3=NULL;          /* running remainder */
	Dlist *headSub=NULL, *tailSub=NULL;      /* result of one subtraction */
	Dlist *temp=*head1;
	int count;

	/* division by zero */
	if(is_zero(*head2))
	{
		printf("Division by zero is not possible\n");
		return FAILURE;
	}

	flag = (sign1 != sign2) ? 1 : 0;         /* sign of the quotient */

	while(temp!=NULL)
	{
		count=0;

		/* bring down the next digit */
		if(dl_insert_last(&head3, &tail3, temp->data)==FAILURE)
			return FAILURE;

		remove_zeroes(&head3, &tail3);

		if(list_compare(head3,*head2) == 0)
		{
			if(dl_insert_last(headR,tailR,0)==FAILURE)
				return FAILURE;
			temp=temp->next;
			continue;
		}

		while(list_compare(head3,*head2) == 1)
		{
			headSub = NULL;
			tailSub = NULL;

			if(sub_abs(&head3,&tail3,head2,tail2,&headSub,&tailSub)==FAILURE)
				return FAILURE;
			count++;

			dl_delete_list(&head3,&tail3);
			head3=headSub;
			tail3=tailSub;
		}

		if(dl_insert_last(headR,tailR,count)==FAILURE)
			return FAILURE;

		temp=temp->next;
	}

	remove_zeroes(headR,tailR);
	dl_delete_list(&head3,&tail3);
	return SUCCESS;
}