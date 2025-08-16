#ifndef USER_H
#define USER_H

#define MAX_USERNAME_LENGTH 64
#define MAX_PASSWORD_LENGTH 32

typedef enum
{
    USER_CLIENT = 1,
    USER_AGENT
} UserType;

typedef struct
{
    char username[MAX_USERNAME_LENGTH]; // identificatore univoco dell'utente
    char password[MAX_PASSWORD_LENGTH];
    UserType type;
} User;

#endif // USER_H