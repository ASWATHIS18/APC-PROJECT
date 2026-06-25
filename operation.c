#include "operation.h"
//insert at last
void insert_at_last(Dlist **head,Dlist **tail,int data){
    Dlist *new=malloc(sizeof(Dlist));
    //validation
    if(new==NULL){
        exit(1);
    }
    //updation
    new->data=data;
    new->next=NULL;
    new->prev=NULL;
    if(*head==NULL){
        *head=*tail=new;
    }
    else{
        (*tail)->next=new;
        new->prev=*tail;
        *tail=new;
    }
}
void insert_at_first(Dlist **head,Dlist **tail,int data){
    // Insert at beginning to maintain correct order
        Dlist *new = malloc(sizeof(Dlist));
        //validation
        if(new==NULL){
          exit(1);
         }
         //updation
        new->data = data;
        new->prev = NULL;
        new->next = *head;
        if (*head!=NULL){ 
            (*head)->prev = new;
        }
        *head = new;
        if (*tail == NULL) 
        {
            *tail = new;
        }

}
//compare numbers
int compare_numbers(Dlist *num1,Dlist *num2){
    //count the number of digits /node in each list
    int len1=0,len2=0;
    Dlist *temp=num1;
    while(temp!=NULL){
        len1++;
        temp=temp->next;
    }
    temp=num2;
     while(temp!=NULL){
        len2++;
        temp=temp->next;
    }
    if(len1>len2){
        return 1;
    }
    if(len1<len2){
        return -1;
    }
    //if length is same check digits
    Dlist *temp1=num1;
    Dlist *temp2=num2;
    while(temp1!=NULL&&temp2!=NULL){
        if(temp1->data>temp2->data){
            return 1;
        }
        if(temp1->data<temp2->data){
            return -1;
        }
        temp1=temp1->next;
        temp2=temp2->next;
    }
    return 0;//if equal

}
//create number fron string
Dlist* create_number(char *str,Dlist **tail){
    Dlist *head=NULL;
    *tail=NULL;
    for(int i=0;str[i]!='\0';i++){
        insert_at_last(&head,tail,str[i]-'0');
    }
    return head;
}
//Display numbmer
void display_number(Dlist *head,int is_negetive){
    if(is_negetive){
        printf("-");
    }
    Dlist *temp=head;
    while(temp!=NULL){
        printf("%d",temp->data);
        temp=temp->next;
    }
    printf("\n");
}
//free memory
void free_number(Dlist *head){
    Dlist *temp;
    while(head){
        temp=head;
        head=head->next;
        free(temp);
    }
}
//adding
Dlist* add_numbers(Dlist *num1, Dlist *num2) {
    Dlist *temp1 = num1;
    Dlist *temp2 = num2;
    int data, carry = 0;

    // Move to last node of each number
    while (temp1!=NULL && temp1->next!=NULL) 
    {
        temp1 = temp1->next;
    }
    while (temp2!=NULL && temp2->next!=NULL)
    {
        temp2 = temp2->next;
    }

    Dlist *headR = NULL, *tailR = NULL;

    // Traverse from tail to head
    while (temp1 != NULL || temp2 != NULL) {
        int digit1 = (temp1 != NULL) ? temp1->data : 0;
        int digit2 = (temp2 != NULL) ? temp2->data : 0;
        data = digit1 + digit2 + carry;
        carry = data / 10;
        data = data % 10;

        insert_at_first(&headR,&tailR,data);

        if (temp1 != NULL){ 
            temp1 = temp1->prev;
        }
        if (temp2 != NULL) {
            temp2 = temp2->prev;
        }
    }

    //  Handle leftover carry after loop
    if (carry > 0) {
         insert_at_first(&headR,&tailR,carry);
}

    return headR;
}

// subtraction
Dlist* subtract_numbers(Dlist *num1, Dlist *num2,int *is_negetive)
{
    *is_negetive=0;
    if (!num1 || !num2){
        return NULL;
    }
    int cmp_num=compare_numbers(num1,num2);
    
    if(cmp_num==0){
        Dlist *tail=NULL;
        return create_number("0",&tail);//cause result is zero

    }
    
    
    if(cmp_num<0){
        Dlist *temp=num1;
        num1=num2;
        num2=temp;
        
        *is_negetive=1;
    }
    // Move both to their tails (LSB)
    Dlist *temp1 = num1;
    while (temp1!=NULL && temp1->next!=NULL)
        temp1 = temp1->next;

    Dlist *temp2 = num2;
    while (temp2!=NULL&& temp2->next!=NULL)
        temp2 = temp2->next;

    Dlist *headR = NULL;
    Dlist *tailR = NULL;
    int borrow = 0;

    // Traverse from least significant to most
    while (temp1 != NULL || temp2 != NULL)
    {
        int digit1 = (temp1 != NULL) ? temp1->data : 0;
        int digit2 = (temp2 != NULL) ? temp2->data : 0;

        int s_data = digit1 - digit2 - borrow;

        if (s_data < 0)
        {
            s_data += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_at_first(&headR,&tailR,s_data);
        if (temp1 != NULL)
            temp1 = temp1->prev;
        if (temp2 != NULL)
            temp2 = temp2->prev;
    }

   //Remove leading zeros in reverse-order result
   while(headR !=NULL && headR->data==0 && headR->next!=NULL){
    Dlist *temp=headR;
    headR=headR->next;
    headR->prev=NULL;
    free(temp);
   }
   
    return headR;
}
int is_zero(Dlist *num){
    if(num==NULL){
        return 1;
    }
    if(num->data==0 &&num->next==NULL){
        return 1;
    }
    return 0;
}
//multiplication
Dlist* multiply_numbers(Dlist *num1,Dlist *num2){
    if(is_zero(num1) || is_zero(num2)){
        Dlist *tail=NULL;
        return create_number("0",&tail);
    }

    Dlist *headR1=NULL, *tailR1=NULL; // running result
    Dlist *headR2=NULL, *tailR2=NULL; // single multiplication row

    // Move temp1 to last node (LSB)
    Dlist *temp1=num1;
    while(temp1!=NULL && temp1->next!=NULL)
        temp1=temp1->next;

    int zeros1=0; // outer loop position shift

    while(temp1!=NULL){
        // Build single row
        Dlist *temp2=num2;
        while(temp2!=NULL && temp2->next!=NULL)
            temp2=temp2->next;

        headR2=tailR2=NULL;
        int carry=0;

        while(temp2!=NULL){
            int mul=temp1->data * temp2->data + carry;
            carry=mul/10;
            mul=mul%10;

            insert_at_first(&headR2,&tailR2,mul);
            temp2=temp2->prev;
        }

        if(carry>0)
            insert_at_first(&headR2,&tailR2,carry);

        // Add zeros for positional shift
        for(int i=0;i<zeros1;i++)
            insert_at_last(&headR2,&tailR2,0);

        // Add current row to running result
        if(headR1==NULL){
            headR1=headR2;
            tailR1=tailR2;
        } else {
            Dlist *temp=headR1;
            headR1=add_numbers(headR1, headR2);
            free_number(temp); // free old result
            free_number(headR2); // free current row
        }

        zeros1++;
        temp1=temp1->prev;
    }

    return headR1;
}

//for deleting the list
int delete_list(Dlist **head){
    if(head==NULL||*head==NULL){
        return 0;
    }
    Dlist *temp=*head;
    Dlist *next=NULL;//to store next node
    while(temp!=NULL){
        next=temp->next;
        free(temp);
        temp=next;
    }
    //set head
    *head=NULL;
    return 1;
}

//dividing
Dlist* divide_numbers(Dlist *num1, Dlist *num2){
   if(is_zero(num2)){
        //printf("Division by zero not possible");
        return NULL;
    }
    if(is_zero(num1)){
        Dlist *tail=NULL;
        return create_number("0",&tail);//cause result is zero

    }
    int cmp_num=compare_numbers(num1,num2);
    if(cmp_num==0){
        Dlist *tail=NULL;
        return create_number("1",&tail);//because num/num=1;
    }
    else if(cmp_num<0){
        Dlist *tail=NULL;
        return create_number("0",&tail);//cause result is zero
    }
    else{
        int count=0;
        Dlist *temp=num1;//store a copy before deleting
        int is_negetive=0;
        Dlist *headR=NULL;
        Dlist *tailR=NULL;
        //calling subraction function until list1<list2
        while(compare_numbers(temp,num2)>=0){
            headR=tailR=NULL;//reset result list everytime
            headR=subtract_numbers(temp,num2,&is_negetive);//creates new node everytime
            
            //delete num1 and update headR values
            if(temp!=num1){
                 delete_list(&temp);
            }
            temp=headR;
            count++;

            
        }
        //convert count to string
        char str[20];
        sprintf(str,"%d",count);
        Dlist *tail=NULL;
        return create_number(str,&tail);
        


    }
    
}