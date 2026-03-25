#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_NAME_LEN 50
#define MAX_TRANSACTIONS 1000
#define ACCOUNTS_FILE "accounts.txt"
#define TRANSACTIONS_FILE "transactions.txt"

struct Account {
    int accNo;
    char name[MAX_NAME_LEN];
    float balance;
};

struct Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

/* Function prototypes */
void displayMenu(void);
void loadAccountsFromFile(void);
void saveAccountsToFile(void);
int findAccountIndex(int accNo);
void createAccount(void);
void depositAmount(void);
void withdrawAmount(void);
void searchAccount(void);
void viewAccountSummary(void);
void logTransaction(int accNo, const char *type, float amount);
void showLastFiveTransactions(void);
void clearInputBuffer(void);
void trimNewline(char *str);

int main(void) {
    int choice;

    loadAccountsFromFile();

    do {
        displayMenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                depositAmount();
                break;
            case 3:
                withdrawAmount();
                break;
            case 4:
                searchAccount();
                break;
            case 5:
                viewAccountSummary();
                break;
            case 6:
                showLastFiveTransactions();
                break;
            case 7:
                saveAccountsToFile();
                printf("Accounts saved successfully. Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please select between 1 and 7.\n");
        }

    } while (choice != 7);

    return 0;
}

void displayMenu(void) {
    printf("\n========================================\n");
    printf("      MINI BANKING SYSTEM\n");
    printf("========================================\n");
    printf("1. Create Account\n");
    printf("2. Deposit Amount\n");
    printf("3. Withdraw Amount\n");
    printf("4. Search Account by AccNo\n");
    printf("5. View Account Summary\n");
    printf("6. Show Last 5 Transactions\n");
    printf("7. Save and Exit\n");
    printf("========================================\n");
}

void loadAccountsFromFile(void) {
    FILE *fp = fopen(ACCOUNTS_FILE, "r");

    if (fp == NULL) {
        return; /* First run: no file yet */
    }

    accountCount = 0;

    while (accountCount < MAX_ACCOUNTS &&
           fscanf(fp, "%d,%49[^,],%f\n",
                  &accounts[accountCount].accNo,
                  accounts[accountCount].name,
                  &accounts[accountCount].balance) == 3) {
        accountCount++;
    }

    fclose(fp);
}

void saveAccountsToFile(void) {
    FILE *fp = fopen(ACCOUNTS_FILE, "w");

    if (fp == NULL) {
        printf("Error: Could not open %s for writing.\n", ACCOUNTS_FILE);
        return;
    }

    for (int i = 0; i < accountCount; i++) {
        fprintf(fp, "%d,%s,%.2f\n",
                accounts[i].accNo,
                accounts[i].name,
                accounts[i].balance);
    }

    fclose(fp);
}

int findAccountIndex(int accNo) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accNo == accNo) {
            return i;
        }
    }
    return -1;
}

void createAccount(void) {
    struct Account newAccount;

    if (accountCount >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    printf("Enter Account Number: ");
    if (scanf("%d", &newAccount.accNo) != 1) {
        clearInputBuffer();
        printf("Invalid account number.\n");
        return;
    }

    if (findAccountIndex(newAccount.accNo) != -1) {
        printf("Error: Account number already exists.\n");
        return;
    }

    clearInputBuffer();

    printf("Enter Account Holder Name: ");
    if (fgets(newAccount.name, sizeof(newAccount.name), stdin) == NULL) {
        printf("Error reading name.\n");
        return;
    }
    trimNewline(newAccount.name);

    if (strlen(newAccount.name) == 0) {
        printf("Error: Name cannot be empty.\n");
        return;
    }

    printf("Enter Opening Balance: ");
    if (scanf("%f", &newAccount.balance) != 1) {
        clearInputBuffer();
        printf("Invalid balance.\n");
        return;
    }

    if (newAccount.balance < 0) {
        printf("Error: Opening balance cannot be negative.\n");
        return;
    }

    accounts[accountCount] = newAccount;
    accountCount++;

    saveAccountsToFile();
    logTransaction(newAccount.accNo, "CREATE", newAccount.balance);

    printf("\nAccount created successfully.\n");
    printf("AccNo   : %d\n", newAccount.accNo);
    printf("Name    : %s\n", newAccount.name);
    printf("Balance : %.2f\n", newAccount.balance);
}

void depositAmount(void) {
    int accNo;
    float amount;
    int index;

    printf("Enter Account Number: ");
    if (scanf("%d", &accNo) != 1) {
        clearInputBuffer();
        printf("Invalid account number.\n");
        return;
    }

    index = findAccountIndex(accNo);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Enter Deposit Amount: ");
    if (scanf("%f", &amount) != 1) {
        clearInputBuffer();
        printf("Invalid amount.\n");
        return;
    }

    if (amount <= 0) {
        printf("Error: Deposit amount must be greater than zero.\n");
        return;
    }

    accounts[index].balance += amount;
    saveAccountsToFile();
    logTransaction(accNo, "DEPOSIT", amount);

    printf("Deposit successful.\n");
    printf("Updated Balance: %.2f\n", accounts[index].balance);
}

void withdrawAmount(void) {
    int accNo;
    float amount;
    int index;

    printf("Enter Account Number: ");
    if (scanf("%d", &accNo) != 1) {
        clearInputBuffer();
        printf("Invalid account number.\n");
        return;
    }

    index = findAccountIndex(accNo);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Enter Withdrawal Amount: ");
    if (scanf("%f", &amount) != 1) {
        clearInputBuffer();
        printf("Invalid amount.\n");
        return;
    }

    if (amount <= 0) {
        printf("Error: Withdrawal amount must be greater than zero.\n");
        return;
    }

    if (accounts[index].balance < amount) {
        printf("Error: Insufficient balance. Withdrawal denied.\n");
        printf("Current Balance: %.2f\n", accounts[index].balance);
        return;
    }

    accounts[index].balance -= amount;
    saveAccountsToFile();
    logTransaction(accNo, "WITHDRAW", amount);

    printf("Withdrawal successful.\n");
    printf("Updated Balance: %.2f\n", accounts[index].balance);
}

void searchAccount(void) {
    int accNo;
    int index;

    printf("Enter Account Number to Search: ");
    if (scanf("%d", &accNo) != 1) {
        clearInputBuffer();
        printf("Invalid account number.\n");
        return;
    }

    index = findAccountIndex(accNo);

    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("\nAccount Found\n");
    printf("AccNo   : %d\n", accounts[index].accNo);
    printf("Name    : %s\n", accounts[index].name);
    printf("Balance : %.2f\n", accounts[index].balance);
}

void viewAccountSummary(void) {
    if (accountCount == 0) {
        printf("No accounts available.\n");
        return;
    }

    printf("\n============= ACCOUNT SUMMARY =============\n");
    printf("%-10s %-20s %-12s\n", "AccNo", "Name", "Balance");
    printf("-------------------------------------------\n");

    for (int i = 0; i < accountCount; i++) {
        printf("%-10d %-20s %-12.2f\n",
               accounts[i].accNo,
               accounts[i].name,
               accounts[i].balance);
    }

    printf("-------------------------------------------\n");
    printf("Total Accounts: %d\n", accountCount);
}

void logTransaction(int accNo, const char *type, float amount) {
    FILE *fp = fopen(TRANSACTIONS_FILE, "a");
    time_t now;
    struct tm *localTime;
    char timeBuffer[40];

    if (fp == NULL) {
        printf("Warning: Could not open %s for logging.\n", TRANSACTIONS_FILE);
        return;
    }

    now = time(NULL);
    localTime = localtime(&now);

    if (localTime == NULL) {
        fclose(fp);
        printf("Warning: Could not get local time.\n");
        return;
    }

    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", localTime);

    fprintf(fp, "%d,%s,%.2f,%s\n", accNo, type, amount, timeBuffer);
    fclose(fp);
}

void showLastFiveTransactions(void) {
    int accNo;
    FILE *fp;
    char lines[MAX_TRANSACTIONS][200];
    int count = 0;
    int found = 0;
    int printed = 0;

    printf("Enter Account Number: ");
    if (scanf("%d", &accNo) != 1) {
        clearInputBuffer();
        printf("Invalid account number.\n");
        return;
    }

    fp = fopen(TRANSACTIONS_FILE, "r");
    if (fp == NULL) {
        printf("No transaction log found.\n");
        return;
    }

    while (count < MAX_TRANSACTIONS &&
           fgets(lines[count], sizeof(lines[count]), fp) != NULL) {
        count++;
    }
    fclose(fp);

    printf("\nLast 5 Transactions for Account %d\n", accNo);
    printf("------------------------------------------------------------\n");

    for (int i = count - 1; i >= 0 && printed < 5; i--) {
        int fileAccNo;
        char type[30];
        float amount;
        char timestamp[50];

        if (sscanf(lines[i], "%d,%29[^,],%f,%49[^\n]",
                   &fileAccNo, type, &amount, timestamp) == 4) {
            if (fileAccNo == accNo) {
                printf("Type: %-10s Amount: %-10.2f Date/Time: %s\n",
                       type, amount, timestamp);
                printed++;
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No transactions found for this account.\n");
    }

    printf("------------------------------------------------------------\n");
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard invalid input */
    }
}

void trimNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}