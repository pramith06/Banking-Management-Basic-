#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

// Structure to store account information
struct Account {
    int accountNumber;
    char name[50];
    float balance;
};

// Function prototypes
void deposit(struct Account accounts[], int count);
void withdraw(struct Account accounts[], int count);
void checkBalance(struct Account accounts[], int count);
void displayAccounts(struct Account accounts[], int count);
int findAccountIndex(struct Account accounts[], int count, int accountNumber);
void transferMoney(struct Account accounts[], int count);
void addAccount(struct Account accounts[], int *count);
int isAccountNumberUnique(struct Account accounts[], int count, int accountNumber);
int isNameUnique(struct Account accounts[], int count, const char *name);

int main() {
    struct Account accounts[MAX_ACCOUNTS];
    int accountCount = 10;  // Initial number of predefined accounts
    
    // Predefined accounts given by the user in the source code
    accounts[0] = (struct Account) {1, "Rahul Sharma", 1800.0};  
    accounts[1] = (struct Account) {2, "Priya Nair", 2100.0};  
    accounts[2] = (struct Account) {3, "Amit Patel", 750.0};  
    accounts[3] = (struct Account) {4, "Neha Gupta", 2300.0};  
    accounts[4] = (struct Account) {5, "Rohan Verma", 1500.0};  
    accounts[5] = (struct Account) {6, "Sneha Iyer", 600.0};  
    accounts[6] = (struct Account) {7, "Arjun Reddy", 2200.0};  
    accounts[7] = (struct Account) {8, "Anjali Desai", 1000.0};  
    accounts[8] = (struct Account) {9, "Karan Singh", 900.0};  
    accounts[9] = (struct Account) {10, "Pooja Mehta", 2000.0};  

    
    int choice;

    while (1) {
        printf("\n--- Banking Management System ---\n");
        printf("1. Deposit Money\n");
        printf("2. Withdraw Money\n");
        printf("3. Check Balance\n");
        printf("4. Display All Accounts\n");
        printf("5. Transfer Money\n");
        printf("6. Add New Account\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                deposit(accounts, accountCount);
                break;
            case 2:
                withdraw(accounts, accountCount);
                break;
            case 3:
                checkBalance(accounts, accountCount);
                break;
            case 4:
                displayAccounts(accounts, accountCount);
                break;
            case 5:
                transferMoney(accounts, accountCount);
                break;
            case 6:
                addAccount(accounts, &accountCount);
                break;
            case 7:
                printf("Exiting... Thank you for using our service.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Function to deposit money into an account
void deposit(struct Account accounts[], int count) {
    int accountNumber;
    float amount;

    printf("Enter account number: ");
    scanf("%d", &accountNumber);

    int index = findAccountIndex(accounts, count, accountNumber);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    if (amount > 0) {
        accounts[index].balance += amount;
        printf("Deposited %.2f into account %d Successfully.\nNew balance: %.2f\n", amount, accountNumber, accounts[index].balance);
    } else {
        printf("Invalid deposit amount.\n");
    }
}

// Function to withdraw money from an account
void withdraw(struct Account accounts[], int count) {
    int accountNumber;
    float amount;

    printf("Enter account number: ");
    scanf("%d", &accountNumber);

    int index = findAccountIndex(accounts, count, accountNumber);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount > 0 && amount <= accounts[index].balance) {
        accounts[index].balance -= amount;
        printf("Withdrew %.2f from account %d. New balance: %.2f\n", amount, accountNumber, accounts[index].balance);
    } else if (amount > accounts[index].balance) {
        printf("Insufficient balance.\n");
    } else {
        printf("Invalid withdraw amount.\n");
    }
}

// Function to check balance of an account
void checkBalance(struct Account accounts[], int count) {
    int accountNumber;

    printf("Enter account number: ");
    scanf("%d", &accountNumber);

    int index = findAccountIndex(accounts, count, accountNumber);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Account Number: %d\n", accountNumber);
    printf("Account Holder: %s\n", accounts[index].name);
    printf("Balance: %.2f\n", accounts[index].balance);
}

// Function to display all accounts
void displayAccounts(struct Account accounts[], int count) {
    if (count == 0) {
        printf("No accounts available.\n");
        return;
    }

    printf("\n--- Account Details ---\n");
    for (int i = 0; i < count; i++) {
        printf("Account Number: %d\n", accounts[i].accountNumber);
        printf("Account Holder: %s\n", accounts[i].name);
        printf("Balance: %.2f\n\n", accounts[i].balance);
    }
}

// Function to transfer money between two accounts
void transferMoney(struct Account accounts[], int count) {
    int fromAccount, toAccount;
    float amount;

    printf("Enter the account number to transfer from: ");
    scanf("%d", &fromAccount);

    int fromIndex = findAccountIndex(accounts, count, fromAccount);
    if (fromIndex == -1) {
        printf("Source account not found.\n");
        return;
    }

    printf("Enter the account number to transfer to: ");
    scanf("%d", &toAccount);

    int toIndex = findAccountIndex(accounts, count, toAccount);
    if (toIndex == -1) {
        printf("Destination account not found.\n");
        return;
    }

    printf("Enter amount to transfer: ");
    scanf("%f", &amount);

    if (amount > 0 && amount <= accounts[fromIndex].balance) {
        accounts[fromIndex].balance -= amount;
        accounts[toIndex].balance += amount;
        printf("Transferred %.2f from account %d to account %d.\n", amount, fromAccount, toAccount);
        printf("New balance of account %d: %.2f\n", fromAccount, accounts[fromIndex].balance);
        printf("New balance of account %d: %.2f\n", toAccount, accounts[toIndex].balance);
    } else if (amount > accounts[fromIndex].balance) {
        printf("Insufficient balance in source account.\n");
    } else {
        printf("Invalid transfer amount.\n");
    }
}

// Function to find account index by account number
int findAccountIndex(struct Account accounts[], int count, int accountNumber) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            return i;
        }
    }
    return -1; // Account not found
}

// Function to add a new account
void addAccount(struct Account accounts[], int *count) {
    if (*count >= MAX_ACCOUNTS) {
        printf("Maximum account limit reached. Cannot add more accounts.\n");
        return;
    }

    int accountNumber;
    char name[50];
    float balance;

    printf("Enter new account number: ");
    scanf("%d", &accountNumber);

    // Ensure unique account number
    if (!isAccountNumberUnique(accounts, *count, accountNumber)) {
        printf("Account number already exists. Please try again with a different number.\n");
        return;
    }

    printf("Enter account holder name: ");
    getchar();  // Clear the buffer
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;  // Remove newline character from the name

    // Ensure unique account holder name
    if (!isNameUnique(accounts, *count, name)) {
        printf("Account holder name already exists. Please try again with a different name.\n");
        return;
    }

    printf("Enter initial balance: ");
    scanf("%f", &balance);

    // Add the new account
    accounts[*count].accountNumber = accountNumber;
    strcpy(accounts[*count].name, name);
    accounts[*count].balance = balance;
    (*count)++;

    printf("Account created successfully!\n");
}

// Function to check if the account number is unique
int isAccountNumberUnique(struct Account accounts[], int count, int accountNumber) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            return 0;  // Account number is not unique
        }
    }
    return 1;  // Account number is unique
}

// Function to check if the account holder name is unique
int isNameUnique(struct Account accounts[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return 0;  // Name is not unique
        }
    }
    return 1;  // Name is unique
}
