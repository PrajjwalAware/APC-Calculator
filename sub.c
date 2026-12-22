#include "apc.h"

int subtraction(node *tail1,node *tail2,node **headR,node **tailR){

    node *temp1=tail1;
    node *temp2=tail2;

    int num1=0,num2=0;
    int sub=0;
    int borrow_flag=0;

    while(temp1!=NULL || temp2!=NULL){

        num1=0;
        num2=0;

        if(temp1!=NULL){
            num1=temp1->data;
        }

        if(temp2!=NULL){
            num2=temp2->data;
        }

        if(borrow_flag==1){
            num1=num1-1;
        }

        if(num1<num2){
            num1=num1+10;
            borrow_flag=1;
        }
        else{
            borrow_flag=0;
        }

        sub=num1-num2;

        if(insert_first(headR,tailR,sub)==FAILURE){
            delete_list(headR,tailR);
            return FAILURE;
        }

        if(temp1!=NULL){
            temp1=temp1->prev;
        }

        if(temp2!=NULL){
            temp2=temp2->prev;
        }
    }

    remove_pre_zeros(headR);

    return SUCCESS;
}