#ifndef USER_H
#define USER_H

#include "result.h"

#define MAX_USERNAME_LENGTH 64
#define MAX_PASSWORD_LENGTH 32

/**
 * @enum UserType
 * @brief Tipologia di utente gestita dal sistema di ticket.
 *
 * Definisce le principali categorie di utenti che possono interagire con
 * il sistema. Ogni valore identifica un diverso tipo di utente e determina
 * i permessi e le operazioni disponibili.
 *
 * Valori disponibili:
 *  - USER_STANDARD: utente di tipo cliente, in grado di creare e consultare i propri ticket.
 *  - USER_AGENT: utente di tipo agente, con funzioni di gestione e intervento sui ticket.
 */
typedef enum
{
    USER_STANDARD = 1,
    USER_AGENT
} UserType;

/**
 * @struct User
 * @brief Rappresenta un account utente.
 *
 */
typedef struct
{
    char username[MAX_USERNAME_LENGTH]; // identificatore univoco dell'utente
    char password[MAX_PASSWORD_LENGTH];
    UserType type;
} User;

typedef User *UserPtr;
DEFINE_RESULT_TYPE(UserPtr)
DEFINE_RESULT_TYPE(User)

#define USERNAME_FIELD "username"
#define PASSWORD_FIELD "password"
#define USER_TYPE_FIELD "type"

const char *user_type_to_string(UserType type);

RVoid user_print(const User *user, int display_number);

#endif // USER_H