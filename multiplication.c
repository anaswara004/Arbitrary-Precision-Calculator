#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	Dlist *headR1=NULL, *tailR1=NULL;
	Dlist *headR2=NULL, *tailR2=NULL;

	int count=0;

	Dlist *temp1=*tail1;
	Dlist *temp2=*tail2;

	int data,carry;

	while(temp2)
	{
		temp1=*tail1;
		carry=0;
		for(int i=0;i<count;i++)
		{
			dl_insert_first(&headR2,&tailR2,0);
		}

		while(temp1)
		{
			data=temp1->data * temp2->data + carry;

			if(count==0)
			{
				dl_insert_first(&headR1, &tailR1, data%10);
			}
			else
			{
				dl_insert_first(&headR2, &tailR2, data%10);
			}

			carry=data/10;

			temp1=temp1->prev;
		}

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

		if(count!=0)
		{  
			addition(&headR1, &tailR1, &headR2, &tailR2, headR, tailR);
		    dl_delete_list(&headR1, &tailR1);
		    dl_delete_list(&headR2, &tailR2);
			headR1=*headR;
			tailR1=*tailR;
			*headR=NULL;
			*tailR=NULL;
		}

		temp2=temp2->prev;
		count++;
	}

	remove_zeroes(&headR1,&tailR1);
	
	*headR=headR1;
	*tailR=tailR1;
}
