#include<stdio.h>
#include<conio.h>
#include<stdlib.h>
#include<string.h>

struct account
{
	int num;
	int pin;
	int balance;
	char name[100];
};

struct profile {
    char id[50];
    char password[50];
};



struct account a;
struct profile admin;
int addon, deduct, remain;
int deposit(struct account);
int withdraw(struct account);
void details(struct account, int);
void customer();
void manager();
void list();
void search();
void add();
void modify();
void delete_account();
int reclen = sizeof(a);
int bal;

int main() {
    int choice; 
    printf("**********************************************************************************************************************\n");
    printf("                                       Welcome to RNS Banking System                               \n");
    printf("**********************************************************************************************************************\n");
    printf("\nLOGIN AS\n");
    printf("1. MANAGER\n");
    printf("2. CUSTOMER\n");
    printf("3. EXIT\n");
    printf("\nEnter your choice= ");
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            manager();
            break;
        case 2:
            customer();
            break;
        case 3:
            printf("\n***** Thank You For Using Our System *****");
            printf("\n****************************************************************************************************\n");
            exit(1);
        default:
            printf("\nEnter the correct choice!!!");
    }
    return 0;
}


// Manager Service Main
void manager() {
    FILE *fm;
    char id[50], pass[50];
    int flag = 0;
    int ch;
    fm = fopen("Manager.dat", "rb+");
    if (fm == NULL) {
        fm = fopen("Manager.dat", "wb+");
        if (fm == NULL) {
            printf("\nFile cannot be opened");
            exit(0);
        }
    }
    printf("\nEnter the manager ID: ");
    scanf("%s", id);
    rewind(fm);
    while (fread(&admin, sizeof(struct profile), 1, fm) == 1) {
        if (strcmp(id, admin.id) == 0) {
            printf("Enter the password: ");
            scanf("%s", pass);
            if (strcmp(pass, admin.password) == 0) {
                printf("\n.....Access Granted.....\n");
                flag = 1;
                break;
            }
        }
    }

    if (flag == 1) {
        printf("\n1.List all accounts \n2.Search a record \n3.Add account \n4.Modify existing account \n5.Delete account \n6.Exit");
        while (1) {
            printf("\n------------------------------------------------------------------------------------------------------------------------\n");
            printf("\n\nEnter your choice of operation= ");
            scanf("%d", &ch);
            switch (ch) {
                case 1:
                    list();
                    break;
                case 2:
                    search();
                    break;
                case 3:
                    add();
                    break;
                case 4:
                    modify();
                    break;
                case 5:
                    delete_account();
                    break;
                case 6: 
                    printf("\n*****Thank You For Using Our System*****");
                    exit(1);
                default:
                    printf("\nEnter the correct choice!!!");
            }
        }
    } else {
        printf(".....Access denied......");
    }
}


// Delete Account Function
void delete_account() {
    int dnum;
    FILE *fp, *temp;
    int found = 0;
    fp = fopen("BankAcc.dat", "rb");
    temp = fopen("Temp.dat", "wb");
    if(fp == NULL || temp == NULL) {
        printf("\nError: File cannot be opened...");
        exit(0);
    }
    printf("\nEnter the account number to delete: ");
    scanf("%d", &dnum);
    while(fread(&a, reclen, 1, fp) == 1) {
        if(a.num != dnum) {
            fwrite(&a, reclen, 1, temp);
        } else {
            found = 1;
            printf("\nAccount with number %d has been deleted.\n", dnum);
        }
    }
    fclose(fp);
    fclose(temp);
    remove("BankAcc.dat");
    rename("Temp.dat", "BankAcc.dat");
    if(found == 0) {
        printf("\nNo record found with data: %d.", dnum);
    }
}


// Customer Service Main
void customer()
{
	FILE *fp;
	int n,i;
	int ch,z,k,pointer=0;
	int flag = 0,counter=0;
	int balance;
	char temp_name[50];

	
	fp = fopen("BankAcc.dat", "rb+");
	if(fp==NULL)
	{
		fp = fopen("BankAcc.dat", "wb+");
		{
			if(fp==NULL)
			{
				printf("\nFile cannot be created/opened...");
				exit(0);
			}
		}
	}
	
	// check the A/c num then copy the data to struct a
	printf("\nEnter the Account number= ");
	scanf("%d",&n);
	rewind(fp);
	while(fread(&a,reclen,1,fp)==1) //The counter is running one extra time
	{
	//	fscanf(fp,"%s %d %d %d",a.name, &a.num, &a.pin, &a.balance);
		if(a.num == n)
		{
			printf("Enter pin= ");
			scanf("%d",&k);
			if(a.pin==k)
			{
				flag = 1;
				printf("A/c Details Matched");
				break;
			}
		}
		else {
			continue;
		}
	}
	
	if(flag == 1)
	{
		strcpy(temp_name,a.name); // temp_name is used to store the name temporarily for future use.
		printf("\n\n1.Check info\n2.Deposit\n3.Withdraw\n4.Exit\n");	
		while(1)
		{
			printf("\n----------------------------------------------------------------------------------------------------------------------------\n");
			printf("\nEnter your choice of operation= ");
			scanf("%d",&ch);
			switch(ch)
			{
				case 1:
					z = a.balance;
					pointer=1;
					details(a,pointer);
					break;
					
				case 2:
					a.balance = deposit(a);
					pointer=2;
					//a.balance = z;
					details(a,pointer);
					balance = a.balance;
					break;
					
				case 3:
					a.balance = withdraw(a);
					pointer=3;
					//a.balance = z;
					details(a,pointer);	
					balance = a.balance;
					break;
				
				case 4:
					rewind(fp);  //rewind makes the pointer point towards starting
					struct account b;
					while(fread(&a,reclen,1,fp)==1)
					{
						if(strcmp(a.name,temp_name)==0)
						{
							strcpy(b.name,a.name);
							b.num=a.num;
							b.balance=balance;
							b.pin=a.pin;
							fseek(fp,-reclen,SEEK_CUR); //fseek(fp,0,SEEK_END);
							fwrite(&b,reclen,1,fp);
							break;
						}
					}  				            
					fclose(fp);
					printf("\n*****Thank You For Using Our System*****");
					exit(1);
						
				default:
					printf("\nEnter correct choice!!!");
			}
		}
	}
	else 
	{
		printf("......User Credential not matched........");
	}
}


// Functions
void list() {
    FILE *fp;
    fp = fopen("BankAcc.dat", "rb");
    if(fp == NULL) {
        printf("\nError: File cannot be opened...");
        return;
    }
    printf("\nAccount name       Account number       Account pin        Account balance\n\n");
    while(fread(&a, reclen, 1, fp) == 1) {
        printf("%-20s %-20d %-20d %-20d\n", a.name, a.num, a.pin, a.balance);
    }
    fclose(fp);
}

void search()
{
	char sch[20];
	int num, found=0;
	FILE *fp;
    fp = fopen("BankAcc.dat", "rb+");
	if(fp==NULL)
	{
		fp = fopen("BankAcc.dat", "wb+");
		if(fp==NULL)
		{
			printf("\nFile cannot be created/opened...");
			exit(0);
		}
	}
	printf("\nEnter the Account Name or Account No. ");
	fflush(stdin);
	gets  (sch);
	num = atoi(sch);
	
	if (num != 0)
	{
		printf("\nAccount name       Account number       Account pin        Account balance\n");
		while(fread(&a,reclen,1,fp)==1)
		{
			if(a.num == num)
			{
				found = 1;
				printf("\n%-20s %-20d %-20d %-20d",a.name,a.num,a.pin,a.balance);
			}
		}	
	} 
	else
	{
		printf("\nAccount name       Account number       Account pin        Account balance\n");
		while(fread(&a,reclen,1,fp)==1)
		{
			if(strcmp(a.name,sch)==0)
			{
				found = 1;
				printf("\n%-20s %-20d %-20d %-20d",a.name,a.num,a.pin,a.balance);
			}
		}
	}
	if(found == 0)
	{
		printf("\nNo record found with the data: %s", sch);
	}
	fclose(fp);
}

void add() {
    FILE *fp;
    char another;
    fp = fopen("BankAcc.dat", "rb+");
    if (fp == NULL) {
        fp = fopen("BankAcc.dat", "wb+");
        if (fp == NULL) {
            printf("\nError: File cannot be created/opened...\n");
            exit(0);
        }
    }

    // Display existing accounts
    printf("\nThe list of accounts already present:\n");
    printf("Please avoid using the same account number to prevent errors.\n");
    printf("\nAccount Name       Account Number       Account Pin        Account Balance\n");
    printf("----------------------------------------------------------------------\n");

    rewind(fp);
    int recomNum = 1; // Default recommended account number
    while (fread(&a, reclen, 1, fp) == 1) {
        printf("%-18s %-18d %-18d %-18d\n", a.name, a.num, a.pin, a.balance);
        recomNum = a.num + 1; // Suggest the next account number
    }

    printf("\nRecommended Account No.: %d\n", recomNum);

    // Add new accounts
    fseek(fp, 0, SEEK_END); // Move to the end of the file
    another = 'y';
    while (another == 'y' || another == 'Y') {
        printf("\nEnter details for the new account:\n");

        // Ask for each detail one by one
        printf("Holder Name: ");
        scanf("%s", a.name);

        printf("Account Number: ");
        scanf("%d", &a.num);

        printf("Account Pin: ");
        scanf("%d", &a.pin);

        printf("Initial Balance: ");
        scanf("%d", &a.balance);

        fwrite(&a, reclen, 1, fp); // Write to file

        printf("\nAccount added successfully.\n");
        printf("Do you want to add more records? (y/n): ");
        fflush(stdin); // Clear the input buffer
        another = getchar();
    }

    fclose(fp);
    printf("\nAll new accounts have been added successfully.\n");
}

// Modify Account
void modify() {
    int mnum;
    FILE *fp;
    int found = 0;
    fp = fopen("BankAcc.dat", "rb+");
    if(fp == NULL) {
        printf("\nError: File cannot be opened...");
        exit(0);
    }
    printf("\nEnter A/c num of the holder whose record needs to be changed....");
    scanf("%d", &mnum);
    rewind(fp);
    struct account m;   // For modification
    while(fread(&a, reclen, 1, fp) == 1) {
        if(mnum == a.num) {
            found = 1;
            printf("\nAccount name       Account number       Account pin        Account balance\n");
            printf("\n%-20s %-20d %-20d %-20d", a.name, a.num, a.pin, a.balance);
            printf("\n\nEnter new Holder name, Account number, Account pin, Account opening balance: \n");
            scanf("%s %d %d %d", m.name, &m.num, &m.pin, &m.balance);
            fseek(fp, -reclen, SEEK_CUR);
            fwrite(&m, reclen, 1, fp);
            printf("\nRecord updated successfully!\n");
            break;                        
        }
    }
    if(found == 0) {
        printf("\nNo record found with data: %d. You may check the list.", mnum);
    }
    fclose(fp);
}



int deposit(struct account a)
{
	bal= a.balance;
	printf("\nYour current balance = %d", bal);
	printf("\nEnter the amount you want to deposit= ");
	scanf("%d", &addon);
	remain=(bal+addon);
	return remain;
	
}

int withdraw(struct account a)
{
	bal = a.balance;
	printf("\nYour current balance = %d", bal);
	printf("\nEnter the amount you want to take out= ");
	scanf("%d",&deduct);
	if(deduct<=bal)
	{
		remain = (bal-deduct);
		printf("\nWithdrawl successful!!!");
		return remain;
	}
	else
	{
		printf("\nInsufficient balance!!!");
		return bal;
	}
}

void details(struct account a,int pointer)
{
	if(pointer==1){
		printf("\n\n....Account Details....");
		printf("\nName of the account holder = %s",a.name);
		printf("\nAccount number = %d",a.num);
		printf("\nBalance = %d",a.balance);
	}
	else if(pointer==2){
		printf("\n\n....The receipt....");
		printf("\nName of the account holder = %s",a.name);
		printf("\nAccount number = %d",a.num);
		printf("\nThe amount added = %d",addon);
		printf("\nBalance = %d",a.balance);
	}
	else if(pointer==3){
		printf("\n\n....The receipt....");
		printf("\nName of the account holder = %s",a.name);
		printf("\nAccount number = %d",a.num);
		printf("\nThe amount taken out = %d",deduct);
		printf("\nBalance = %d",a.balance);
	}	
}
