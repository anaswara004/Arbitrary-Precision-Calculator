#include<stdlib.h>
#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    /* Declare lists to store the first partial products */
	Dlist *headR1=NULL, *tailR1=NULL;
	Dlist *headR2=NULL, *tailR2=NULL;

    /* Track the position of the current digit in the second operand */
	int count=0;

    /* Initialize pointers to the last digits of both operands */
	Dlist *temp1=*tail1;
	Dlist *temp2=*tail2;

     /* variables for storing the product and carry */
	int data,carry;

    /* Traverse the second operand from right to left */
	while(temp2)
	{
        /* Reset the first operand pointer for each partial product */
		temp1=*tail1;

        /* Initialize carry for the current multiplication */
		carry=0;

        /* Append zeros at the beginning of the partial product according to the current digit position */
		for(int i=0;i<count;i++)
		{
			dl_insert_first(&headR2,&tailR2,0);
		}

        /* Multiply the current digit with each digit of the first operand */
		while(temp1)
		{
            /* Calculate the product of two digits along with the carry */
			data=temp1->data * temp2->data + carry;

            /* Store the unit digit in the appropriate partial product list */
			if(count==0)
			{
				dl_insert_first(&headR1, &tailR1, data%10);
			}
			else
			{
				dl_insert_first(&headR2, &tailR2, data%10);
			}

            /* Calculate the carry for the next multiplication */
			carry=data/10;

            /* Move to the previous digit of the first operand */
			temp1=temp1->prev;
		}

        /* Insert the remaining carry at the beginning of the partial product */
		if(carry)
        {
            if(count == 0)
            {
                dl_insert_first(&headR1, &tailR1, carry);
            }
            else
            {
                dl_insert_first(&headR2, &tailR2, carry);
            }
		}

        /* Add the current partial product to the result */
		if(count!=0)
		{  
			add_abs(&headR1, &tailR1, &headR2, &tailR2, headR, tailR);

            /* Delete the temporary partial product lists */
		    dl_delete_list(&headR1, &tailR1);
		    dl_delete_list(&headR2, &tailR2);

            /* Update the result for the next iteration */
			headR1=*headR;
			tailR1=*tailR;

            /* Reset the result pointers for the next addition */
			*headR=NULL;
			*tailR=NULL;
		}

        /* Move to the next digit of the second operand and increment count */
		temp2=temp2->prev;
		count++;
	}

    /* Remove leading zeros*/
	remove_zeroes(&headR1,&tailR1);
	
    /* Store the final multiplication result to the output list */
	*headR=headR1;
	*tailR=tailR1;
}
