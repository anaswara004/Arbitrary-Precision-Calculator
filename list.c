#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include "apc.h"

int list_length(Dlist *head)
{
    int len = 0;
    /* Traverse the list and count the number of nodes */
    while (head)
    {
        len++;
        head = head->next;
    }
    return len;
}


int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    /* Allocate memory for the new node */
    Dlist *new=malloc(sizeof(Dlist));
    if(!new)
    {
        return  FAILURE;
    }
    
    /*Initialise new node*/
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    
    /*If list is empty, update head and tail with new node address*/
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
        return SUCCESS;
    }
    
    /* Link the new node at the end of the list */
    (*tail)->next=new;
    new->prev=*tail;
    *tail=new;
    return SUCCESS;
}


int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    /*Allocate memory for new node*/
    Dlist *new=malloc(sizeof(Dlist));
    if(!new)
    {
        return FAILURE;
    }
    
    /*Initialise new node*/
    new->prev=NULL;
    new->data=data;
    new->next=NULL;
    
    /*If the list is empty, update head and tail with new node address*/
    if(*head==NULL)
    {
     *head=new;
     *tail=new;
     return SUCCESS;
    }
    
    /* Link the new node at the beginning of the list */
    (*head)->prev=new;
    new->next=*head;
    *head=new;
    return SUCCESS;
}


int dl_delete_list(Dlist **head, Dlist **tail)
{
    /* Check whether the list is empty */
    if(*head==NULL)
    return FAILURE;
    
    Dlist *temp=*head;
    
    /* Traverse the list starting from head */
    while(temp!=NULL)
    {
        /*Move head to next node*/
        (*head)=(*head)->next;

        /* Free the current node */
        free(temp);

        /* Move to the next node */
        temp=*head;
    }

    /*Reset tail as NULL*/
    *tail=NULL;
    return SUCCESS;
}


int remove_zeroes(Dlist **headR,Dlist **tailR)
{
    /*Check if list is empty*/
    if(*headR == NULL)
    {
        return FAILURE;
    }

    /* Remove leading zeroes until only one node remains */
    while(*headR != *tailR && (*headR)->data == 0)
    {
        Dlist *temp = *headR;

        /* Update the head pointer to the next node */
        *headR = (*headR)->next;
        (*headR)->prev = NULL;

        /* Free the removed node */
        free(temp);
    }

    return SUCCESS;
}


int is_zero(Dlist *head)
{
    /* Check whether the list contains only a single node with value 0 */
    if(head && head->next==NULL && head->data==0)
    {
        return 1;
    }

    return 0;
}


int list_compare(Dlist *head1, Dlist *head2)
{
    /* Calculate the length of both lists */
    int l1 = list_length(head1);
    int l2 = list_length(head2);

    /* Compare the lengths of both lists */
    if (l1 > l2)
        return 1;

    if (l1 < l2)
        return 0;

    /* If lengths are equal, compare digits from left to right */
    while (head1 && head2)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return 0;

        /* Move to the next node in both lists */
        head1 = head1->next;
        head2 = head2->next;
    }

    /*Both lists are equal*/
    return 1;
}


int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[])
{
    
    int i; 
    int start;

    /*Operand 1*/

    sign1 = 1;
    start = 0;

    /* Check for the sign of the first operand */
    if (argv[1][0] == '-')
    {
        sign1 = -1;
        start = 1;
    }
    else if (argv[1][0] == '+')
    {
        start = 1;
    }

    /* Check whether the operand contains digits after the sign */
    if (argv[1][start] == '\0')
    {
        printf("Invalid operand\n");
        dl_delete_list(head1, tail1);
        dl_delete_list(head2, tail2);
        return FAILURE;
    }

    /* Check whether all characters after sign are digits */
    for (i = start; argv[1][i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)argv[1][i]))
        {
            printf("Invalid operand\n");
            dl_delete_list(head1, tail1);
            dl_delete_list(head2, tail2);
            return FAILURE;
        }
    }

    /* Insert each digit of the first operand into a linked list */
    for (i = start; argv[1][i] != '\0'; i++)
    {
        if (dl_insert_last(head1, tail1, argv[1][i] - '0') == FAILURE)
        {
            printf("Insertion failure\n");
            dl_delete_list(head1, tail1);
            dl_delete_list(head2, tail2);
            return FAILURE;
        }
    }

    /*Remove leading zeros*/
    remove_zeroes(head1, tail1);

    /* zero is positive regardless of its sign */
    if (is_zero(*head1))
        sign1 = 1;   



    /*Second operand*/

    sign2 = 1;
    start = 0;

    /* Check for the sign of the second operand */
    if (argv[3][0] == '-')
    {
        sign2 = -1;
        start = 1;
    }
    else if (argv[3][0] == '+')
    {
        start = 1;
    }


    /* Check whether the operand contains digits after the sign */
    if (argv[3][start] == '\0')
    {
        printf("Invalid operand\n");
        dl_delete_list(head1, tail1);
        dl_delete_list(head2, tail2);
        return FAILURE;
    }

    /* Check whether all characters after sign are digits */
    for (i = start; argv[3][i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)argv[3][i]))
        {
            printf("Invalid operand\n");
            dl_delete_list(head1, tail1);
            dl_delete_list(head2, tail2);
            return FAILURE;
        }
    }

    /* Insert each digit of the second operand into linked list */
    for (i = start; argv[3][i] != '\0'; i++)
    {
        if (dl_insert_last(head2, tail2, argv[3][i] - '0') == FAILURE)
        {
            printf("Insertion failure\n");
            dl_delete_list(head1, tail1);
            dl_delete_list(head2, tail2);
            return FAILURE;
        }
    }

    /*Remove leading zeros*/
    remove_zeroes(head2, tail2);

    /* zero is positive regardless of its sign */
    if (is_zero(*head2))
        sign2 = 1;

    return SUCCESS;
   
}


void print_list(Dlist *head)
{

     /* Print negative sign if the result is negative and not zero */
    if(flag==1 && !is_zero(head))
    {
        printf("-"); 
    }
   
    /* Traverse the list and print each digit */
	while (head)		
	{
		printf("%d", head -> data);
		head = head -> next;
	}
    printf("\n");
}

