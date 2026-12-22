#include "apc.h"

int division(node *head1,node *head2,node **headR,node **tailR){

    if(head1==NULL || head2==NULL || headR==NULL || tailR==NULL){
        return FAILURE;
    }

    // Check division by zero
    if(head2->data==0 && head2->next==NULL){
        printf(COLOR_PINK "Error: Division by zero is undefined.\n" COLOR_RESET);
        return FAILURE;
    }

    node *temp=head1;

    node *tail2=head2;

    while(tail2->next!=NULL){
        tail2=tail2->next;
    }

    node *head_OPR1=NULL,*tail_OPR1=NULL;
    node *head_SR=NULL,*tail_SR=NULL;

    int sub_count=0;

    // Process remaining dividend digits
    while(temp!=NULL){

        if(insert_last(&head_OPR1,&tail_OPR1,temp->data)==FAILURE){
            goto failure;
        }

        remove_pre_zeros(&head_OPR1);

        sub_count=0;

        while(compare_list(head_OPR1,head2)==OPERAND1 ||
              compare_list(head_OPR1,head2)==SAME){

            if(subtraction(tail_OPR1,tail2,&head_SR,&tail_SR)==FAILURE){
                goto failure;
            }

            sub_count++;

            delete_list(&head_OPR1,&tail_OPR1);

            head_OPR1=head_SR;
            tail_OPR1=tail_SR;

            head_SR=NULL;
            tail_SR=NULL;

            remove_pre_zeros(&head_OPR1);
        }

        if(insert_last(headR,tailR,sub_count)==FAILURE){
            goto failure;
        }

        temp=temp->next;
    }

    remove_pre_zeros(headR);

    delete_list(&head_OPR1,&tail_OPR1);

    return SUCCESS;

failure:

    delete_list(&head_OPR1,&tail_OPR1);
    delete_list(&head_SR,&tail_SR);
    delete_list(headR,tailR);

    return FAILURE;
}