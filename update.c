#include "header.h"

int validateInput(const char *, FieldType);
CUST *searchAccount(CUST *);

void updateAccount(CUST *ptr)
{
	char op;
	printf("[1] Update Name\n");
	printf("[2] Update Address\n");
	printf("[3] Update Phone Number\n");
	printf("[4] Update Email\n");
	printf("[5] Update Date of Birth\n");
	printf("[6] Update Account type\n");
	printf("[7] Back to Main Menu\n");
	
	printf("Enter your choice:\n");
	scanf(" %c",&op);
	
	if(op=='7')//case '7'
    return;

	CUST *found=searchAccount(ptr);

	if(found==NULL){
		fprintf(stderr,"Account doesn't exist...\n");
		return;
	}

	switch(op){

		case '1':{
				do{
				printf("Enter the new Name:\n");
				scanf(" %29[^\n]",found->name);
				}while(!validateInput(found->name,FIELD_NAME));
				break;
		}
		case '2':{
				do{
				printf("Enter the new Address:\n");
				scanf(" %99[^\n]",found->address);
				}while(!validateInput(found->address,FIELD_ADDRESS));
				break;
		}
		case '3':{
				do{
				printf("Enter the new phone no.:\n");
				scanf(" %14[^\n]",found->phone);
				}while(!validateInput(found->phone,FIELD_PHONE));
				break;
		}
		case '4':{
				do{
				printf("Enter the new email:\n");
				scanf(" %49[^\n]",found->email);
				}while(!validateInput(found->email,FIELD_EMAIL));
				break;
		}
		case '5':{
				do{
				printf("Enter the new Date of Birth:\n");
				scanf(" %10[^\n]",found->dob);
				}while(!validateInput(found->dob,FIELD_DOB));
				break;
		}
		case '6':{
				int ch1;
				printf("Select new Account type:\n");
				printf("[0] Savings\n");
				printf("[1] Current\n");
				scanf("%d",&ch1);

				if(ch1==0)
    				found->accType=SAVINGS;
				else if(ch1==1)
    				found->accType=CURRENT;
				else{
    				printf("Invalid account type\n");
    				return;
				}
				break;
		}

		default:printf("Invalid option\n");
				break;
	}
	printf("Account details updated successfully!\n");
}
