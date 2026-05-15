#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// structure
struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
    int pin;   // SECURITY PIN
};

// function prototypes
unsigned int enterChoice(void);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);
int checkPin(struct clientData client);

// NEW FUNCTIONS
void qrTransaction(FILE *fPtr);
void generateQRCode(unsigned int acc, double amount);

// MAIN FUNCTION
int main()
{
    FILE *cfPtr;
    unsigned int choice;

    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        printf("File could not be opened.\n");
        exit(EXIT_FAILURE);
    }

    while ((choice = enterChoice()) != 6)
    {
        switch (choice)
        {
        case 1:
            textFile(cfPtr);
            break;

        case 2:
            updateRecord(cfPtr);
            break;

        case 3:
            newRecord(cfPtr);
            break;

        case 4:
            deleteRecord(cfPtr);
            break;

        case 5:
            qrTransaction(cfPtr);
            break;

        default:
            printf("Invalid choice\n");
        }
    }

    fclose(cfPtr);
    return 0;
}

// MENU
unsigned int enterChoice(void)
{
    unsigned int choice;

    printf("\n====== BANK MANAGEMENT SYSTEM ======\n");
    printf("1 - Create text file\n");
    printf("2 - Update account\n");
    printf("3 - Add new account\n");
    printf("4 - Delete account\n");
    printf("5 - QR Code Transaction\n");
    printf("6 - Exit\n");

    printf("Enter choice: ");

    if (scanf("%u", &choice) != 1)
    {
        while (getchar() != '\n');
        return 0;
    }

    return choice;
}

// SECURITY PIN CHECK
int checkPin(struct clientData client)
{
    int enteredPin, attempts = 3;

    while (attempts > 0)
    {
        printf("Enter Security PIN: ");
        scanf("%d", &enteredPin);

        if (enteredPin == client.pin)
        {
            printf("PIN Verified Successfully!\n");
            return 1;
        }

        attempts--;
        printf("Wrong PIN! Attempts left: %d\n", attempts);
    }

    printf("Access denied!\n");
    return 0;
}

// CREATE TEXT FILE
void textFile(FILE *readPtr)
{
    FILE *writePtr;
    struct clientData client;

    if ((writePtr = fopen("accounts.txt", "w")) == NULL)
    {
        printf("File could not be created.\n");
        return;
    }

    rewind(readPtr);

    fprintf(writePtr, "%-6s%-16s%-11s%10s\n",
            "Acct", "Last Name", "First Name", "Balance");

    while (fread(&client, sizeof(struct clientData), 1, readPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            fprintf(writePtr, "%-6d%-16s%-11s%10.2f\n",
                    client.acctNum,
                    client.lastName,
                    client.firstName,
                    client.balance);
        }
    }

    fclose(writePtr);
}

// UPDATE ACCOUNT
void updateRecord(FILE *fPtr)
{
    unsigned int account;
    double transaction;
    struct clientData client;

    printf("Enter account number (1-100): ");
    scanf("%d", &account);

    fseek(fPtr,
          (account - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found.\n");
        return;
    }

    // PIN CHECK
    if (!checkPin(client))
        return;

    printf("Current Balance: %.2f\n",
           client.balance);

    printf("Enter amount (+deposit / -withdraw): ");
    scanf("%lf", &transaction);

    if (client.balance + transaction < 0)
    {
        printf("Insufficient balance!\n");
        return;
    }

    client.balance += transaction;

    fseek(fPtr,
          -sizeof(struct clientData),
          SEEK_CUR);

    fwrite(&client,
           sizeof(struct clientData),
           1,
           fPtr);

    printf("Updated balance: %.2f\n",
           client.balance);
}

// ADD NEW ACCOUNT
void newRecord(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0, 0};

    unsigned int account;

    printf("Enter account number (1-100): ");
    scanf("%d", &account);

    fseek(fPtr,
          (account - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum != 0)
    {
        printf("Account already exists.\n");
        return;
    }

    printf("Enter lastname firstname balance SECURITY_PIN:\n");

    scanf("%14s %9s %lf %d",
          client.lastName,
          client.firstName,
          &client.balance,
          &client.pin);

    client.acctNum = account;

    fseek(fPtr,
          (account - 1) * sizeof(struct clientData),
          SEEK_SET);

    fwrite(&client,
           sizeof(struct clientData),
           1,
           fPtr);

    printf("Account created successfully!\n");
}

// DELETE ACCOUNT
void deleteRecord(FILE *fPtr)
{
    struct clientData client;
    struct clientData blank = {0, "", "", 0.0, 0};

    unsigned int account;

    printf("Enter account number to delete: ");
    scanf("%d", &account);

    fseek(fPtr,
          (account - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found.\n");
        return;
    }

    // PIN CHECK
    if (!checkPin(client))
        return;

    fseek(fPtr,
          (account - 1) * sizeof(struct clientData),
          SEEK_SET);

    fwrite(&blank,
           sizeof(struct clientData),
           1,
           fPtr);

    printf("Account deleted successfully!\n");
}

// QR CODE GENERATOR
void generateQRCode(unsigned int acc, double amount)
{
    printf("\n========= QR CODE =========\n");

    printf("| ###################### |\n");
    printf("| ##  ##  ####  ##  ## |\n");
    printf("| ######  ##    ###### |\n");
    printf("| ##  ##  ####  ##  ## |\n");
    printf("| ###################### |\n");

    printf("\nSCAN TO PAY\n");
    printf("Account : %u\n", acc);
    printf("Amount  : %.2f\n", amount);

    printf("===========================\n");
}

// QR TRANSACTION
void qrTransaction(FILE *fPtr)
{
    struct clientData client;

    unsigned int account;
    double amount;

    printf("Enter account number: ");
    scanf("%u", &account);

    fseek(fPtr,
          (account - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found.\n");
        return;
    }

    // PIN VERIFICATION
    if (!checkPin(client))
        return;

    printf("Enter amount for QR transaction: ");
    scanf("%lf", &amount);

    if (amount > client.balance)
    {
        printf("Insufficient balance!\n");
        return;
    }

    // GENERATE QR
    generateQRCode(account, amount);

    // PROCESS PAYMENT
    client.balance -= amount;

    fseek(fPtr,
          -sizeof(struct clientData),
          SEEK_CUR);

    fwrite(&client,
           sizeof(struct clientData),
           1,
           fPtr);

    printf("QR Transaction Successful!\n");
    printf("Remaining Balance: %.2f\n",
           client.balance);
}