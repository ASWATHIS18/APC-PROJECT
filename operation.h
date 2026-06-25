#ifndef OPERATION_H
#define OPERATION_H
#include<stdio.h>
#include<stdlib.h>

//creating node for doubly linked list
typedef struct node{
    int data;
    struct node *prev;
    struct node *next;
}Dlist;
//inserting a digit at the end
void insert_at_last(Dlist **head,Dlist **tail,int data);
//insert the redult ath the begingig
void insert_at_first(Dlist **head,Dlist **tail,int data);
//create number from string
Dlist* create_number(char *str,Dlist **tail);
//Display number
void display_number(Dlist *head,int is_negetive);
//free memory
void free_number(Dlist *head);
//arithmetic operations
Dlist* add_numbers(Dlist *num1, Dlist *num2);
Dlist* subtract_numbers(Dlist *num1, Dlist *num2,int *is_negetive);
Dlist* multiply_numbers(Dlist *num1, Dlist *num2);
Dlist* divide_numbers(Dlist *num1, Dlist *num2);
#endif