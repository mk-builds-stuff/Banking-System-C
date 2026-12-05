#include "header.h"

int validateAccNo(long long accNo)
{
    if(accNo >= 10000000LL && accNo <= 19999999LL)
        return 1;
    return 0;
}

CUST *searchAccount(CUST *ptr)
{	
	long long accNo;
	char enteredPin[100];

	printf("Enter the desired Account No.:\n");
	scanf("%lld",&accNo);

	 if(!validateAccNo(accNo)){
        printf("Invalid Account Number!\n");
        return NULL;
    }

	while(ptr!=NULL){

        if(ptr->accountNumber == accNo){
			printf("Enter your PIN:\n");
			scanf("%99s", enteredPin);

    		if(strcmp(ptr->pin,enteredPin) == 0)
        		return ptr;
    		else{
        		printf("Invalid account number or PIN!\n");
        		return NULL;
    		}
		}

        ptr = ptr->next;
    }
	
	printf("Invalid account number or PIN!\n");
    return NULL;
}
