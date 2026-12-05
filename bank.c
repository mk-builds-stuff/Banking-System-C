#include "header.h"

int main()
{
	
	srand((unsigned)time(NULL));//For rand()
	
	CUST *hptr=NULL;

	loadData(&hptr);
	
	char op;
	do{	
		printf("\tBANKING SYSTEM\n");
		printf("[1] Create New Account\n");
		printf("[2] Update Account Details\n");
		printf("[3] Delete Account\n");
		printf("[4] View an Account\n");
		printf("[5] Deposit Money\n");
		printf("[6] Withdraw Money\n");
		printf("[7] View All Accounts\n");
		printf("[8] Transaction History\n");
		printf("[9] Save data\n");
		printf("[0] Exit\n");

		printf("Enter your choice:\n");
		scanf(" %c",&op);

		switch(op){
			case '1':	addAccount(&hptr);
						break;
			case '2':   updateAccount(hptr);	
						break;
			case '3':	deleteAccount(&hptr);
						break;
			case '4':	viewAccount(hptr);	
						break;
			case '5':	deposit(hptr);
						break;
			case '6':	withdraw(hptr);
						break;
			case '7':	viewAllAccounts(hptr);
						break;
			case '8':	viewAllTransactions(hptr);
						break;
			case '9':	save(hptr);
						break;
			case '0':{	
					char choice;
					printf("Select:\n");
					printf("[s] Save and Exit\n");
					printf("[e] Exit without Saving\n");
					scanf(" %c",&choice);
					if(choice=='S' || choice=='s'){
						save(hptr);
						op=0;
					}else if(choice=='E' || choice=='e')
						op=0;
					else
						printf("Invalid Choice\n");
					break;
					}
			default:
						printf("Invalid Choice\n");
						break;
		}
	}while(op!=0);
	
	//Freeing memory
	CUST *temp;
	TRAN *t, *tNext;

	while(hptr!=NULL){
   		temp=hptr;
    	hptr=hptr->next;

    	t=temp->transHead;

    	while(t!=NULL){
        	tNext=t->next;
        	free(t);
        	t=tNext;
    	}

    	free(temp);
	}
}
