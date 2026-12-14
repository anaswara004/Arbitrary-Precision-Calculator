#include<stdio.h>
#include<string.h>
#include "apc.h"

int flag=0;
int sign1 = 1;
int sign2 = 1;

int main(int argc,char *argv[])
{
	if(argc!=4)
	{
		printf("Invalid Command Line Arguments\n");
		return FAILURE;
	}

	/*Declare the pointers*/
	Dlist *head1=NULL, *tail1=NULL;
    Dlist *head2=NULL, *tail2=NULL; 
    Dlist *headR=NULL,*tailR=NULL;
	
	char operator=argv[2][0];

	if( strlen(argv[2])!=1 || (operator!='+' && operator!='-' && operator!='*' && operator!='/' && operator!='x' && operator!='X'))
	{
		printf("Invalid operator\n");
		return FAILURE;
	}

	if(digit_to_list(&head1,&tail1,&head2,&tail2,argv)==FAILURE)
	{
		printf("ERROR\n");
		return 0;
	}

	switch (operator)
	{
		case '+':
			/* call the function to perform the addition operation */
            if(addition(&head1,&tail1,&head2,&tail2,&headR,&tailR)==FAILURE)
            {
				printf("Error : Addition failed\n");
				return 0;
			}
			print_list(headR);
			break;

		case '-':	
			/* call the function to perform the subtraction operation */
			int ret=list_compare(head1,head2);
			if(ret)
			{
			    if(subtraction(&head1,&tail1,&head2,&tail2,&headR,&tailR)==FAILURE)
				{
				   printf("Error : Subtraction failed\n");
				   return 0;
			    }
				print_list(headR);
			}
			else
			{
				flag=1;
				if(subtraction(&head2,&tail2,&head1,&tail1,&headR,&tailR)==FAILURE)
				{
					printf("Error : Subtraction failed\n");
					return 0;
				}					
                print_list(headR);
				flag=0;
			}
			break;
	
		case 'x':
		case 'X':

			if(sign1!=sign2)
			{
				flag=1;
			}
        	/* call the function to perform the multiplication operation */
			if(multiplication(&head1,&tail1,&head2,&tail2,&headR,&tailR)==FAILURE)
			{
				printf("Error : Multiplication failed\n");
        		return 0;
			}
			print_list(headR);
			flag=0;
			break;

		case '/':	
			/* call the function to perform the division operation */
			if(division(&head1,&tail1,&head2,&tail2,&headR,&tailR)==FAILURE)
			{
				printf("Error : Division failed\n");
				return 0;
			}
			print_list(headR);
			break;
			
        default:
			printf("Invalid Input:-( Try again...\n");
	}

	return 0;
}
