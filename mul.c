#include "apc.h"

int multiplication(node *tail1,node *tail2,node **headR,node **tailR){

    node *temp1=tail1;
    node *temp2=tail2;

    node *headR1=NULL,*tailR1=NULL;
    node *headR2=NULL,*tailR2=NULL;
    node *head_AR=NULL,*tail_AR=NULL;

    int count=0;

    while(temp2!=NULL){

        headR2=NULL;
        tailR2=NULL;

        // Insert 0's into the 2nd result list
        for(int i=0;i<count;i++){
            if(insert_first(&headR2,&tailR2,0)==FAILURE){
                goto failure;
            }
        }

        int carry=0;
        temp1=tail1;

        // Inner loop
        while(temp1!=NULL){

            int num1=temp1->data;
            int num2=temp2->data;

            int product=(num1*num2)+carry;

            int res=product%10;
            carry=product/10;

            if(count==0){
                if(insert_first(&headR1,&tailR1,res)==FAILURE){
                    goto failure;
                }
            }
            else{
                if(insert_first(&headR2,&tailR2,res)==FAILURE){
                    goto failure;
                }
            }

            temp1=temp1->prev;
        }

        if(carry>0){

            if(count==0){
                if(insert_first(&headR1,&tailR1,carry)==FAILURE){
                    goto failure;
                }
            }
            else{
                if(insert_first(&headR2,&tailR2,carry)==FAILURE){
                    goto failure;
                }
            }
        }

        if(count>0){

            if(addition(tailR1,tailR2,&head_AR,&tail_AR)==FAILURE){
                goto failure;
            }

            delete_list(&headR1,&tailR1);
            delete_list(&headR2,&tailR2);

            headR1=head_AR;
            tailR1=tail_AR;

            head_AR=NULL;
            tail_AR=NULL;
        }

        count++;
        temp2=temp2->prev;
    }

    *headR=headR1;
    *tailR=tailR1;

    remove_pre_zeros(headR);

    return SUCCESS;

failure:

    delete_list(&headR1,&tailR1);
    delete_list(&headR2,&tailR2);
    delete_list(&head_AR,&tail_AR);

    return FAILURE;
}