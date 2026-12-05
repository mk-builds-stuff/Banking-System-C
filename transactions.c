#include "header.h"

int createTransaction(CUST *,CUST *,TransType);

void deposit(CUST *ptr)
{
	if(ptr==NULL){
		fprintf(stderr,"No accounts available yet...\n");
		return;
	}

	CUST *found=searchAccount(ptr);
	if(found==NULL){
		fprintf(stderr,"No such account. Deposit is not possible...\n");
		return;
	}

	int res=createTransaction(found,ptr,DEPOSIT);
	if(res==0){
		fprintf(stderr,"Deposit has failed...\n");
		return;
	}
	
	printf("Successfully Deposited the money!\n");
	printf("Current Balance: %lf\n",found->balance);
}

void withdraw(CUST *ptr)
{
	if(ptr==NULL){
		fprintf(stderr,"No accounts available yet...\n");
		return;
	}

	CUST *found=searchAccount(ptr);
	if(found==NULL){
		fprintf(stderr,"No such account. Withdrawal is not possible...\n");
		return;
	}
	
	int res=createTransaction(found,ptr,WITHDRAWAL);
	if(res==0){
		fprintf(stderr,"Withdrawal has failed...\n");
		return;
	}
	
	printf("Successfully Withdrawed the money!\n");
	printf("Current Balance: %lf\n",found->balance);

}
