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


void stayOrReturn(int notGood, void f(struct User u), struct User u)
{
    int option;
    if (notGood == 0)
    {
        system("clear");
        printf("\n✖ Record not found!!\n");
    invalid:
        printf("\nEnter 0 to try again, 1 to return to main menu and 2 to exit: ");
        option = readIntInput();
        if (option == 0)
            f(u);
        else if (option == 1)
            mainMenu(u);
        else if (option == 2)
            exit(0);
        else
        {
            printf("Insert a valid operation!\n");
            goto invalid;
        }
    }
    else
    {
        printf("\nEnter 1 to go to the main menu and 0 to exit: ");
        option = readIntInput();
    }
    if (option == 1)
    {
        system("clear");
        mainMenu(u);
    }
    else
    {
        system("clear");
        exit(0);
    }
}

void success(struct User u)
{
    int option;
    printf("\n✔ Success!\n\n");
invalid:
    printf("Enter 1 to go to the main menu and 0 to exit!\n");
    option = readIntInput();
    system("clear");
    if (option == 1)
    {
        mainMenu(u);
    }
    else if (option == 0)
    {
        exit(0);
    }
    else
    {
        printf("Insert a valid operation!\n");
        goto invalid;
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
    printf("\t\t\t===== New record =====\n");

    // 1. Date Prompt
    while (1)
    {
        printf("\nEnter today's date (mm/dd/yyyy): ");
        readStringInput(dateStr, sizeof(dateStr));
        if (sscanf(dateStr, "%d/%d/%d", &r.deposit.month, &r.deposit.day, &r.deposit.year) == 3)
        {
            if (isValidDate(r.deposit.month, r.deposit.day, r.deposit.year))
            {
                break;
            }
        }
        printf("✖ Invalid date! Please enter a valid calendar date in mm/dd/yyyy format.\n");
    }

    // 2. Account Number & Duplicate Check
    while (1)
    {
        printf("\nEnter the account number: ");
        r.accountNbr = readIntInput();
        if (r.accountNbr <= 0)
        {
            printf("✖ Account number must be a positive integer!\n");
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
            printf("\n✖ This Account already exists for this user\n\n");
            printf("Enter 0 to try another account number, 1 to return to main menu: ");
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
    printf("\nEnter the country: ");
    readStringInput(r.country, sizeof(r.country));

    // 4. Phone Number
    printf("\nEnter the phone number: ");
    r.phone = readIntInput();

    // 5. Amount
    while (1)
    {
        printf("\nEnter amount to deposit: $");
        char amtStr[50];
        readStringInput(amtStr, sizeof(amtStr));
        if (sscanf(amtStr, "%lf", &r.amount) == 1 && r.amount >= 0)
        {
            break;
        }
        printf("✖ Invalid amount! Please enter a non-negative number.\n");
    }

    // 6. Type of Account with Number or Name choices
    while (1)
    {
        printf("\nChoose the type of account:\n");
        printf("\t[1] saving\n");
        printf("\t[2] current\n");
        printf("\t[3] fixed01 (for 1 year)\n");
        printf("\t[4] fixed02 (for 2 years)\n");
        printf("\t[5] fixed03 (for 3 years)\n");
        printf("\n\tEnter your choice (1-5 or type name): ");

        readStringInput(typeInput, sizeof(typeInput));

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
            printf("✖ Invalid account type! Please choose 1-5 or type one of the names above.\n");
        }
    }

    FILE *pf = fopen(RECORDS, "a");
    if (pf == NULL)
    {
        printf("Error opening records file!\n");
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
