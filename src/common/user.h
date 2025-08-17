#ifndef USER_H
#define USER_H

#define MAX_USERNAME_LENGTH 64
#define MAX_PASSWORD_LENGTH 32

/**
 * @enum UserType
 * @brief Role of the user in the ticketing system.
 *
 * USER_CLIENT: standard client who can create and view tickets.
 * USER_AGENT: authorized support agent who can modify and assign tickets.
 */
typedef enum
{
    USER_CLIENT = 1,
    USER_AGENT
} UserType;

/**
 * @struct User
 * @brief Represents a user account.
 *
 * Fields:
 *  - username: null-terminated username (unique identifier).
 *  - password: null-terminated password.
 *  - type: role of the user (client or agent).
 */
typedef struct
{
    char username[MAX_USERNAME_LENGTH]; // identificatore univoco dell'utente
    char password[MAX_PASSWORD_LENGTH];
    UserType type;
} User;

#endif // USER_H