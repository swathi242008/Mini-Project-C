#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "bank.dat"
#define MAX_ACCOUNTS 100

struct Account
{
    int accNo;
    char firstName[30];
    char lastName[30];
    double balance;
};

void createAccount(FILE *fp);
void displayAccounts(FILE *fp);
void searchAccount(FILE *fp);
void updateAccount(FILE *fp);
void deleteAccount(FILE *fp);
int menu();

int main()
{
    FILE *fp;

    fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL)
    {
        fp = fopen(FILE_NAME, "wb+");

        if (fp == NULL)
        {
            printf("Error creating file!\n");
            return 1;
        }

        struct Account blank = {0, "", "", 0.0};

        for (int i = 0; i < MAX_ACCOUNTS; i++)
        {
            fwrite(&blank, sizeof(struct Account), 1, fp);
        }
    }

    int choice;

    while ((choice = menu()) != 6)
    {
        switch (choice)
        {
        case 1:
            createAccount(fp);
            break;

        case 2:
            displayAccounts(fp);
            break;

        case 3:
            searchAccount(fp);
            break;

        case 4:
            updateAccount(fp);
            break;

        case 5:
            deleteAccount(fp);
            break;

        default:
            printf("Invalid choice!\n");
        }
    }

    fclose(fp);

    printf("\nThank You for Using Bank System\n");

    return 0;
}

int menu()
{
    int choice;

    printf("\n====================================");
    printf("\n     BANK MANAGEMENT SYSTEM");
    printf("\n====================================");
    printf("\n1. Create New Account");
    printf("\n2. Display All Accounts");
    printf("\n3. Search Account");
    printf("\n4. Update Balance");
    printf("\n5. Delete Account");
    printf("\n6. Exit");
    printf("\n====================================");
    printf("\nEnter choice: ");

    scanf("%d", &choice);

    return choice;
}

void createAccount(FILE *fp)
{
    struct Account acc;

    printf("\nEnter Account Number (1-100): ");
    scanf("%d", &acc.accNo);

    if (acc.accNo < 1 || acc.accNo > 100)
    {
        printf("Invalid account number!\n");
        return;
    }

    fseek(fp, (acc.accNo - 1) * sizeof(struct Account), SEEK_SET);

    struct Account temp;
    fread(&temp, sizeof(struct Account), 1, fp);

    if (temp.accNo != 0)
    {
        printf("Account already exists!\n");
        return;
    }

    printf("Enter First Name: ");
    scanf("%s", acc.firstName);

    printf("Enter Last Name: ");
    scanf("%s", acc.lastName);

    printf("Enter Balance: ");
    scanf("%lf", &acc.balance);

    fseek(fp, (acc.accNo - 1) * sizeof(struct Account), SEEK_SET);

    fwrite(&acc, sizeof(struct Account), 1, fp);

    printf("Account Created Successfully!\n");
}

void displayAccounts(FILE *fp)
{
    struct Account acc;

    rewind(fp);

    printf("\n========================================================");
    printf("\n%-10s %-15s %-15s %-10s",
           "Acc No", "First Name", "Last Name", "Balance");
    printf("\n========================================================\n");

    while (fread(&acc, sizeof(struct Account), 1, fp))
    {
        if (acc.accNo != 0)
        {
            printf("%-10d %-15s %-15s %-10.2lf\n",
                   acc.accNo,
                   acc.firstName,
                   acc.lastName,
                   acc.balance);
        }
    }
}

void searchAccount(FILE *fp)
{
    int accNo;

    printf("Enter Account Number to Search: ");
    scanf("%d", &accNo);

    struct Account acc;

    fseek(fp, (accNo - 1) * sizeof(struct Account), SEEK_SET);

    fread(&acc, sizeof(struct Account), 1, fp);

    if (acc.accNo == 0)
    {
        printf("Account not found!\n");
    }
    else
    {
        printf("\nAccount Found\n");
        printf("-----------------------------\n");
        printf("Account No : %d\n", acc.accNo);
        printf("First Name : %s\n", acc.firstName);
        printf("Last Name  : %s\n", acc.lastName);
        printf("Balance    : %.2lf\n", acc.balance);
    }
}

void updateAccount(FILE *fp)
{
    int accNo;
    double amount;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    struct Account acc;

    fseek(fp, (accNo - 1) * sizeof(struct Account), SEEK_SET);

    fread(&acc, sizeof(struct Account), 1, fp);

    if (acc.accNo == 0)
    {
        printf("Account does not exist!\n");
        return;
    }

    printf("Current Balance: %.2lf\n", acc.balance);

    printf("Enter Amount to Deposit (+) or Withdraw (-): ");
    scanf("%lf", &amount);

    acc.balance += amount;

    fseek(fp, (accNo - 1) * sizeof(struct Account), SEEK_SET);

    fwrite(&acc, sizeof(struct Account), 1, fp);

    printf("Balance Updated Successfully!\n");
    printf("New Balance: %.2lf\n", acc.balance);
}


void deleteAccount(FILE *fp)
{
    int accNo;

    printf("Enter Account Number to Delete: ");
    scanf("%d", &accNo);

    struct Account acc;

    fseek(fp, (accNo - 1) * sizeof(struct Account), SEEK_SET);

    fread(&acc, sizeof(struct Account), 1, fp);

    if (acc.accNo == 0)
    {
        printf("Account not found!\n");
        return;
    }

    struct Account blank = {0, "", "", 0.0};

    fseek(fp, (accNo - 1) * sizeof(struct Account), SEEK_SET);

    fwrite(&blank, sizeof(struct Account), 1, fp);

    printf("Account Deleted Successfully!\n");
}