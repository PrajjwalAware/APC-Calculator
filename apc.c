#include "apc.h"

// Basic operations on DLL

int insert_first(node **head,node **tail,int data){
    node *newnode=malloc(sizeof(node));

    if(newnode==NULL){
        return FAILURE;
    }

    newnode->data=data;
    newnode->prev=NULL;
    newnode->next=NULL;

    if(*head==NULL){
        *head=newnode;
        *tail=newnode;
        return SUCCESS;
    }

    newnode->next=*head;
    (*head)->prev=newnode;
    *head=newnode;

    return SUCCESS;
}

int insert_last(node **head,node **tail,int data){
    node *newnode=malloc(sizeof(node));

    if(newnode==NULL){
        return FAILURE;
    }

    newnode->data=data;
    newnode->prev=NULL;
    newnode->next=NULL;

    if(*head==NULL){
        *head=newnode;
        *tail=newnode;
        return SUCCESS;
    }

    (*tail)->next=newnode;
    newnode->prev=*tail;
    *tail=newnode;

    return SUCCESS;
}

int delete_list(node **head,node **tail){
    node *temp=*head;

    while(temp!=NULL){
        node *next=temp->next;
        free(temp);
        temp=next;
    }

    *head=NULL;
    *tail=NULL;

    return SUCCESS;
}

void print_list(node *head){
    node *temp=head;

    while(temp!=NULL){
        printf("%d",temp->data);
        temp=temp->next;
    }
}

// Validation

int is_number(char *str){
    int i=0;

    if(str==NULL || str[0]=='\0'){
        return FAILURE;
    }

    if(str[i]=='-' || str[i]=='+'){
        i++;
    }

    if(str[i]=='\0'){
        return FAILURE;
    }

    while(str[i]!='\0'){
        if(str[i]<'0' || str[i]>'9'){
            return FAILURE;
        }
        i++;
    }

    return SUCCESS;
}

int is_operator(char *str){
    if(str==NULL || strlen(str)!=1){
        return FAILURE;
    }

    if(str[0]=='+' || str[0]=='-' ||
       str[0]=='x' || str[0]=='X' ||
       str[0]=='/'){
        return SUCCESS;
    }

    return FAILURE;
}

int is_zero(char *str){
    int i=0;

    if(str==NULL || str[0]=='\0'){
        return FAILURE;
    }

    if(str[0]=='-' || str[0]=='+'){
        i++;
    }

    if(str[i]=='\0'){
        return FAILURE;
    }

    while(str[i]!='\0'){
        if(str[i]!='0'){
            return FAILURE;
        }
        i++;
    }

    return SUCCESS;
}

int cla_validation(int argc,char *argv[]){

    if(argc==1){
        printf(COLOR_PINK "Please enter two numbers with operator.\n");
        printf("Example: apc.exe 12344 + 56789\n" COLOR_RESET);
        return FAILURE;
    }

    if(argc>4){
        printf(COLOR_PINK "Too many arguments passed.\n");
        printf("Example: apc.exe 12344 + 56789\n" COLOR_RESET);
        return FAILURE;
    }

    if(argc==2){
        printf(COLOR_PINK "Insufficient arguments passed.\n");

        if(is_number(argv[1])){
            printf("Operator and number2 are missing.\n" COLOR_RESET);
        }
        else if(is_operator(argv[1])){
            printf("Number1 and number2 are missing.\n" COLOR_RESET);
        }
        else{
            printf("Invalid number1 or argument.\n" COLOR_RESET);
        }

        return FAILURE;
    }

    if(argc==3){
        printf(COLOR_PINK "Insufficient arguments passed.\n");

        if(is_number(argv[1]) && is_operator(argv[2])){
            printf("Number2 is missing.\n" COLOR_RESET);
        }
        else if(is_number(argv[1]) && is_number(argv[2])){
            printf("Operator is missing.\n" COLOR_RESET);
        }
        else if(is_operator(argv[1])){
            printf("Number1 is missing.\n" COLOR_RESET);
        }
        else{
            printf("Invalid arguments.\n" COLOR_RESET);
        }

        return FAILURE;
    }

    if(!is_number(argv[1])){
        printf(COLOR_PINK "Invalid number1. Please enter a valid integer.\n" COLOR_RESET);
        return FAILURE;
    }

    if(!is_operator(argv[2])){
        printf(COLOR_PINK "Invalid operator. Use +, -, x, X, or /.\n" COLOR_RESET);
        return FAILURE;
    }

    if(!is_number(argv[3])){
        printf(COLOR_PINK "Invalid number2. Please enter a valid integer.\n" COLOR_RESET);
        return FAILURE;
    }

    // Check division by zero
    if(argv[2][0]=='/' && is_zero(argv[3])){
        printf(COLOR_PINK "Error: Division by zero is undefined.\n" COLOR_RESET);
        return FAILURE;
    }

    return SUCCESS;
}

// Create 2 lists of operands

int create_list(char *opr,node **head,node **tail){
    int i=0;

    if(opr[0]=='-' || opr[0]=='+'){
        i++;
    }

    while(opr[i]!='\0'){
        if(insert_last(head,tail,opr[i]-'0')==FAILURE){
            delete_list(head,tail);
            return FAILURE;
        }

        i++;
    }

    return SUCCESS;
}

// Utility functions

int list_len(node *head){
    int count=0;

    while(head!=NULL){
        count++;
        head=head->next;
    }

    return count;
}

void remove_pre_zeros(node **head){
    if(head==NULL || *head==NULL){
        return;
    }

    while((*head)->data==0 && (*head)->next!=NULL){
        node *temp=*head;

        *head=(*head)->next;
        (*head)->prev=NULL;

        free(temp);
    }
}

int compare_list(node *head1,node *head2){
    int len1=list_len(head1);
    int len2=list_len(head2);

    if(len1>len2){
        return OPERAND1;
    }

    if(len1<len2){
        return OPERAND2;
    }

    while(head1!=NULL && head2!=NULL){
        if(head1->data>head2->data){
            return OPERAND1;
        }

        if(head1->data<head2->data){
            return OPERAND2;
        }

        head1=head1->next;
        head2=head2->next;
    }

    return SAME;
}