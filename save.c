#include "header.h"

int countCust(CUST *ptr)
{
	int count=0;
	while(ptr!=NULL){
		count++;
		ptr=ptr->next;
	}
	return count;
}
int countTrans(TRAN *ptr)
{
	int count=0;
	while(ptr!=NULL){
		count++;
		ptr=ptr->next;
	}
	return count;
}

void loadData(CUST **);
void save(CUST *ptr)
{

	FILE *tempFs=fopen("BankRecords.tmp","wb");
	if(tempFs==NULL){
		fprintf(stderr,"Temporary file couldn't be opened...\n");
    	return;
	}
	
	int success=1;

	int custCount=countCust(ptr);
	if(fwrite(&custCount,sizeof(int),1,tempFs) !=1)
		success=0;

	CUST *temp=ptr;
	while(temp!=NULL){
		
		if(fwrite(temp,sizeof(CUST)-16,1,tempFs) !=1)
			success=0;

		TRAN *tHead=temp->transHead;
		int transCount=countTrans(tHead);
		if(fwrite(&transCount,sizeof(int),1,tempFs) !=1)
			success=0;
		
		while(tHead!=NULL){
			
			if(fwrite(tHead,sizeof(TRAN)-8,1,tempFs) !=1)
				success=0;

			tHead=tHead->next;
		}

		temp=temp->next;
	}

	if(fclose(tempFs) != 0)
    	success = 0;

	if(success){
    	if(rename("BankRecords.tmp","BankRecords.dat") == 0)
 
			printf("All Bank Records were saved successfully!\n");
    	else{
			remove("BankRecords.tmp");
        	fprintf(stderr,"Rename failed\n");
			return;
		}
	}
	else{
    	remove("BankRecords.tmp");
    	printf("Error saving records!\n");
		return;
	}
}

void loadData(CUST **ptr)
{
	(*ptr)=NULL;

	FILE *fs=fopen("BankRecords.dat","rb");

	if(fs==NULL){
		fprintf(stderr,"No such file...\n");
		return;
	}
	
	int custCount;
    if(fread(&custCount,sizeof(int),1,fs) !=1){
        fclose(fs);
		fs=NULL;
        return;
    }
	if(custCount<0){
    	fclose(fs);
		fs=NULL;
    	fprintf(stderr,"Invalid customer count in file...\n");
    	return;
	}	

	int success=1, transCount;
	for(int i=0;i<custCount && success;i++){

		CUST *new=(CUST *)malloc(sizeof(CUST));

		if(fread(new,sizeof(CUST)-16,1,fs) !=1){
			free(new);
			success=0;
			break;
		}

		new->transHead=NULL;

		if(fread(&transCount,sizeof(int),1,fs) !=1){
			free(new);
			success=0;
			break;
		}
		if(transCount<0){
			free(new);
    		success=0;
    		break;
		}

		for(int j=0;j<transCount;j++){
			
			TRAN *new2=(TRAN *)malloc(sizeof(TRAN));

			if(fread(new2,sizeof(TRAN)-8,1,fs) !=1){
				free(new2);
				success=0;
				break;
			}
			
			//add end logic
			new2->next=NULL;

			if(new->transHead == NULL){
				new->transHead=new2;
			}else{
				TRAN *last2= new->transHead;
				while(last2->next!=NULL)
					last2=last2->next;
				last2->next=new2;
			}
		}

		if(success!=1){
			TRAN *t=new->transHead;

    		while(t!=NULL){
				TRAN *temp=t;
        		t=t->next;
        		free(temp);
				temp=NULL;
    		}

			free(new);
			break;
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
	}

	if(fclose(fs)!=0)
		success=0;

	if(success==1){
		printf("Successfully loaded all records!\n");
	}else{
		fprintf(stderr,"Error in loading records...\n");
	}
}
