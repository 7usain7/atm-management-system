#include "header.h"

const char *RECORDS = "./data/records.txt";

int getAccountFromFile(FILE *ptr, char name[50], struct Record *r)
{
    return fscanf(ptr, "%d %d %s %d %d/%d/%d %s %d %lf %s",
                  &r->id,
                  &r->userId,
                  name,
                  &r->accountNbr,
                  &r->deposit.month,
                  &r->deposit.day,
                  &r->deposit.year,
                  r->country,
                  &r->phone,
                  &r->amount,
                  r->accountType) == 11;
}

void saveAccountToFile(FILE *ptr, struct User u, struct Record r)
{
    fprintf(ptr, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n\n",
            r.id,
            u.id,
            u.name,
            r.accountNbr,
            r.deposit.month,
            r.deposit.day,
            r.deposit.year,
            r.country,
            r.phone,
            r.amount,
            r.accountType);
}

int getNextRecordId(void)
{
    FILE *fp = fopen(RECORDS, "r");
    if (fp == NULL)
    {
        return 0;
    }

    int maxId = -1;
    char userName[100];
    struct Record r;
    while (getAccountFromFile(fp, userName, &r))
    {
        if (r.id > maxId)
        {
            maxId = r.id;
        }
    }

    fclose(fp);
    return maxId + 1;
}

struct RecordWithUser {
    struct Record r;
    char name[100];
};

struct RecordWithUser *loadAllRecords(int *count)
{
    FILE *pf = fopen(RECORDS, "r");
    if (pf == NULL)
    {
        *count = 0;
        return NULL;
    }

    int capacity = 10;
    *count = 0;
    struct RecordWithUser *list = malloc(capacity * sizeof(struct RecordWithUser));
    if (!list)
    {
        fclose(pf);
        return NULL;
    }

    struct Record r;
    char name[100];
    while (getAccountFromFile(pf, name, &r))
    {
        if (*count >= capacity)
        {
            capacity *= 2;
            struct RecordWithUser *newList = realloc(list, capacity * sizeof(struct RecordWithUser));
            if (!newList)
            {
                free(list);
                fclose(pf);
                return NULL;
            }
            list = newList;
        }
        list[*count].r = r;
        strcpy(list[*count].name, name);
        (*count)++;
    }

    fclose(pf);
    return list;
}

int saveAllRecords(struct RecordWithUser *list, int count)
{
    FILE *pf = fopen(RECORDS, "w");
    if (pf == NULL)
        return 0;

    for (int i = 0; i < count; i++)
    {
        struct User dummyUser;
        dummyUser.id = list[i].r.userId;
        strcpy(dummyUser.name, list[i].name);
        saveAccountToFile(pf, dummyUser, list[i].r);
    }

    fclose(pf);
    return 1;
}

void updateAccountInfo(struct User u)
{
    int count = 0;
    struct RecordWithUser *list = loadAllRecords(&count);
    int targetAccNbr;
    int targetIndex = -1;

    system("clear");
    printf("\n\n\t\t======= Update Account Information =======\n\n");

    printf("\t\tEnter account number to update (or 0 to cancel): ");
    targetAccNbr = readIntInput();
    if (targetAccNbr == 0)
    {
        if (list) free(list);
        mainMenu(u);
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (strcmp(list[i].name, u.name) == 0 && list[i].r.accountNbr == targetAccNbr)
        {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1)
    {
        if (list) free(list);
        stayOrReturn(0, updateAccountInfo, u);
        return;
    }

    while (1)
    {
        printf("\n\t\tWhich field do you want to update?\n");
        printf("\t\t[1] Phone number\n");
        printf("\t\t[2] Country\n");
        printf("\t\t[0] Cancel and return to main menu\n");
        printf("\n\t\tEnter choice: ");

        int choice = readIntInput();
        if (choice == 0)
        {
            if (list) free(list);
            mainMenu(u);
            return;
        }
        else if (choice == 1)
        {
            printf("\n\t\tEnter new phone number: ");
            list[targetIndex].r.phone = readIntInput();
            break;
        }
        else if (choice == 2)
        {
            printf("\n\t\tEnter new country: ");
            readStringInput(list[targetIndex].r.country, sizeof(list[targetIndex].r.country));
            break;
        }
        else
        {
            printf("\n\t\t✖ Invalid choice! Please enter 1 for Phone number, 2 for Country, or 0 to cancel.\n");
        }
    }

    saveAllRecords(list, count);
    if (list) free(list);

    success(u);
}

void checkAccountDetails(struct User u)
{
    int count = 0;
    struct RecordWithUser *list = loadAllRecords(&count);
    int targetAccNbr;
    int targetIndex = -1;

    system("clear");
    printf("\n\n\t\t======= Check Account Details =======\n\n");

    printf("\t\tEnter account number (or 0 to cancel): ");
    targetAccNbr = readIntInput();
    if (targetAccNbr == 0)
    {
        if (list) free(list);
        mainMenu(u);
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (strcmp(list[i].name, u.name) == 0 && list[i].r.accountNbr == targetAccNbr)
        {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1)
    {
        if (list) free(list);
        stayOrReturn(0, checkAccountDetails, u);
        return;
    }

    struct Record r = list[targetIndex].r;
    if (list) free(list);

    printf("\n\t\t_____________________\n");
    printf("\n\t\tAccount number: %d\n", r.accountNbr);
    printf("\t\tDeposit Date: %02d/%02d/%d\n", r.deposit.month, r.deposit.day, r.deposit.year);
    printf("\t\tCountry: %s\n", r.country);
    printf("\t\tPhone number: %d\n", r.phone);
    printf("\t\tAmount deposited: $%.2f\n", r.amount);
    printf("\t\tType Of Account: %s\n", r.accountType);

    if (strcmp(r.accountType, "saving") == 0 || strcmp(r.accountType, "savings") == 0)
    {
        double interest = (r.amount * 0.07) / 12.0;
        printf("\n\t\tYou will get $%.2f as interest on day %d of every month\n", interest, r.deposit.day);
    }
    else if (strcmp(r.accountType, "fixed01") == 0)
    {
        double interest = r.amount * 0.04;
        printf("\n\t\tYou will get $%.2f as interest on %d/%d/%d\n", interest, r.deposit.month, r.deposit.day, r.deposit.year + 1);
    }
    else if (strcmp(r.accountType, "fixed02") == 0)
    {
        double interest = r.amount * 0.05 * 2.0;
        printf("\n\t\tYou will get $%.2f as interest on %d/%d/%d\n", interest, r.deposit.month, r.deposit.day, r.deposit.year + 2);
    }
    else if (strcmp(r.accountType, "fixed03") == 0)
    {
        double interest = r.amount * 0.08 * 3.0;
        printf("\n\t\tYou will get $%.2f as interest on %d/%d/%d\n", interest, r.deposit.month, r.deposit.day, r.deposit.year + 3);
    }
    else if (strcmp(r.accountType, "current") == 0)
    {
        printf("\n\t\tYou will not get interests because the account is of type current\n");
    }

    success(u);
}

void makeTransaction(struct User u)
{
    int count = 0;
    struct RecordWithUser *list = loadAllRecords(&count);
    int targetAccNbr;
    int targetIndex = -1;

    system("clear");
    printf("\n\n\t\t======= Make Transaction =======\n\n");

    printf("\t\tEnter account number (or 0 to cancel): ");
    targetAccNbr = readIntInput();
    if (targetAccNbr == 0)
    {
        if (list) free(list);
        mainMenu(u);
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (strcmp(list[i].name, u.name) == 0 && list[i].r.accountNbr == targetAccNbr)
        {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1)
    {
        if (list) free(list);
        stayOrReturn(0, makeTransaction, u);
        return;
    }

    // Check fixed account restriction
    char *type = list[targetIndex].r.accountType;
    if (strcmp(type, "fixed01") == 0 || strcmp(type, "fixed02") == 0 || strcmp(type, "fixed03") == 0)
    {
        printf("\n\t\t✖ Transactions are not allowed for fixed accounts!\n");
        if (list) free(list);
        stayOrReturn(1, makeTransaction, u);
        return;
    }

    while (1)
    {
        printf("\n\t\tChoose transaction type:\n");
        printf("\t\t[1] Deposit\n");
        printf("\t\t[2] Withdraw\n");
        printf("\t\t[0] Cancel and return to main menu\n");
        printf("\n\t\tEnter choice: ");

        int choice = readIntInput();
        if (choice == 0)
        {
            if (list) free(list);
            mainMenu(u);
            return;
        }
        else if (choice == 1)
        {
            // Deposit
            while (1)
            {
                printf("\n\t\tEnter amount to deposit: $");
                char amtStr[50];
                double depAmount = 0.0;
                readStringInput(amtStr, sizeof(amtStr));
                if (sscanf(amtStr, "%lf", &depAmount) == 1 && depAmount > 0)
                {
                    list[targetIndex].r.amount += depAmount;
                    printf("\n\t\t✔ Deposited $%.2f. New balance: $%.2f\n", depAmount, list[targetIndex].r.amount);
                    break;
                }
                printf("\t\t✖ Invalid amount! Deposit amount must be positive.\n");
            }
            break;
        }
        else if (choice == 2)
        {
            // Withdraw
            while (1)
            {
                printf("\n\t\tEnter amount to withdraw: $");
                char amtStr[50];
                double withAmount = 0.0;
                readStringInput(amtStr, sizeof(amtStr));
                if (sscanf(amtStr, "%lf", &withAmount) == 1 && withAmount > 0)
                {
                    if (withAmount > list[targetIndex].r.amount)
                    {
                        printf("\t\t✖ You cannot withdraw $%.2f! Available balance is $%.2f.\n", withAmount, list[targetIndex].r.amount);
                        continue;
                    }
                    list[targetIndex].r.amount -= withAmount;
                    printf("\n\t\t✔ Withdrew $%.2f. New balance: $%.2f\n", withAmount, list[targetIndex].r.amount);
                    break;
                }
                printf("\t\t✖ Invalid amount! Withdrawal amount must be positive.\n");
            }
            break;
        }
        else
        {
            printf("\n\t\t✖ Invalid choice! Please enter 1 for Deposit, 2 for Withdraw, or 0 to cancel.\n");
        }
    }

    saveAllRecords(list, count);
    if (list) free(list);

    success(u);
}

void removeAccount(struct User u)
{
    int count = 0;
    struct RecordWithUser *list = loadAllRecords(&count);
    int targetAccNbr;
    int targetIndex = -1;

    system("clear");
    printf("\n\n\t\t======= Remove Existing Account =======\n\n");

    printf("\t\tEnter account number to remove (or 0 to cancel): ");
    targetAccNbr = readIntInput();
    if (targetAccNbr == 0)
    {
        if (list) free(list);
        mainMenu(u);
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (strcmp(list[i].name, u.name) == 0 && list[i].r.accountNbr == targetAccNbr)
        {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1)
    {
        if (list) free(list);
        stayOrReturn(0, removeAccount, u);
        return;
    }

    for (int i = targetIndex; i < count - 1; i++)
    {
        list[i] = list[i + 1];
    }
    count--;

    saveAllRecords(list, count);
    if (list) free(list);

    success(u);
}

void transferOwnership(struct User u)
{
    int count = 0;
    struct RecordWithUser *list = loadAllRecords(&count);
    int targetAccNbr;
    int targetIndex = -1;

    system("clear");
    printf("\n\n\t\t======= Transfer Account Ownership =======\n\n");

    printf("\t\tEnter account number to transfer (or 0 to cancel): ");
    targetAccNbr = readIntInput();
    if (targetAccNbr == 0)
    {
        if (list) free(list);
        mainMenu(u);
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (strcmp(list[i].name, u.name) == 0 && list[i].r.accountNbr == targetAccNbr)
        {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1)
    {
        if (list) free(list);
        stayOrReturn(0, transferOwnership, u);
        return;
    }

    struct User recipientUser;
    char recipientName[50];

    while (1)
    {
        printf("\n\t\tWhich user do you want to transfer ownership to (or 0 to cancel): ");
        readStringInput(recipientName, sizeof(recipientName));

        if (strcmp(recipientName, "0") == 0)
        {
            if (list) free(list);
            mainMenu(u);
            return;
        }

        if (!getUserByName(recipientName, &recipientUser))
        {
            printf("\t\t✖ User '%s' does not exist!\n", recipientName);
            continue;
        }

        if (strcmp(recipientUser.name, u.name) == 0)
        {
            printf("\t\t✖ You already own this account!\n");
            continue;
        }

        int recipientAlreadyHasAcc = 0;
        for (int i = 0; i < count; i++)
        {
            if (strcmp(list[i].name, recipientUser.name) == 0 && list[i].r.accountNbr == targetAccNbr)
            {
                recipientAlreadyHasAcc = 1;
                break;
            }
        }

        if (recipientAlreadyHasAcc)
        {
            printf("\t\t✖ User '%s' already owns an account with number %d!\n", recipientUser.name, targetAccNbr);
            continue;
        }

        break;
    }

    // Reassign ownership
    list[targetIndex].r.userId = recipientUser.id;
    strcpy(list[targetIndex].name, recipientUser.name);

    saveAllRecords(list, count);
    if (list) free(list);

    printf("\n\t\t✔ Account %d ownership transferred to %s!\n", targetAccNbr, recipientUser.name);
    success(u);
}


void stayOrReturn(int notGood, void f(struct User u), struct User u)
{
    int option;
    if (notGood == 0)
    {
        system("clear");
        printf("\n\t\t✖ Record not found!!\n");
        while (1)
        {
            printf("\n\t\tEnter 0 to try again, 1 to return to main menu, 2 to exit: ");
            option = readIntInput();
            if (option == 0)
            {
                f(u);
                return;
            }
            else if (option == 1)
            {
                return;
            }
            else if (option == 2)
            {
                exit(0);
            }
            else
            {
                printf("\n\t\tInsert a valid operation!\n");
            }
        }
    }
    else
    {
        while (1)
        {
            printf("\n\t\tEnter 1 to go to main menu and 0 to exit: ");
            option = readIntInput();
            if (option == 1)
            {
                return;
            }
            else if (option == 0)
            {
                exit(0);
            }
            else
            {
                printf("\n\t\tInsert a valid operation!\n");
            }
        }
    }
}

void success(struct User u)
{
    (void)u;
    int option;
    printf("\n\t\t✔ Success!\n\n");
    while (1)
    {
        printf("\t\tEnter 1 to go to main menu and 0 to exit: ");
        option = readIntInput();
        if (option == 1)
        {
            return;
        }
        else if (option == 0)
        {
            exit(0);
        }
        else
        {
            printf("\n\t\tInsert a valid operation!\n");
        }
    }
}

int isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int isValidDate(int month, int day, int year)
{
    if (year < 1900 || year > 2100)
        return 0;
    if (month < 1 || month > 12)
        return 0;
    if (day < 1)
        return 0;

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
    {
        if (day > 29)
            return 0;
    }
    else
    {
        if (day > daysInMonth[month])
            return 0;
    }
    return 1;
}

void createNewAcc(struct User u)
{
    struct Record r;
    struct Record cr;
    char userName[50];
    char dateStr[50];
    char typeInput[50];

    r.id = getNextRecordId();
    r.userId = u.id;

    system("clear");
    printf("\n\n\t\t======= Create New Account =======\n\n");

    // 1. Date Prompt
    while (1)
    {
        printf("\t\tEnter today's date (mm/dd/yyyy): ");
        readStringInput(dateStr, sizeof(dateStr));
        if (sscanf(dateStr, "%d/%d/%d", &r.deposit.month, &r.deposit.day, &r.deposit.year) == 3)
        {
            if (isValidDate(r.deposit.month, r.deposit.day, r.deposit.year))
            {
                break;
            }
        }
        printf("\t\t✖ Invalid date! Please enter a valid calendar date in mm/dd/yyyy format.\n");
    }

    // 2. Account Number & Duplicate Check
    while (1)
    {
        printf("\n\t\tEnter account number: ");
        r.accountNbr = readIntInput();
        if (r.accountNbr <= 0)
        {
            printf("\t\t✖ Account number must be a positive integer!\n");
            continue;
        }

        FILE *pf = fopen(RECORDS, "r");
        int exists = 0;
        if (pf != NULL)
        {
            while (getAccountFromFile(pf, userName, &cr))
            {
                if (strcmp(userName, u.name) == 0 && cr.accountNbr == r.accountNbr)
                {
                    exists = 1;
                    break;
                }
            }
            fclose(pf);
        }

        if (exists)
        {
            printf("\n\t\t✖ This Account already exists for this user\n\n");
            printf("\t\tEnter 0 to try another account number, 1 to return to main menu: ");
            int opt = readIntInput();
            if (opt != 0)
            {
                mainMenu(u);
                return;
            }
            continue;
        }
        break;
    }

    // 3. Country
    printf("\n\t\tEnter country: ");
    readStringInput(r.country, sizeof(r.country));

    // 4. Phone Number
    printf("\n\t\tEnter phone number: ");
    r.phone = readIntInput();

    // 5. Amount
    while (1)
    {
        printf("\n\t\tEnter amount to deposit: $");
        char amtStr[50];
        readStringInput(amtStr, sizeof(amtStr));
        if (sscanf(amtStr, "%lf", &r.amount) == 1 && r.amount >= 0)
        {
            break;
        }
        printf("\t\t✖ Invalid amount! Please enter a non-negative number.\n");
    }

    // 6. Type of Account with Number or Name choices
    while (1)
    {
        printf("\n\t\tChoose type of account:\n");
        printf("\t\t[1] saving\n");
        printf("\t\t[2] current\n");
        printf("\t\t[3] fixed01 (for 1 year)\n");
        printf("\t\t[4] fixed02 (for 2 years)\n");
        printf("\t\t[5] fixed03 (for 3 years)\n");
        printf("\t\t[0] Cancel and return to main menu\n");
        printf("\n\t\tEnter choice (0-5 or type name): ");

        readStringInput(typeInput, sizeof(typeInput));

        if (strcmp(typeInput, "0") == 0)
        {
            mainMenu(u);
            return;
        }

        if (strcmp(typeInput, "1") == 0 || strcmp(typeInput, "saving") == 0 || strcmp(typeInput, "savings") == 0)
        {
            strcpy(r.accountType, "saving");
            break;
        }
        else if (strcmp(typeInput, "2") == 0 || strcmp(typeInput, "current") == 0)
        {
            strcpy(r.accountType, "current");
            break;
        }
        else if (strcmp(typeInput, "3") == 0 || strcmp(typeInput, "fixed01") == 0)
        {
            strcpy(r.accountType, "fixed01");
            break;
        }
        else if (strcmp(typeInput, "4") == 0 || strcmp(typeInput, "fixed02") == 0)
        {
            strcpy(r.accountType, "fixed02");
            break;
        }
        else if (strcmp(typeInput, "5") == 0 || strcmp(typeInput, "fixed03") == 0)
        {
            strcpy(r.accountType, "fixed03");
            break;
        }
        else
        {
            printf("\t\t✖ Invalid account type! Please choose 0-5 or type one of the names above.\n");
        }
    }

    FILE *pf = fopen(RECORDS, "a");
    if (pf == NULL)
    {
        printf("\t\tError opening records file!\n");
        return;
    }
    saveAccountToFile(pf, u, r);
    fclose(pf);

    success(u);
}

void checkAllAccounts(struct User u)
{
    char userName[100];
    struct Record r;

    FILE *pf = fopen(RECORDS, "r");

    system("clear");
    printf("\t\t====== All accounts from user, %s =====\n\n", u.name);
    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0)
        {
            printf("_____________________\n");
            printf("\nAccount number:%d\nDeposit Date:%d/%d/%d \ncountry:%s \nPhone number:%d \nAmount deposited: $%.2f \nType Of Account:%s\n",
                   r.accountNbr,
                   r.deposit.day,
                   r.deposit.month,
                   r.deposit.year,
                   r.country,
                   r.phone,
                   r.amount,
                   r.accountType);
        }
    }
    fclose(pf);
    success(u);
}
