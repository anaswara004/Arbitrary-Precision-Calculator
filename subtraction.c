#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/*Count number of digits in first number*/
	int count1 = 0; 
    Dlist *temp = *head1;
    while(temp)
    {
        count1++;
        temp = temp->next;
    }

	/*Count number of digits in second number*/
	int count2=0;
    temp = *head2;
    while(temp)
    {
        count2++;
        temp = temp->next;
    }

	/*Insert zeros at the beginning of the first number 
	until both numbers have equal number of digits*/
    while(count1 < count2)
    {
        if(dl_insert_first(head1, tail1, 0)==FAILURE)
		{
			return FAILURE;
		}
        count1++;
    }

	/*Insert zeros at the beginning of the second number 
	until both numbers have equal number of digits*/
    while(count2 < count1)
    {
        if(dl_insert_first(head2, tail2, 0)==FAILURE)
		{
			return FAILURE;	
		}
        count2++;
    }

	/*Initialise temp pointers to last nodes*/
	Dlist *temp1=*tail1;
	Dlist *temp2=*tail2;

	/*Initialise borrow with 0*/
	int borrow=0;

	/*Perform subtraction from right to left*/
    while(temp1 && temp2)
    {
		/*Reduce the current digit by one if there is a previous borrow*/
        if(borrow)
		{
			temp1->data=temp1->data-1;
			borrow=0;
		}

		/*Borrow from the next higher digit if required*/
		if(temp1->data < temp2->data)
		{
			temp1->data=temp1->data+10;
			borrow=1;
		}

		/*Subtract the corresponding digits*/
		int data=temp1->data-temp2->data;

		/*Insert data to beginning of result list*/
        if(dl_insert_first(headR, tailR, data) == FAILURE)
        {
            return FAILURE;
        }

		/*Move to previous digits*/
        temp1 = temp1->prev;
        temp2 = temp2->prev;
    }

	/*Remove leading zeros*/
	remove_zeroes(headR,tailR);
   
    return SUCCESS;
}
