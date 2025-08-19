#ifndef USER_H
#define USER_H

#include "result.h"

#define MAX_USERNAME_LENGTH 64
#define MAX_PASSWORD_LENGTH 32

/**
 * @enum UserType
 * @brief Ruolo dell'utente nel sistema di ticket.
 *
 * Valori:
 *  - USER_CLIENT: utente cliente (può creare e visualizzare ticket).
 *  - USER_AGENT: agente di supporto (può modificare, assegnare e gestire i ticket).
 */
typedef enum
{
    USER_CLIENT = 1,
    USER_AGENT
} UserType;

/**
 * @struct User
 * @brief Rappresenta un account utente.
 *
 * Dettagli dei campi:
 *  - username: stringa terminata da '\0', identificatore univoco dell'utente.
 *    La lunghezza utile massima è MAX_USERNAME_LENGTH - 1.
 *  - password: stringa terminata da '\0'. La lunghezza utile massima è
 *    MAX_PASSWORD_LENGTH - 1.
 *  - type: ruolo dell'utente (tipo @ref UserType).
 *
 * Nota: i buffer sono statici: assicurarsi di non superare i limiti definiti
 * da MAX_USERNAME_LENGTH / MAX_PASSWORD_LENGTH quando si scrivono le stringhe.
 */
typedef struct
{
    char username[MAX_USERNAME_LENGTH]; // identificatore univoco dell'utente
    char password[MAX_PASSWORD_LENGTH];
    UserType type;
} User;

/**
 * @typedef UserPtr
 * @brief Puntatore a User.
 *
 * Usato insieme al macro {@code DEFINE_RESULT_TYPE} per generare il tipo
 * risultato RUserPtr (presente in `result.h`).
 */
typedef User *UserPtr;
/**
 * @brief Tipo risultato per operazioni che restituiscono un UserPtr.
 */
DEFINE_RESULT_TYPE(UserPtr)

#endif // USER_H