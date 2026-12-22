#include "apc.h"

int addition(node *tail1,node *tail2,node **headR,node **tailR){

    node *temp1=tail1;
    node *temp2=tail2;

    int num1=0,num2=0;
    int sum=0;
    int carry=0;

    while(temp1!=NULL || temp2!=NULL || carry!=0){

        num1=0;
        num2=0;

        if(temp1!=NULL){
            num1=temp1->data;
            temp1=temp1->prev;
        }

        if(temp2!=NULL){
            num2=temp2->data;
            temp2=temp2->prev;
        }

        sum=num1+num2+carry;
        carry=sum/10;

        if(insert_first(headR,tailR,sum%10)==FAILURE){
            delete_list(headR,tailR);
            return FAILURE;
        }
    }

    remove_pre_zeros(headR);

    return SUCCESS;
}