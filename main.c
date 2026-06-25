#include "operation.h"
#include<string.h>
#include<stdlib.h>
int main(int argc,char *argv[]){
    if(argc!=2){
        printf("Usage %s <operation>\n",argv[0]);
        return 1;
    }
    char *input=argv[1];
    int i=0;
    char operator;
    //find operator
    while(input[i] && !strchr("+-x/",input[i])){
        i++;
    }
    if(!input[i]){
        printf("Invalid operation\n");
        return 1;
    }
    operator=input[i];
    input[i]='\0';//split string
    char *op2_str=&input[i+1];
    Dlist *num1_tail=NULL,*num2_tail=NULL;
    Dlist *num1=create_number(input,&num1_tail);//num1
    Dlist *num2=create_number(op2_str,&num2_tail);//num2
    Dlist *result=NULL;//result list
    int is_negetive=0;//flag for negetive
    //call arithmetic operations
    switch(operator){
        case '+':
        result=add_numbers(num1,num2);
        break;
        case '-':
        result=subtract_numbers(num1,num2,&is_negetive);
        break;
       case 'x':
        result= multiply_numbers(num1,num2);
        break;
        
        case '/':
        result=divide_numbers(num1,num2);
        if(!result){
            printf("dividion not possible");
        }
        
        break;
        default:
        printf("Invalid operator\n");
        break;
    }
    
    
    if(result){
        printf("Result: ");
        display_number(result,is_negetive);
    }
    printf("\n");
    //free memory
    free_number(num1);
    free_number(num2);
    free_number(result);
    return 0;

}