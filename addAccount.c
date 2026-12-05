#include "header.h"

int validateInput(const char *, FieldType);

long long generateAccNo(CUST *ptr)
{
    long long accNo;
    CUST *temp;

    do{
		accNo=10000000LL + rand() % 10000000;

        temp=ptr;
        while(temp!=NULL){
            if(temp->accountNumber==accNo)
                break;
            temp=temp->next;
        }
    } while(temp!=NULL);	

	return accNo;
}
long long generateTransID(CUST *ptr)
{
	long long transID;
    CUST *temp;
    TRAN *t;

    do{
        transID=100000 + rand() % 900000;

        temp=ptr;
        while(temp!=NULL){
            t=temp->transHead;

            while(t!=NULL){
                if(t->transactionID==transID)
                    break;
                t=t->next;
            }

            if(t!=NULL)
                break;
            temp=temp->next;
        }
    } while(temp!=NULL);

    return transID;
}

int createTransaction(CUST *,CUST *,TransType);
void addAccount(CUST **ptr)
{
	CUST *new=(CUST *)malloc(sizeof(CUST));

	printf("Enter the Customer's details below:-\n");
	
	do{
		printf("Enter Name:\n");
		scanf(" %29[^\n]",new->name);
	}while(!validateInput(new->name,FIELD_NAME));
	
	int ch;
	do{
    	printf("Enter Address:\n");
    	scanf(" %199[^\n]",new->address);

    	ch=getchar();

    	if(ch!='\n'){
        	while(ch!='\n' && ch!=EOF)
            	ch=getchar();

        	printf("Address too long! Try again.\n");
			new->address[0]='\0';
        	continue;
    	}
	}while(!validateInput(new->address,FIELD_ADDRESS));
	
	do{
		printf("Enter Phone no.:\n");
		scanf(" %14[^\n]",new->phone);
	}while(!validateInput(new->phone,FIELD_PHONE));

	do{
		printf("Enter email id:\n");
		scanf(" %49s",new->email);
	}while(!validateInput(new->email,FIELD_EMAIL));
	
	do{
		printf("Enter Date of Birth (DD/MM/YYYY):\n");
		scanf(" %10[^\n]",new->dob);
	}while(!validateInput(new->dob,FIELD_DOB));
	
	int ch1;
	printf("Select Account type:\n");
	printf("[0] Savings\n");
	printf("[1] Current\n");
	scanf("%d",&ch1);
	if(ch1==0)
    	new->accType=SAVINGS;
	else if(ch1==1)
    	new->accType=CURRENT;
	else
	{
    	printf("Invalid account type\n");
    	free(new);
		new=NULL;
    	return;
	}
	
	//Generating Account Number
	new->accountNumber=generateAccNo(*ptr);
	
	char pinInput[100];

	do{
    printf("Please enter 4-digit PIN for this account:\n");
    scanf("%99s",pinInput);
	}while(!validateInput(pinInput,FIELD_PIN));

	strcpy(new->pin,pinInput);
	
	//Adding the Opening Date
	time_t now = time(NULL);
    struct tm *info=localtime(&now);

    strftime(new->openingDate,11,"%d/%m/%Y",info);
	
	//opening need to generate
	new->transHead=NULL;
	
	new->balance=0;
	int res=createTransaction(new,(*ptr),NEW_ACCOUNT);
	
	if(res==0){
		fprintf(stderr,"Opening deposit has failed to create...\n");
		printf("Try Account creation again!\n");
		free(new);
		new=NULL;
		return;
	}
	
	//add end logic
	new->next=NULL;

	if((*ptr)==NULL)
		(*ptr)=new;
	else{
		CUST *last=(*ptr);
		while(last->next!=NULL) 
			last=last->next;
		last->next=new;
	}
	printf("Account created successfully!\n");
	
	printf("ACCOUNT DETAILS:\n");
	printf("Account Number: %lld\n",new->accountNumber);
	printf("Customer Name: %s\n",new->name);
	printf("Account Type: %d\n",new->accType);
	printf("Phone No.: %s\n",new->phone);
	printf("Email address: %s\n",new->email);
	printf("Date of Birth: %s\n",new->dob);
	printf("Opening Date: %s\n",new->openingDate);
	printf("Current Balance: %.2f\n",new->balance);

	printf("Pin set as: %s\n",new->pin);
	printf("Please remember your pin - Because it wont be displayed again\n");
}

int createTransaction(CUST *ptr,CUST *custHead,TransType type)
{
	int res=0;

	if(ptr==NULL){
		fprintf(stderr,"No such Account available...\n");
		return res;
	}

	TRAN *new=(TRAN *)malloc(sizeof(TRAN));
	
	new->accountNumber=ptr->accountNumber;
	
	if(type==NEW_ACCOUNT){
		new->type=DEPOSIT;
		new->amount=OPENING_BALANCE;
		new->balanceAfter=ptr->balance + new->amount;
	}
	else if(type==DEPOSIT){
		float amount1;
		new->type=DEPOSIT;
		printf("Enter the Amount to be deposited:\n");

		int ch1;
		if(scanf("%f",&amount1)!=1){
    		printf("Invalid amount...\n");
			while((ch1=getchar())!='\n' && ch1!=EOF);
    		free(new);
    		return res;
		}
		if(amount1<=0 || amount1>MAX_TRANS_AMT){
			fprintf(stderr,"Invalid amount...\n");
			free(new);
			new=NULL;
			return res;
		}
		new->amount=amount1;

		new->balanceAfter=ptr->balance + new->amount;
		printf("Deposited amount: %lf\n",new->amount);
	}
	else if(type==WITHDRAWAL){
		float amount2;
		new->type=WITHDRAWAL;
		printf("Enter the Amount to be withdrawed:\n");

		int ch2;
		if(scanf("%f",&amount2)!=1){
    		printf("Invalid amount...\n");
			while((ch2=getchar())!='\n' && ch2!=EOF);
    		free(new);
    		return res;
		}
		if(amount2<=0 || amount2>MAX_TRANS_AMT){
			fprintf(stderr,"Invalid amount...\n");
			free(new);
			new=NULL;
			return res;
		}
		new->amount=amount2;
		
		if(new->amount <= ptr->balance){
			new->balanceAfter=ptr->balance - new->amount;
			printf("Withdrawn amount: %lf\n",new->amount);
		}
		else{
			fprintf(stderr,"No sufficient balance...\n");
			free(new);
			new=NULL;
			return res;
		}
	}
	else{
		printf("Invalid Transaction Type!\n");
		free(new);
		new=NULL;
		return res;
	}
	
	//Generating Transaction ID
	new->transactionID=generateTransID(custHead);

	ptr->balance=new->balanceAfter;//Changing balance in account after transaction
	
	//Generating timestamp
	time_t now = time(NULL);
    struct tm *info=localtime(&now);

    strftime(new->timestamp,20,"%d/%m/%Y %H:%M:%S",info);

	//add end logic
	new->next=NULL;

	if(ptr->transHead==NULL)
		ptr->transHead=new;
	else{
		TRAN *last=ptr->transHead;
		while(last->next!=NULL)
			last=last->next;
		last->next=new;
	}

	res=1;
	printf("Transaction done successfully!\n");
	return res;
}
