#include "header.h"

void mainMenu(struct User u)
{
    int option;
    while (1)
    {
        system("clear");
        printf("\n\n\t\t======= ATM =======\n\n");
        printf("\n\t\t-->> Feel free to choose one of the options below <<--\n");
        printf("\n\t\t[1]- Create a new account\n");
        printf("\n\t\t[2]- Update account information\n");
        printf("\n\t\t[3]- Check accounts\n");
        printf("\n\t\t[4]- Check list of owned account\n");
        printf("\n\t\t[5]- Make Transaction\n");
        printf("\n\t\t[6]- Remove existing account\n");
        printf("\n\t\t[7]- Transfer ownership\n");
        printf("\n\t\t[8]- Exit\n");
        printf("\n\t\tEnter choice: ");

        option = readIntInput();

        switch (option)
        {
        case 1:
            createNewAcc(u);
            break;
        case 2:
            // student TODO : add your **Update account information** function
            // here
            break;
        case 3:
            // student TODO : add your **Check the details of existing accounts** function
            // here
            break;
        case 4:
            checkAllAccounts(u);
            break;
        case 5:
            // student TODO : add your **Make transaction** function
            // here
            break;
        case 6:
            // student TODO : add your **Remove existing account** function
            // here
            break;
        case 7:
            // student TODO : add your **Transfer owner** function
            // here
            break;
        case 8:
            exit(0);
            break;
        default:
            printf("\nInvalid operation! Press Enter to try again...");
            getchar();
            break;
        }
    }
};

void initMenu(struct User *u)
{
    int r = 0;
    int option;
    system("clear");
    printf("\n\n\t\t======= ATM =======\n");
    printf("\n\t\t-->> Feel free to login / register :\n");
    printf("\n\t\t[1]- login\n");
    printf("\n\t\t[2]- register\n");
    printf("\n\t\t[3]- exit\n");
    printf("\n\t\tEnter choice: ");
    while (!r)
    {
        option = readIntInput();
        switch (option)
        {
        case 1:
            loginMenu(u->name, u->password);
            if (strcmp(u->password, getPassword(*u)) == 0)
            {
                getUserByName(u->name, u);
                printf("\n\nPassword Match!\n");
            }
            else
            {
                printf("\nWrong password!! or User Name\n");
                exit(1);
            }
            r = 1;
            break;
        case 2:
            if (registerUser(u))
            {
                r = 1;
            }
            else
            {
                printf("\nPress Enter to return...");
                getchar();
                system("clear");
                initMenu(u);
                return;
            }
            break;
        case 3:
            exit(0);
            break;
        default:
            printf("\nInsert a valid operation!: ");
        }
    }
};

int main()
{
    struct User u;
    
    initMenu(&u);
    mainMenu(u);
    return 0;
}
