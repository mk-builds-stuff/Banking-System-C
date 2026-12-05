#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<ctype.h>

#define OPENING_BALANCE 1000
#define MAX_TRANS_AMT 1000000.0f

//enums
typedef enum
{
    SAVINGS,CURRENT
} AccType;

typedef enum
{
    DEPOSIT,WITHDRAWAL,NEW_ACCOUNT
} TransType;

typedef enum
{
    FIELD_NAME,
    FIELD_ADDRESS,
    FIELD_PHONE,
    FIELD_EMAIL,
    FIELD_DOB,
    FIELD_PIN
} FieldType;

//Structures
typedef struct transaction{
	//info
	long long transactionID;
    long long accountNumber;

    TransType type;

    float amount;
    float balanceAfter;

    char timestamp[20];

	//link
    struct transaction *next;
} TRAN;

typedef struct customer{
	//info
	long long accountNumber;
    char pin[5];

    char name[30];
    char address[200];
    char phone[15];
    char email[50];

    AccType accType;

    float balance;

    char dob[11];
    char openingDate[11];

	//link
    TRAN *transHead;
    struct customer *next;
} CUST;

long long generateAccNo(CUST *);
long long generateTransID(CUST *);

int countCust(CUST *);
int countTrans(TRAN *);

void save(CUST *);
void loadData(CUST **);

int validateInput(const char *, FieldType);

int createTransaction(CUST *,CUST *,TransType);
void addAccount(CUST **);

int validateAccNo(long long);

CUST *searchAccount(CUST *);
void updateAccount(CUST *);

void deposit(CUST *);
void withdraw(CUST *);

void deleteAccount(CUST **);

void viewAllAccounts(CUST *);
void viewAccount(CUST *);
void viewAllTransactions(CUST *);
