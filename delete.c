#include "header.h"

CUST *searchAccount(CUST *);

void deleteAccount(CUST **ptr)
{

	if((*ptr)==NULL){
		fprintf(stderr,"No accounts created yet...\n");
		return;
	}

	CUST *found=searchAccount(*ptr);

	if(found==NULL){
		fprintf(stderr,"This particular Account Number doesnt exist in Database...\n");
		return;
	}

	char op;
	printf("Are you sure you wanna delete this record?(y/n)\n");
	scanf(" %c",&op);

	if(op=='n' || op=='N')
		return;
	else if(op=='y' || op=='Y'){
	
		CUST *temp=(*ptr),*prev=NULL;

		while(temp!=NULL){
			if(temp->accountNumber==found->accountNumber){
				if(temp==(*ptr)){
					(*ptr)=(*ptr)->next;
				}else{
					prev->next=temp->next;
				}
				
				TRAN *t=temp->transHead;

				while(t!=NULL){
    				TRAN *del=t;
    				t=t->next;
    				free(del);
				}

				free(temp);
				printf("Successfuly deleted the account!\n");
				return;
			}else{
			prev=temp;
			temp=temp->next;
			}
		}
	printf("No data found in the list...\n");
	}
	else
		printf("Invalid option\n");
}
