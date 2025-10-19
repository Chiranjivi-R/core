#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#define MAX_ID_LEN 50
#define MAX_PASSWORD_LEN 50
#define LLONG_MAX 9223372036854775807L

struct transaction {
    char type[20];        // Type of transaction: Deposit, Withdrawal, etc.
    int amount;           // Amount involved in the transaction
    time_t timestamp;     // Timestamp of the transaction
};

// Structure for accounts
struct account {
    int num;                      // Account number
    int pin;                      // PIN for authentication
    long long balance;            // Account balance
    char *name;                   // Dynamically allocated memory for account holder's name
    struct transaction *transactions; // Dynamically allocated memory for transactions
    long long transaction_count;  // Number of transactions recorded
    long long transaction_capacity; // Capacity of the transactions array
};
// Structure for manager profile
struct profile {
    char id[MAX_ID_LEN];         // Manager ID
    char password[MAX_PASSWORD_LEN]; // Manager password
};

// Global Variables
struct account a;    // Current account being operated on
struct profile admin; // Admin credentials
// Function Prototypes
long long getValidatedInteger(long long min, long long max, int rangeCheck);
void clearInputBuffer();
void customer();
void manager();
void list();
void search();
void add();
void modify();
void deleteAccount();
long long deposit(struct account *a, long long depositAmount);
long long withdraw(struct account *a, long long withdrawAmount) ; // Ensure withdraw returns long long to match balance size
void recordTransaction(struct account *a, const char *type, long long amount); // Record a transaction (could be Deposit or Withdrawal)
void showTransactions(struct account *a);  // Show all transactions for an account
void details(struct account a, long long amount, int pointer);
 // Show account details
// Global Variables for Transaction Amounts
long long addon = 0, deduct = 0, remain = 0;  // Use long long for larger values
long long bal = 0;  // Account balance
int main() {
    int choice;

    // Welcome message and system options
    printf("*****************\n");
    printf("            Welcome to RNS Banking System     \n");
    printf("*****************\n");
    printf("\n------------------------------------------------\n");
    printf("\nLOGIN AS \n1. MANAGER \n2. CUSTOMER \n3. EXIT");
    printf("\nEnter your choice: ");
    choice = getValidatedInteger(1, 3, 1); // Validate input for choice

    switch (choice) {
        case 1:
            manager();  // Call manager function
            break;
        case 2:
            customer();  // Call customer function
            break;
        case 3:
            printf("\n*** Thank You For Using RNS Banking System ***\n");
            printf("\n------------------------------------------------------\n");
            exit(0);  // Exit program
        default:
            printf("\nInvalid choice! Please try again.\n");
            break;
    }

    return 0;
}
long long getValidatedInteger(long long min, long long max, int rangeCheck) {
    long long input;
    while (1) {
        if (scanf("%lld", &input) != 1 || input < min || input > max) {
            printf("Invalid input! Please enter a number between %lld and %lld: ", min, max);
            while (getchar() != '\n'); // Clear input buffer
        } else {
            break;
        }
    }
    return input;
}
void clearInputBuffer() {
    while (getchar() != '\n'); // Clears any leftover characters in input buffer
}
void manager() {
    FILE *fm;
    char enteredID[50], enteredPassword[50];
    int flag = 0;

    fm = fopen("Manager.dat", "rb");
    if (fm == NULL) {
        printf("\nManager credentials file not found. Exiting...\n");
        return;
    }

    printf("\nEnter the Manager ID: ");
    scanf("%s", enteredID);
    clearInputBuffer(); // Clear buffer

    while (fread(&admin, sizeof(admin), 1, fm) == 1) {
        if (strcmp(enteredID, admin.id) == 0) {
            printf("Enter the password: ");
            scanf("%s", enteredPassword);
            clearInputBuffer();

            if (strcmp(enteredPassword, admin.password) == 0) {
                printf("\n.....Access Granted.....\n");
                flag = 1;
                break;
            } else {
                printf("\nIncorrect password. Access denied.\n");
                fclose(fm);
                return;
            }
        }
    }

    fclose(fm);

    if (!flag) {
        printf("\nManager ID not found. Access denied.\n");
    } else {
        int ch;
        printf("\n1. List all accounts \n2. Search a record \n3. Add account \n4. Modify existing account \n5. Delete account \n6. Exit");
        while (1) {
            printf("\n\nEnter your choice of operation: ");
            ch = getValidatedInteger(1, 6, 1); // Validate menu choice
            switch (ch) {
                case 1: list(); break;
                case 2: search(); break;
                case 3: add(); break;
                case 4: modify(); break;
                case 5: deleteAccount(); break;
                case 6:
                    printf("\n**Thank You For Using Our System**\n");
                    exit(0);
                default:
                    printf("\nInvalid choice! Try again.\n");
            }
        }
    }
}
void add() {
    FILE *fp;
    struct account tempAccount;
    char tempName[100];
    char another;

    // Open file in append mode to add new accounts
    fp = fopen("BankAcc.dat", "ab+");
    if (fp == NULL) {
        printf("\nError: File cannot be created or opened.\n");
        return;
    }

    another = 'y';
    while (another == 'y' || another == 'Y') {
        printf("\nEnter Holder Name: ");
        fflush(stdin);
        fgets(tempName, sizeof(tempName), stdin);

        // Remove trailing newline character from fgets
        tempName[strcspn(tempName, "\n")] = '\0';

        // Validate name (must not be empty)
        if (strlen(tempName) == 0) {
            printf("\nError: Account name cannot be empty.\n");
            continue;
        }

        // Dynamically allocate memory for the name
        tempAccount.name = (char *)malloc(strlen(tempName) + 1);
        if (tempAccount.name == NULL) {
            printf("\nMemory allocation failed.\n");
            fclose(fp);
            return;
        }
        strcpy(tempAccount.name, tempName);

        // Initialize account details
        printf("Enter Account Number: ");
        tempAccount.num = getValidatedInteger(1, 1000000, 1); // Allow valid numbers only
        printf("Enter Account PIN: ");
        tempAccount.pin = getValidatedInteger(1000, 9999, 1); // Ensure PIN is 4 digits
        printf("Enter Opening Balance: ");
        tempAccount.balance = getValidatedInteger(0, 1000000, 1);

        // Initialize transaction details
        tempAccount.transactions = (struct transaction *)malloc(100 * sizeof(struct transaction)); // Allocate memory for 100 transactions
        if (tempAccount.transactions == NULL) {
            printf("\nError: Unable to allocate memory for transactions.\n");
            free(tempAccount.name);
            fclose(fp);
            return;
        }
        tempAccount.transaction_count = 1; // Initialize transaction count to 1 for the opening balance

        // Record the opening balance as the first transaction
        struct transaction openingTransaction;
        strcpy(openingTransaction.type, "Deposit");
        openingTransaction.amount = tempAccount.balance;
        openingTransaction.timestamp = time(NULL); // Store the current time
        tempAccount.transactions[0] = openingTransaction;

        // Write the account details to the file
        int nameLength = strlen(tempAccount.name) + 1;
        fwrite(&tempAccount.num, sizeof(tempAccount.num), 1, fp);
        fwrite(&tempAccount.pin, sizeof(tempAccount.pin), 1, fp);
        fwrite(&tempAccount.balance, sizeof(tempAccount.balance), 1, fp);
        fwrite(&nameLength, sizeof(nameLength), 1, fp);
        fwrite(tempAccount.name, sizeof(char), nameLength, fp);

        // Write transaction details to the file
        fwrite(&tempAccount.transaction_count, sizeof(tempAccount.transaction_count), 1, fp);
        if (tempAccount.transaction_count > 0) {
            fwrite(tempAccount.transactions, sizeof(struct transaction), tempAccount.transaction_count, fp);
        }

        // Free allocated memory after use
        free(tempAccount.name);
        free(tempAccount.transactions);

        printf("\nAccount added successfully.\n");

        // Ask if the manager wants to add another account
        printf("\nDo you want to add another account? (y/n): ");
        fflush(stdin);
        another = getchar();
    }

    fclose(fp);
}
void list() {
    FILE *fp;
    struct account tempAccount;
    int nameLength;

    // Open the file in read mode
    fp = fopen("BankAcc.dat", "rb");
    if (fp == NULL) {
        printf("\nNo accounts found. File could not be opened.\n");
        return;
    }

    printf("\nAccount Name       Account Number       Account PIN       Account Balance\n");
    printf("----------------------------------------------------------------------------\n");

    // Read accounts from the file
    while (fread(&tempAccount.num, sizeof(tempAccount.num), 1, fp) == 1) {
        fread(&tempAccount.pin, sizeof(tempAccount.pin), 1, fp);
        fread(&tempAccount.balance, sizeof(tempAccount.balance), 1, fp);
        fread(&nameLength, sizeof(nameLength), 1, fp);

        // Allocate memory for the account name
        tempAccount.name = (char *)malloc(nameLength);
        if (tempAccount.name == NULL) {
            printf("\nMemory allocation failed while reading account names.\n");
            fclose(fp);
            return;
        }

        fread(tempAccount.name, sizeof(char), nameLength, fp);

        // Display account details first
        printf("%-20s %-20d %-20d %-20lld\n", tempAccount.name, tempAccount.num, tempAccount.pin, tempAccount.balance);

        // Read the transaction count and details
        fread(&tempAccount.transaction_count, sizeof(tempAccount.transaction_count), 1, fp);
        if (tempAccount.transaction_count > 0) {
            tempAccount.transactions = (struct transaction *)malloc(tempAccount.transaction_count * sizeof(struct transaction));
            if (tempAccount.transactions == NULL) {
                printf("\nError: Memory allocation failed for transactions.\n");
                free(tempAccount.name);
                fclose(fp);
                return;
            }
            fread(tempAccount.transactions, sizeof(struct transaction), tempAccount.transaction_count, fp);

            // Display transaction history for the account
            printf("Transaction History for Account %d:\n", tempAccount.num);
            long long i;
            for (i = 0; i < tempAccount.transaction_count; i++) {
                printf("  Type: %-10s Amount: %-10lld Date: %s\n", 
                    tempAccount.transactions[i].type,
                    tempAccount.transactions[i].amount,
                    ctime(&tempAccount.transactions[i].timestamp));  // Converts timestamp to a readable format
            }
        } else {
            tempAccount.transactions = NULL;  // No transactions
        }

        // Free allocated memory
        free(tempAccount.name);
        if (tempAccount.transactions != NULL) {
            free(tempAccount.transactions);
        }
    }

    fclose(fp);
}
void modify() {
    int mnum;
    FILE *fp;
    fp = fopen("BankAcc.dat", "rb+");  // Open file in read+write mode
    int found = 0;
    char another = 'y';  // Variable to check if the user wants to modify more accounts

    if (fp == NULL) {
        printf("\nError: File cannot be created or opened.\n");
        return;
    }

    while (another == 'y' || another == 'Y') {
        printf("\nEnter Account Number of the holder whose record needs to be changed: ");
        scanf("%d", &mnum);

        struct account m;   // Temporary account structure for modification
        while (fread(&m.num, sizeof(m.num), 1, fp) == 1) {
            fread(&m.pin, sizeof(m.pin), 1, fp);
            fread(&m.balance, sizeof(m.balance), 1, fp);
            int nameLength;
            fread(&nameLength, sizeof(nameLength), 1, fp);

            m.name = (char *)malloc(nameLength);  // Allocate memory for the account name
            if (m.name == NULL) {
                printf("\nMemory allocation failed while reading name.\n");
                fclose(fp);
                return;
            }

            fread(m.name, sizeof(char), nameLength, fp);  // Read the account name

            if (mnum == m.num) {
                found = 1;
                printf("\nCurrent Account Details:\n");
                printf("Account Name: %s\n", m.name);
                printf("Account Number: %d\n", m.num);
                printf("PIN: %d\n", m.pin);
                printf("Balance: %lld\n", m.balance);  // Use %lld for balance

                // Prompt user for new account details
                char newName[100];
                printf("\nEnter new Account Name: ");
                fflush(stdin);
                fgets(newName, sizeof(newName), stdin);
                newName[strcspn(newName, "\n")] = '\0';  // Remove newline from input

                printf("Enter new PIN: ");
                m.pin = getValidatedInteger(1000, 9999, 1);  // Validate PIN (4 digits)

                printf("Enter new Balance: ");
                m.balance = getValidatedInteger(0, 1000000000, 1);  // Validate balance as long long

                // Free old name memory and allocate new memory for the updated name
                free(m.name);
                m.name = (char *)malloc(strlen(newName) + 1);
                if (m.name == NULL) {
                    printf("\nError: Memory allocation failed for new name.\n");
                    fclose(fp);
                    return;
                }

                strcpy(m.name, newName);  // Copy the new name to the account structure

                // Move the file pointer back to overwrite the current record
                fseek(fp, -(sizeof(m.num) + sizeof(m.pin) + sizeof(m.balance) + sizeof(nameLength) + nameLength), SEEK_CUR);

                // Update name length and write the modified account back to the file
                nameLength = strlen(m.name) + 1;
                fwrite(&m.num, sizeof(m.num), 1, fp);
                fwrite(&m.pin, sizeof(m.pin), 1, fp);
                fwrite(&m.balance, sizeof(m.balance), 1, fp);  // Write as long long
                fwrite(&nameLength, sizeof(nameLength), 1, fp);
                fwrite(m.name, sizeof(char), nameLength, fp);

                // Log the modification as a transaction
                recordTransaction(&m, "Account Modified", 0); // Assuming balance is not changing for this action

                printf("\nAccount modified successfully.\n");

                free(m.name);  // Free memory for the updated name
                break;  // Exit the while loop after modifying the account
            }

            free(m.name);  // Free memory for the name after processing the record
        }

        if (!found) {
            printf("\nNo record found with Account Number: %d\n", mnum);
        }

        // Ask if the user wants to modify another account
        printf("\nDo you want to modify another account? (y/n): ");
        fflush(stdin);
        another = getchar();
        found = 0;  // Reset found flag for the next iteration

        // Reset the file pointer to the beginning for the next search
        fseek(fp, 0, SEEK_SET);
    }

    fclose(fp);
}

void deleteAccount() {
    FILE *fp, *temp;
    struct account tempAccount;
    int nameLength, searchNum, found = 0;

    // Open the file for reading
    fp = fopen("BankAcc.dat", "rb");
    if (fp == NULL) {
        printf("\nError: File cannot be opened.\n");
        return;
    }

    // Open a temporary file for writing
    temp = fopen("Temp.dat", "wb");
    if (temp == NULL) {
        printf("\nError: Temporary file cannot be created.\n");
        fclose(fp);
        return;
    }

    printf("\nEnter the Account Number to delete: ");
    searchNum = getValidatedInteger(1, 1000000, 1); // Validate input

    // Search for the account and copy all others to the temp file
    while (fread(&tempAccount.num, sizeof(tempAccount.num), 1, fp) == 1) {
        fread(&tempAccount.pin, sizeof(tempAccount.pin), 1, fp);
        fread(&tempAccount.balance, sizeof(tempAccount.balance), 1, fp);
        fread(&nameLength, sizeof(nameLength), 1, fp);

        // Allocate memory for the account name
        tempAccount.name = (char *)malloc(nameLength);
        if (tempAccount.name == NULL) {
            printf("\nMemory allocation failed while reading account name.\n");
            fclose(fp);
            fclose(temp);
            return;
        }
        fread(tempAccount.name, sizeof(char), nameLength, fp);

        // Check if this account should be deleted
        if (tempAccount.num == searchNum) {
            found = 1;
            printf("\nAccount with Name: %s and Number: %d has been deleted.\n", tempAccount.name, tempAccount.num);

            // Log this account deletion as a transaction
            recordTransaction(&tempAccount, "Account Deleted", 0);  // Assuming balance doesn't change

            free(tempAccount.name); // Free memory for the deleted account's name
            continue; // Skip writing this account to the temp file
        }

        // Write this account to the temporary file
        fwrite(&tempAccount.num, sizeof(tempAccount.num), 1, temp);
        fwrite(&tempAccount.pin, sizeof(tempAccount.pin), 1, temp);
        fwrite(&tempAccount.balance, sizeof(tempAccount.balance), 1, temp);
        fwrite(&nameLength, sizeof(nameLength), 1, temp);
        fwrite(tempAccount.name, sizeof(char), nameLength, temp);

        free(tempAccount.name); // Free memory after writing the account to temp file
    }

    fclose(fp);
    fclose(temp);

    // If the account was found and deleted, replace the original file with the temp file
    if (found) {
        remove("BankAcc.dat");  // Delete the original file
        rename("Temp.dat", "BankAcc.dat");  // Rename the temp file to the original file name
    } else {
        printf("\nNo account found with Account Number: %d\n", searchNum);
        remove("Temp.dat");  // Remove temp file if no account was deleted
    }
}
void toLowerCase(char *str) {
    while (*str) {  // Loop through the string until the null terminator
        *str = tolower(*str);  // Convert current character to lowercase
        str++;  // Move to the next character
    }
}
void search() {
    FILE *fp;
    struct account tempAccount;
    int nameLength, found = 0;
    char searchQuery[100], lowerQuery[100], lowerName[100];

    // Open the file in read mode
    fp = fopen("BankAcc.dat", "rb");
    if (fp == NULL) {
        printf("\nError: File cannot be opened or no accounts exist.\n");
        return;
    }

    // Get search query from the user
    printf("\nEnter the Account Name or Account Number to search: ");
    fflush(stdin);
    fgets(searchQuery, sizeof(searchQuery), stdin);

    // Remove trailing newline
    searchQuery[strcspn(searchQuery, "\n")] = '\0';

    // Validate input
    if (strlen(searchQuery) == 0) {
        printf("\nInvalid input. Please enter a valid name or account number.\n");
        fclose(fp);
        return;
    }

    // Convert search query to lowercase for case-insensitive search
    strcpy(lowerQuery, searchQuery);
    toLowerCase(lowerQuery);

    printf("\nAccount Name       Account Number       Account PIN       Account Balance\n");
    printf("----------------------------------------------------------------------------\n");

    // Search through the file
    while (fread(&tempAccount.num, sizeof(tempAccount.num), 1, fp) == 1) {
        fread(&tempAccount.pin, sizeof(tempAccount.pin), 1, fp);
        fread(&tempAccount.balance, sizeof(tempAccount.balance), 1, fp);
        fread(&nameLength, sizeof(nameLength), 1, fp);

        // Allocate memory for the account name
        tempAccount.name = (char *)malloc(nameLength);
        if (tempAccount.name == NULL) {
            printf("\nMemory allocation failed while reading account name.\n");
            fclose(fp);
            return;
        }

        fread(tempAccount.name, sizeof(char), nameLength, fp);

        // *Insert the transaction-reading code here*
        fread(&tempAccount.transaction_count, sizeof(tempAccount.transaction_count), 1, fp);
        if (tempAccount.transaction_count > 0) {
            tempAccount.transactions = (struct transaction *)malloc(tempAccount.transaction_count * sizeof(struct transaction));
            if (tempAccount.transactions == NULL) {
                printf("\nError: Memory allocation failed for transactions.\n");
                free(tempAccount.name);  // Free the name memory before exiting
                fclose(fp);
                return;
            }
            fread(tempAccount.transactions, sizeof(struct transaction), tempAccount.transaction_count, fp);
        } else {
            tempAccount.transactions = NULL;  // No transactions
        }

        // Convert account name to lowercase for case-insensitive comparison
        strcpy(lowerName, tempAccount.name);
        toLowerCase(lowerName);

        // Match by partial name or exact account number
        // First check if searchQuery is numeric (for account number search)
        int isNumeric = 1,i;
        for ( i = 0; searchQuery[i]; i++) {
            if (!isdigit(searchQuery[i])) {
                isNumeric = 0;
                break;
            }
        }

        if ((isNumeric && atoi(searchQuery) == tempAccount.num) || (strstr(lowerName, lowerQuery) != NULL)) {
            found = 1;
            printf("%-20s %-20d %-20d %-20lld\n", tempAccount.name, tempAccount.num, tempAccount.pin, tempAccount.balance);

            // Optionally, show transaction history for the matching account
            if (tempAccount.transaction_count > 0) {
                printf("  Transaction History:\n");
                long long i;
                
                for (i = 0; i < tempAccount.transaction_count; i++) {
                    printf("    Type: %-10s Amount: %-10lld Date: %s\n", 
                        tempAccount.transactions[i].type, 
                        tempAccount.transactions[i].amount,
                        ctime(&tempAccount.transactions[i].timestamp));  // Display transaction timestamp
                }
            }
        }

        // Free allocated memory
        free(tempAccount.name);
        if (tempAccount.transactions != NULL) {
            free(tempAccount.transactions);
        }
    }

    if (!found) {
        printf("\nNo record found for the given input: %s\n", searchQuery);
    }

    fclose(fp);
}
void customer() {
    FILE *fp;
    int n, k;
    int ch;
    char continueBanking;
    int flag = 0;

    struct account a;

    fp = fopen("BankAcc.dat", "rb+");
    if (fp == NULL) {
        printf("\nError: File could not be opened or does not exist.\n");
        return;
    }

    // Prompt for account login details
    printf("\nEnter the Account Number: ");
    n = getValidatedInteger(1, 1000000, 1);  // Validate account number

    rewind(fp); // Start at the beginning of the file
    while (fread(&a.num, sizeof(a.num), 1, fp) == 1) {
        fread(&a.pin, sizeof(a.pin), 1, fp);
        fread(&a.balance, sizeof(a.balance), 1, fp);

        int nameLength;
        fread(&nameLength, sizeof(nameLength), 1, fp);
        a.name = (char *)malloc(nameLength);
        if (a.name == NULL) {
            printf("\nError: Memory allocation failed.\n");
            fclose(fp);
            return;
        }
        fread(a.name, sizeof(char), nameLength, fp);

        // Load transaction history
        fread(&a.transaction_count, sizeof(a.transaction_count), 1, fp);
        if (a.transaction_count > 0) {
            // If there are transactions, allocate memory for them
            a.transactions = (struct transaction *)malloc(a.transaction_count * sizeof(struct transaction));
            if (a.transactions == NULL) {
                printf("\nError: Memory allocation failed for transactions.\n");
                free(a.name);
                fclose(fp);
                return;
            }
            fread(a.transactions, sizeof(struct transaction), a.transaction_count, fp);
        } else {
            // If no transactions, allocate space for 10 transactions
            a.transactions = (struct transaction *)malloc(10 * sizeof(struct transaction));  // Allocate space for 10 transactions initially
            if (a.transactions == NULL) {
                printf("\nError: Memory allocation failed for transactions.\n");
                free(a.name);
                fclose(fp);
                return;
            }
            a.transaction_count = 0;  // Initialize transaction count to 0 if no transactions exist
        }

        // Check if the account number matches
        if (a.num == n) {
            printf("Enter the PIN: ");
            k = getValidatedInteger(1000, 9999, 1);  // Validate PIN input
            if (a.pin == k) {
                printf("\nLogin successful! Welcome, %s.\n", a.name);
                flag = 1;
                break;
            }
        }

        free(a.name);
        if (a.transactions != NULL) {
            free(a.transactions);
        }
    }

    if (!flag) {
        printf("\nInvalid Account Number or PIN.\n");
        fclose(fp);
        return;
    }

    // Main customer operation loop
    do {
        printf("\n1. View Account Info\n2. Deposit\n3. Withdraw\n4. View Transaction History\n5. Exit\n");
        printf("\nEnter your choice of operation: ");
        ch = getValidatedInteger(1, 5, 1);  // Validate menu choice

        switch (ch) {
            case 1:
                details(a, 0, 1);  // View account info
                break;

            case 2:
				{
				    printf("\nEnter the amount you want to deposit: ");
				    long long depositAmount = getValidatedInteger(1, 1000000000, 1);  // Validate deposit amount
				    a.balance = deposit(&a, depositAmount);  // Perform deposit and update balance
				    details(a, depositAmount, 2);  // Show receipt with the correct deposit amount
				    break;
				}


            case 3:
				{
				    printf("\nEnter the amount you want to withdraw: ");
				    long long withdrawAmount = getValidatedInteger(1, a.balance, 1);  // Validate withdrawal amount
				
				    // Perform the withdrawal and update the balance
				    a.balance = withdraw(&a, withdrawAmount);  // Pass both account and withdrawal amount
				
				    // Show the withdrawal receipt
				    details(a, withdrawAmount, 3);  // Pass the withdrawal amount to show the receipt
				    break;
				}


            case 4:
                showTransactions(&a);  // View transaction history
                break;

            case 5:
                printf("\nThank you for using the banking system. Have a nice day!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

        // Ask if the user wants to perform another operation
        printf("\nDo you want to perform another operation? (y/n): ");
        scanf(" %c", &continueBanking);
    } while (tolower(continueBanking) == 'y');

    // Write updated account details back to the file
    FILE *temp = fopen("Temp.dat", "wb"); // Create a temporary file
    if (temp == NULL) {
        printf("\nError: Could not create temporary file.\n");
        fclose(fp);
        return;
    }

    struct account tempAccount;
    int found = 0;
    rewind(fp);  // Reset file pointer to the start of the file

    while (fread(&tempAccount.num, sizeof(tempAccount.num), 1, fp) == 1) {
        fread(&tempAccount.pin, sizeof(tempAccount.pin), 1, fp);
        fread(&tempAccount.balance, sizeof(tempAccount.balance), 1, fp);

        int nameLength;
        fread(&nameLength, sizeof(nameLength), 1, fp);

        tempAccount.name = (char *)malloc(nameLength);  // Allocate memory for the name
        if (tempAccount.name == NULL) {
            printf("\nMemory allocation failed while reading name.\n");
            fclose(fp);
            fclose(temp);
            return;
        }
        fread(tempAccount.name, sizeof(char), nameLength, fp);  // Read the name

        fread(&tempAccount.transaction_count, sizeof(tempAccount.transaction_count), 1, fp);
        if (tempAccount.transaction_count > 0) {
            tempAccount.transactions = (struct transaction *)malloc(tempAccount.transaction_count * sizeof(struct transaction));
            fread(tempAccount.transactions, sizeof(struct transaction), tempAccount.transaction_count, fp);
        }

        if (tempAccount.num == a.num) {
            found = 1;
            tempAccount.balance = a.balance;  // Update balance

            // Write the updated account details to the temp file
            fwrite(&tempAccount.num, sizeof(tempAccount.num), 1, temp);
            fwrite(&tempAccount.pin, sizeof(tempAccount.pin), 1, temp);
            fwrite(&tempAccount.balance, sizeof(tempAccount.balance), 1, temp);
            fwrite(&nameLength, sizeof(nameLength), 1, temp);
            fwrite(tempAccount.name, sizeof(char), nameLength, temp);
            fwrite(&tempAccount.transaction_count, sizeof(tempAccount.transaction_count), 1, temp);
            if (tempAccount.transaction_count > 0) {
                fwrite(tempAccount.transactions, sizeof(struct transaction), tempAccount.transaction_count, temp);
            }
        } else {
            // Copy unchanged account data to the temporary file
            fwrite(&tempAccount.num, sizeof(tempAccount.num), 1, temp);
            fwrite(&tempAccount.pin, sizeof(tempAccount.pin), 1, temp);
            fwrite(&tempAccount.balance, sizeof(tempAccount.balance), 1, temp);
            fwrite(&nameLength, sizeof(nameLength), 1, temp);
            fwrite(tempAccount.name, sizeof(char), nameLength, temp);
            fwrite(&tempAccount.transaction_count, sizeof(tempAccount.transaction_count), 1, temp);
            if (tempAccount.transaction_count > 0) {
                fwrite(tempAccount.transactions, sizeof(struct transaction), tempAccount.transaction_count, temp);
            }
        }

        // Free memory after processing
        free(tempAccount.name);
        if (tempAccount.transactions != NULL) {
            free(tempAccount.transactions);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("BankAcc.dat");  // Remove the original file
        rename("Temp.dat", "BankAcc.dat");  // Rename temp file to the original file
    } else {
        printf("\nAccount not found.\n");
        remove("Temp.dat");  // Remove temp file if account was not found
    }

    // Free allocated memory
    free(a.name);
    if (a.transactions != NULL) {
        free(a.transactions);
    }
}


void recordTransaction(struct account *a, const char *type, long long amount) {
    if (a->transactions == NULL) {
        printf("\nError: Transaction array not initialized.\n");
        return;
    }

    // Expand the transactions array if it's full
    if (a->transaction_count >= 100) {  // Example limit, expand if needed
        struct transaction *newTransactions = (struct transaction *)realloc(a->transactions, 
            (a->transaction_count + 100) * sizeof(struct transaction));
        if (newTransactions == NULL) {
            printf("\nError: Failed to expand transaction history.\n");
            return;
        }
        a->transactions = newTransactions;
    }

    // Record the transaction details
    strncpy(a->transactions[a->transaction_count].type, type, sizeof(a->transactions[a->transaction_count].type) - 1);
    a->transactions[a->transaction_count].type[sizeof(a->transactions[a->transaction_count].type) - 1] = '\0';
    a->transactions[a->transaction_count].amount = amount;
    a->transactions[a->transaction_count].timestamp = time(NULL);  // Current time

    a->transaction_count++;  // Increment the transaction count

    printf("Transaction recorded: %s of %lld for Account %d.\n", type, amount, a->num);
}


void showTransactions(struct account *a) {
    int i;
    if (a->transaction_count == 0 || a->transactions == NULL) {
        printf("\nNo transactions available.\n");
        return;
    }

    printf("\nTransaction History:\n");
    printf("Type            Amount        Timestamp\n");
    printf("-------------------------------------------\n");

    for (i = 0; i < a->transaction_count; i++) {
        // Format timestamp with strftime
        char formattedTime[20];
        struct tm *tm_info = localtime(&a->transactions[i].timestamp);
        strftime(formattedTime, sizeof(formattedTime), "%Y-%m-%d %H:%M:%S", tm_info);

        // Print transaction details with custom formatted timestamp
        printf("%-15s %-14lld %s\n", 
            a->transactions[i].type, 
            a->transactions[i].amount, 
            formattedTime);
    }
}
void details(struct account a, long long amount, int pointer) {
    if (pointer == 1) {
        // Display account details
        printf("\n\n....Account Details....");
        printf("\nName of the account holder = %s", a.name);
        printf("\nAccount number = %d", a.num);
        printf("\nBalance = %lld", a.balance);  // Use %lld for long long balance
    }
    else if (pointer == 2) {
        // Deposit receipt
        printf("\n\n....The receipt....");
        printf("\nName of the account holder = %s", a.name);
        printf("\nAccount number = %d", a.num);
        printf("\nThe amount added = %lld", amount);  // Use %lld for long long deposit amount
        printf("\nBalance = %lld", a.balance);  // Use %lld for long long balance
    }
    else if (pointer == 3) {
        // Withdrawal receipt
        printf("\n\n....The receipt....");
        printf("\nName of the account holder = %s", a.name);
        printf("\nAccount number = %d", a.num);
        printf("\nThe amount taken out = %lld", amount);  // Use %lld for long long withdrawal amount
        printf("\nBalance = %lld", a.balance);  // Use %lld for long long balance
    }
}
long long deposit(struct account *a, long long depositAmount) {
    if (depositAmount <= 0) {
        printf("\nInvalid deposit amount. Please enter a valid amount.\n");
        return a->balance;  // Return unchanged balance if invalid
    }

    // Ensure the balance can accommodate the deposit amount
    if (a->balance > LLONG_MAX - depositAmount) {  // Use LLONG_MAX for long long max value
        printf("\nError: Deposit amount exceeds the maximum allowed balance.\n");
        return a->balance;  // Return unchanged balance if it exceeds
    }

    // Debug print: Before deposit
    printf("DEBUG: Before deposit: Balance = %lld, Deposit Amount = %lld\n", a->balance, depositAmount);

    // Update the balance
    a->balance += depositAmount;

    // Debug print: After deposit
    printf("DEBUG: After deposit: Updated Balance = %lld\n", a->balance);

    // Confirm successful deposit
    printf("\nDeposit successful! New balance: %lld\n", a->balance);

    // Record the transaction
    if (a->transactions != NULL) {
        recordTransaction(a, "Deposit", depositAmount);  // Log the transaction
    } else {
        printf("\nError: Transaction array not initialized.\n");
    }

    return a->balance;  // Return the updated balance
}
long long withdraw(struct account *a, long long withdrawAmount) {
    if (withdrawAmount <= 0) {
        printf("\nInvalid withdrawal amount. Please enter a valid amount.\n");
        return a->balance;  // Return unchanged balance if invalid
    }

    if (withdrawAmount > a->balance) {
        printf("\nError: Insufficient balance.\n");
        return a->balance;  // Return unchanged balance if insufficient funds
    }

    // Debug print: Before withdrawal
    printf("DEBUG: Before withdrawal: Balance = %lld, Withdraw Amount = %lld\n", a->balance, withdrawAmount);

    // Update the balance
    a->balance -= withdrawAmount;

    // Debug print: After withdrawal
    printf("DEBUG: After withdrawal: Updated Balance = %lld\n", a->balance);

    // Record the transaction
    if (a->transactions != NULL) {
        recordTransaction(a, "Withdrawal", withdrawAmount);  // Log the transaction
    } else {
        printf("\nError: Transaction array not initialized.\n");
    }

    return a->balance;  // Return updated balance
}
