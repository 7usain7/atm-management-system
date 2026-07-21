#include "header.h"
#include <termios.h>

char *USERS = "./data/users.txt";

void readStringInput(char *buffer, int size) {
  char temp[256];
  while (1) {
    if (fgets(temp, sizeof(temp), stdin) != NULL) {
      size_t len = strlen(temp);
      while (len > 0 && (temp[len - 1] == '\n' || temp[len - 1] == '\r')) {
        temp[len - 1] = '\0';
        len--;
      }
      char *start = temp;
      while (*start == ' ' || *start == '\t') {
        start++;
      }
      len = strlen(start);
      while (len > 0 && (start[len - 1] == ' ' || start[len - 1] == '\t')) {
        start[len - 1] = '\0';
        len--;
      }
      if (len > 0) {
        strncpy(buffer, start, size - 1);
        buffer[size - 1] = '\0';
        break;
      }
    }
    printf("\n\t\t\t\t✖ Input cannot be empty! Please try again: ");
  }
}

int readIntInput(void) {
  char buf[100];
  int val;
  while (1) {
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
      size_t len = strlen(buf);
      if (len > 0 && buf[len - 1] == '\n')
        buf[len - 1] = '\0';

      char extra;
      if (sscanf(buf, "%d %c", &val, &extra) == 1) {
        return val;
      }
    }
    printf("\n\t\t✖ Invalid input! Please enter a valid number: ");
  }
}

void loginMenu(char a[50], char pass[50])
{
  struct termios oflags, nflags;

  system("clear");
  printf("\n\n\n\t\t\t\t   Bank Management System\n\t\t\t\t\t User Login:\n\n\t\t\t\tEnter username:");

  readStringInput(a, 50);

  // disabling echo
  tcgetattr(fileno(stdin), &oflags);
  nflags = oflags;
  nflags.c_lflag &= ~ECHO;
  nflags.c_lflag |= ECHONL;

  if (tcsetattr(fileno(stdin), TCSANOW, &nflags) != 0) {
    perror("tcsetattr");
    return exit(1);
  }
  printf("\n\n\t\t\t\tEnter the password to login:");
  readStringInput(pass, 50);

  // restore terminal
  if (tcsetattr(fileno(stdin), TCSANOW, &oflags) != 0) {
    perror("tcsetattr");
    return exit(1);
  }
};

int registerUser(struct User *u) {
  struct termios oflags, nflags;
  struct User existingUser;
  char name[50];
  char pass[50];

  system("clear");
  printf("\n\n\n\t\t\t\t   Bank Management System\n\t\t\t\t\t User Registration\n\n\t\t\t\tEnter username:");

  readStringInput(name, 50);

  if (getUserByName(name, &existingUser)) {
    printf("\n\t\t\t\t✖ User already exists!\n");
    return 0;
  }

  // disabling echo
  tcgetattr(fileno(stdin), &oflags);
  nflags = oflags;
  nflags.c_lflag &= ~ECHO;
  nflags.c_lflag |= ECHONL;

  if (tcsetattr(fileno(stdin), TCSANOW, &nflags) != 0) {
    perror("tcsetattr");
    exit(1);
  }
  printf("\n\n\t\t\t\tEnter password:");
  readStringInput(pass, 50);

  // restore terminal
  if (tcsetattr(fileno(stdin), TCSANOW, &oflags) != 0) {
    perror("tcsetattr");
    exit(1);
  }

  FILE *fp = fopen(USERS, "a");
  if (fp == NULL) {
    printf("Error opening users file!\n");
    return 0;
  }

  int id = getNextUserId();
  fprintf(fp, "%d %s %s\n", id, name, pass);
  fclose(fp);

  u->id = id;
  strcpy(u->name, name);
  strcpy(u->password, pass);

  printf("\n\t\t\t\t✔ Registration successful!\n");
  return 1;
}

const char *getPassword(struct User u) {
  FILE *fp;
  static char buff[50];
  struct User userChecker;

  if ((fp = fopen(USERS, "r")) == NULL) {
    printf("Error! opening file\n");
    exit(1);
  }

  while (fscanf(fp, "%d %s %s", &userChecker.id, userChecker.name,
                userChecker.password) == 3) {
    if (strcmp(userChecker.name, u.name) == 0) {
      fclose(fp);
      strcpy(buff, userChecker.password);
      return buff;
    }
  }

  fclose(fp);
  return "no user found";
}

int getUserByName(char *name, struct User *u) {
  FILE *fp = fopen(USERS, "r");
  if (fp == NULL) {
    return 0;
  }

  struct User userChecker;
  while (fscanf(fp, "%d %s %s", &userChecker.id, userChecker.name,
                userChecker.password) == 3) {
    if (strcmp(userChecker.name, name) == 0) {
      fclose(fp);
      *u = userChecker;
      return 1;
    }
  }

  fclose(fp);
  return 0;
}

int getNextUserId(void) {
  FILE *fp = fopen(USERS, "r");
  if (fp == NULL) {
    return 0;
  }

  int maxId = -1;
  struct User u;
  while (fscanf(fp, "%d %s %s", &u.id, u.name, u.password) == 3) {
    if (u.id > maxId) {
      maxId = u.id;
    }
  }

  fclose(fp);
  return maxId + 1;
}