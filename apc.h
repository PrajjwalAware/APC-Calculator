#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SUCCESS 1
#define FAILURE 0

#define SAME 0
#define OPERAND1 1
#define OPERAND2 2

// ANSI terminal color codes
#define COLOR_RESET  "\033[0m"
#define COLOR_BLUE   "\033[1;34m"
#define COLOR_YELLOW "\033[1;33m"
#define COLOR_PINK   "\033[1;95m"
#define COLOR_GREEN  "\033[1;32m"

typedef struct node{
    struct node *prev;
    int data;
    struct node *next;
}node;

// Basic operations on DLL
int insert_first(node **head,node **tail,int data);
int insert_last(node **head,node **tail,int data);
int delete_list(node **head,node **tail);
void print_list(node *head);

// Validation
int cla_validation(int argc,char *argv[]);
int is_number(char *str);
int is_operator(char *str);
int is_zero(char *str);

// Create 2 lists of operands
int create_list(char *opr,node **head,node **tail);

// Arithmetic operations
int addition(node *tail1,node *tail2,node **headR,node **tailR);
int subtraction(node *tail1,node *tail2,node **headR,node **tailR);
int multiplication(node *tail1,node *tail2,node **headR,node **tailR);
int division(node *head1,node *head2,node **headR,node **tailR);

// Utility functions
int compare_list(node *head1,node *head2);
int list_len(node *head);
void remove_pre_zeros(node **head);

#endif