#ifndef APC_H
#define APC_H
#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>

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

/*Count length of list*/
int list_length(Dlist *head);

int dl_insert_first(Dlist **head, Dlist **tail, int data);

int dl_insert_last(Dlist **head, Dlist **tail, int data);

int dl_delete_list(Dlist **head, Dlist **tail);

int remove_zeroes(Dlist **headR,Dlist **tailR);

int is_zero(Dlist *head);

int list_compare(Dlist *head1,Dlist *head2);


/*store the operands into the list */
int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[]);


void print_list(Dlist *head);

int add_abs(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

int sub_abs(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);


/*Addition */
int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*subtraction*/
int subtraction(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*Multiplication*/
int multiplication(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*Division */
int division(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

#endif
