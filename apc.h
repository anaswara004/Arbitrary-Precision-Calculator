#ifndef APC_H
#define APC_H

#define SUCCESS 0
#define FAILURE -1

/*Doubly linked list node*/
typedef struct node
{
	struct node *prev;
	int data;
	struct node *next;
}Dlist;


/*
flag=1 -> result in headR is negative
sign1  -> sign of first operand
sign2  -> sign of second operand
*/
extern int flag;
extern int sign1;
extern int sign2;

/* Calculate length of list */
int list_length(Dlist *head);

/* Insert a new node at the beginning of the list */
int dl_insert_first(Dlist **head, Dlist **tail, int data);

/* Insert a new node at the end of the list */
int dl_insert_last(Dlist **head, Dlist **tail, int data);

/* Delete all nodes from the list */
int dl_delete_list(Dlist **head, Dlist **tail);

/* Remove leading zeros */
int remove_zeroes(Dlist **headR,Dlist **tailR);

/* Check whether the list is 0 */
int is_zero(Dlist *head);

/* 
  Compare two numbers represented by linked lists
   Returns 1 if the first number is greater than or equal to the second
   Returns 0 if the first number is smaller than the second
*/
int list_compare(Dlist *head1,Dlist *head2);

/* Store the operands into the list */
int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[]);

/* Display linked list */
void print_list(Dlist *head);



/* Perform addition of two positive numbers */
int add_abs(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

/* Perform subtraction of two positive numbers */
int sub_abs(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);



/* Perform addition based on operand signs */
int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/* Perform subtraction based on operand signs */
int subtraction(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/* Multiplication of two numbers */
int multiplication(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/* Division of two numbers */
int division(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

#endif
