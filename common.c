#include "apc.h"

int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));
    if(!new)
    {
        return  FAILURE;
    }
    
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
        return SUCCESS;
    }
    
    (*tail)->next=new;
    new->prev=*tail;
    *tail=new;
    return SUCCESS;
}

int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[])
{
    if(argv[1][0] == '-')
    {
       sign1 = -1;
       argv[1]++;
    }
    else if(argv[1][0] == '+')
    {
       argv[1]++;
    }

    if(argv[3][0] == '-')
    {
      sign2 = -1;
      argv[3]++;
    }
    else if(argv[3][0] == '+')
    {
       argv[3]++;
    }


	char *str1=argv[1];
	int i=0,data;
    
	while(str1[i])
	{
        if(!isdigit(str1[i]))
        {
            printf("Invalid operand\n");
            return FAILURE;
        }
		data=str1[i]-'0';

		if(dl_insert_last(head1, tail1, data)==FAILURE)
		{
			printf("INFO : Insertion Failure\n");
            return FAILURE;
		}
		i++;
	}


	char *str2=argv[3];
	i=0;
    
	while(str2[i])
	{
        if(!isdigit(str2[i]))
        {
            printf("Invalid operand\n");
            return FAILURE;
        }
		data=str2[i]-'0';


		if(dl_insert_last(head2, tail2, data)==FAILURE)
		{
			printf("INFO : Insertion Failure\n");
            return FAILURE;
		}
		i++;
	}
    return SUCCESS;
}

int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new=malloc(sizeof(Dlist));
    if(!new)
    {
        return FAILURE;
    }
    
    new->prev=NULL;
    new->data=data;
    new->next=NULL;
    
    if(*head==NULL)
    {
     *head=new;
     *tail=new;
     return SUCCESS;
    }
    
    (*head)->prev=new;
    new->next=*head;
    *head=new;
    return SUCCESS;
}

void print_list(Dlist *head)
{
    if(flag==1)
    {
        printf("-"); 
    }
   
	while (head)		
	{
		printf("%d", head -> data);
		head = head -> next;
	}
    printf("\n");
}

int remove_zeroes(Dlist **headR,Dlist **tailR)
{
      if(*headR == NULL)
    {
        return FAILURE;
    }

    while(*headR != *tailR && (*headR)->data == 0)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    return SUCCESS;
}

int list_compare(Dlist *head1, Dlist *head2)
{
	int count1 = 0; 
    Dlist *temp=head1;
    while(temp)
    {
        count1++;
        temp = temp->next;
    }

	int count2=0;
    temp=head2;
    while(temp)
    {
        count2++;
        temp = temp->next;
    }

    if(count1 > count2)
    {
        return 1;
    }
    else if(count1 < count2)
    {
        return 0;
    }
    else if(count1 == count2)
    {

        while(head1 && head2)
        {
            if(head1->data > head2->data)
            {
                return 1;
            }
            else if(head1->data < head2->data)
            {
                return 0;
            }
            else 
            {
                head1=head1->next;
                head2=head2->next;
            }
        }
    }
    return 0;
}



int dl_delete_list(Dlist **head, Dlist **tail)
{
    if(*head==NULL)
    return FAILURE;
    
    Dlist *temp=*head;
    
    while(temp!=NULL)
    {
        (*head)=(*head)->next;
        free(temp);
        temp=*head;
    }
    return SUCCESS;
}
