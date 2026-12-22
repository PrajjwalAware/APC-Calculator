/*
Author:Prajjwal M. Aware 
Project Name : APC Calculator
Guide:Pravin sir
Project Based On DSA Module
*/

#include "apc.h"

int main(int argc,char *argv[]){

    // Validation
    if(cla_validation(argc,argv)==FAILURE){
        return FAILURE;
    }

    node *head1=NULL,*tail1=NULL;
    node *head2=NULL,*tail2=NULL;
    node *headR=NULL,*tailR=NULL;

    int sign1=1;
    int sign2=1;
    int result_sign=1;
    int status=FAILURE;

    // Determine operand signs
    if(argv[1][0]=='-'){
        sign1=-1;
    }

    if(argv[3][0]=='-'){
        sign2=-1;
    }

    // Create 2 lists of operands
    if(create_list(argv[1],&head1,&tail1)==FAILURE){
        goto cleanup;
    }

    if(create_list(argv[3],&head2,&tail2)==FAILURE){
        goto cleanup;
    }

    // Remove pre zeros
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    // Treat negative zero as zero
    if(head1!=NULL && head1->data==0 && head1->next==NULL){
        sign1=1;
    }

    if(head2!=NULL && head2->data==0 && head2->next==NULL){
        sign2=1;
    }

    printf(COLOR_GREEN "Number1: " COLOR_RESET COLOR_BLUE);
    if(sign1==-1){
        printf("-");
    }
    print_list(head1);
    printf(COLOR_RESET "\n");

    printf(COLOR_GREEN "Operator: " COLOR_RESET COLOR_YELLOW "%s" COLOR_RESET "\n",argv[2]);

    printf(COLOR_GREEN "Number2: " COLOR_RESET COLOR_BLUE);
    if(sign2==-1){
        printf("-");
    }
    print_list(head2);
    printf(COLOR_RESET "\n");

    printf("\n");

    switch(argv[2][0]){

        case '+':{

            if(sign1==sign2){

                result_sign=sign1;

                status=addition(tail1,tail2,&headR,&tailR);
            }
            else{

                int compare=compare_list(head1,head2);

                if(compare==SAME){

                    if(insert_first(&headR,&tailR,0)==FAILURE){
                        goto cleanup;
                    }

                    result_sign=1;
                    status=SUCCESS;
                }
                else if(compare==OPERAND1){

                    result_sign=sign1;

                    status=subtraction(tail1,tail2,&headR,&tailR);
                }
                else{

                    result_sign=sign2;

                    status=subtraction(tail2,tail1,&headR,&tailR);
                }
            }

            break;
        }

        case '-':{

            // Reverse the sign of the second operand
            sign2=-sign2;

            if(sign1==sign2){

                result_sign=sign1;

                status=addition(tail1,tail2,&headR,&tailR);
            }
            else{

                int compare=compare_list(head1,head2);

                if(compare==SAME){

                    if(insert_first(&headR,&tailR,0)==FAILURE){
                        goto cleanup;
                    }

                    result_sign=1;
                    status=SUCCESS;
                }
                else if(compare==OPERAND1){

                    result_sign=sign1;

                    status=subtraction(tail1,tail2,&headR,&tailR);
                }
                else{

                    result_sign=sign2;

                    status=subtraction(tail2,tail1,&headR,&tailR);
                }
            }

            break;
        }

        case 'x':
        case 'X':{

            result_sign=sign1*sign2;

            status=multiplication(tail1,tail2,&headR,&tailR);

            break;
        }

        case '/':{

            result_sign=sign1*sign2;

            status=division(head1,head2,&headR,&tailR);

            break;
        }

        default:{

            printf(COLOR_PINK "Invalid operator.\n" COLOR_RESET);

            goto cleanup;
        }
    }

    if(status==FAILURE){
        printf(COLOR_PINK "Arithmetic operation failed.\n" COLOR_RESET);
        goto cleanup;
    }

    remove_pre_zeros(&headR);

    // Do not print negative sign for zero
    if(headR!=NULL && headR->data==0 && headR->next==NULL){
        result_sign=1;
    }

    printf(COLOR_GREEN "Result: " COLOR_RESET COLOR_BLUE);

    if(result_sign==-1){
        printf("-");
    }

    print_list(headR);
    printf(COLOR_RESET "\n");

cleanup:

    delete_list(&head1,&tail1);
    delete_list(&head2,&tail2);
    delete_list(&headR,&tailR);

    return status==SUCCESS ? SUCCESS : FAILURE;
}
