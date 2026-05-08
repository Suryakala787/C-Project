#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNo;
    char name[30];
    int pin;
    float balance;
};

/* Function Prototypes */
void createAccount();
int authenticate(int accNo, int pin);
void atmMenu(int accNo);
void updateAccount(struct Account acc);

int main() {
    int choice, accNo, pin;

    while (1) {
        printf("\n===== ATM SIMULATION SYSTEM =====");
        printf("\n1. Create Account");
        printf("\n2. ATM Login");
        printf("\n3. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            createAccount();
            break;

        case 2:
            printf("\nEnter Account Number: ");
            scanf("%d", &accNo);
            printf("Enter PIN: ");
            scanf("%d", &pin);

            if (authenticate(accNo, pin)) {
                atmMenu(accNo);
            } else {
                printf("\n❌ Invalid Account Number or PIN\n");
            }
            break;

        case 3:
            exit(0);

        default:
            printf("\nInvalid choice!\n");
        }
    }
}

/* Create New Account */
void createAccount() {
    FILE *fp;
    struct Account acc;

    fp = fopen("accounts.dat", "ab");

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNo);
    printf("Enter Name: ");
    scanf("%s", acc.name);
    printf("Set 4-digit PIN: ");
    scanf("%d", &acc.pin);
    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("\n✅ Account Created Successfully!\n");
}

/* Authenticate User */
int authenticate(int accNo, int pin) {
    FILE *fp;
    struct Account acc;

    fp = fopen("accounts.dat", "rb");
    if (fp == NULL) return 0;

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo && acc.pin == pin) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* ATM Menu */
void atmMenu(int accNo) {
    FILE *fp;
    struct Account acc;
    int choice;
    float amount;

    fp = fopen("accounts.dat", "rb+");

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            do {
                printf("\n===== ATM MENU =====");
                printf("\n1. Balance Enquiry");
                printf("\n2. Deposit");
                printf("\n3. Withdraw");
                printf("\n4. Exit");
                printf("\nEnter choice: ");
                scanf("%d", &choice);

                switch (choice) {
                case 1:
                    printf("\nCurrent Balance: %.2f\n", acc.balance);
                    break;

                case 2:
                    printf("Enter Deposit Amount: ");
                    scanf("%f", &amount);
                    acc.balance += amount;
                    printf("✅ Amount Deposited Successfully!\n");
                    updateAccount(acc);
                    break;

                case 3:
                    printf("Enter Withdrawal Amount: ");
                    scanf("%f", &amount);
                    if (amount <= acc.balance) {
                        acc.balance -= amount;
                        printf("✅ Please collect your cash\n");
                        updateAccount(acc);
                    } else {
                        printf("❌ Insufficient Balance\n");
                    }
                    break;

                case 4:
                    fclose(fp);
                    return;

                default:
                    printf("\nInvalid choice!\n");
                }
            } while (choice != 4);
        }
    }
    fclose(fp);
}

/* Update Account in File */
void updateAccount(struct Account acc) {
    FILE *fp;
    struct Account temp;

    fp = fopen("accounts.dat", "rb+");

    while (fread(&temp, sizeof(temp), 1, fp)) {
        if (temp.accNo == acc.accNo) {
            fseek(fp, -sizeof(temp), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);
            break;
        }
    }
    fclose(fp);
}
u