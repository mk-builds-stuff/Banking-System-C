#include "header.h"

int countCust(CUST *);

void viewAllAccounts(CUST *ptr)
{
	if(ptr==NULL){
		fprintf(stderr,"No Accounts available yet...\n");
		return;
	}
	
	CUST *temp=ptr;

	printf("\tALL BANK ACCOUNTS:\n");

	printf("| Account No\t| Name\t| Type  |Balance  |\n");

	while(ptr!=NULL){
		printf("|%lld|%s|%d|%.2f |\n",ptr->accountNumber,ptr->name,ptr->accType,ptr->balance);
		ptr=ptr->next;
	}
	printf("Total No. of Accounts: %d\n",countCust(temp));
	printf("All the records printed successfully!\n");

}

void viewAccount(CUST *ptr)
{
	if(ptr==NULL){
		fprintf(stderr,"No Accounts available yet...\n");
		return;
	}
	
	CUST *found=searchAccount(ptr);

	if(found==NULL){
		fprintf(stderr,"Account No. not found...\n");
		return;
	}
	
	printf("ACCOUNT DETAILS:\n");
	printf("Account Number: %lld\n",found->accountNumber);
	printf("Customer Name: %s\n",found->name);
	printf("Account Type: %d\n",found->accType);
	printf("Phone No.: %s\n",found->phone);
	printf("Email address: %s\n",found->email);
	printf("Date of Birth: %s\n",found->dob);
	printf("Opening Date: %s\n",found->openingDate);
	printf("Current Balance: %.2f\n",found->balance);
	
}

int compareTimestamp(char *t1,char *t2)
{
	int d1,m1,y1,h1,min1,s1;
	int d2,m2,y2,h2,min2,s2;

	sscanf(t1,"%d/%d/%d %d:%d:%d",
	       &d1,&m1,&y1,&h1,&min1,&s1);

	sscanf(t2,"%d/%d/%d %d:%d:%d",
	       &d2,&m2,&y2,&h2,&min2,&s2);

	if(y1!=y2)
		return y1-y2;

	if(m1!=m2)
		return m1-m2;

	if(d1!=d2)
		return d1-d2;

	if(h1!=h2)
		return h1-h2;

	if(min1!=min2)
		return min1-min2;

	return s1-s2;
}


void addMiddle(TRAN **hptr,TRAN *new)
{
	TRAN *temp=*hptr;
	TRAN *prev=NULL;

	//Empty list or insertion at beginning
	if(*hptr==NULL ||
	   compareTimestamp(new->timestamp,(*hptr)->timestamp)<0)
	{
		new->next=*hptr;
		*hptr=new;
		return;
	}

	//Finding the correct position
	while(temp!=NULL &&
	      compareTimestamp(new->timestamp,temp->timestamp)>=0)
	{
		prev=temp;
		temp=temp->next;
	}

	//Inserting the new node
	prev->next=new;
	new->next=temp;
}


void viewAllTransactions(CUST *ptr)
{
	if(ptr==NULL)
	{
		fprintf(stderr,"No Transactions available yet...\n");
		return;
	}

	TRAN *hptr=NULL;

	//Copying all transactions into a sorted list
	while(ptr!=NULL)
	{
		TRAN *t=ptr->transHead;

		while(t!=NULL)
		{
			TRAN *new=(TRAN *)malloc(sizeof(TRAN));

			*new=*t;
			new->next=NULL;

			addMiddle(&hptr,new);

			t=t->next;
		}

		ptr=ptr->next;
	}

	if(hptr==NULL){
		printf("No Transactions available yet...\n");
		return;
	}

	//Printing transaction history
	printf("\n\t\tALL TRANSACTION HISTORY\n");

	printf("%-12s %-14s %-12s %-12s %-15s %-20s\n","Trans ID","Account No","Type","Amount","Balance","Timestamp");

	TRAN *temp=hptr;

	while(temp!=NULL)
	{
		printf("%-12lld %-14lld %-12s %-12.2f %-15.2f %-20s\n",
		       temp->transactionID,
		       temp->accountNumber,
		       temp->type==DEPOSIT ? "Deposit" : "Withdrawal",
		       temp->amount,
		       temp->balanceAfter,
		       temp->timestamp);

		temp=temp->next;
	}

	//Freeing the temporary list
	while(hptr!=NULL){
		temp=hptr;
		hptr=hptr->next;
		free(temp);
	}

	printf("Transaction history displayed successfully!\n");
}

