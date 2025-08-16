#include <stdbool.h>

#include "utils.h"
#include "user.h"

bool login(int client_fd)
{
    char user_buffer[MAX_USERNAME_LENGTH];
    char password_buffer[MAX_PASSWORD_LENGTH];

    printf("Inserisci il nome utente: ");
    if (!read_line(user_buffer, sizeof(user_buffer)))
    {
        fprintf(stderr, "Errore nella lettura del nome utente.\n");
        return false;
    }

    printf("Inserisci la password: ");
    if (!read_line(password_buffer, sizeof(password_buffer)))
    {
        fprintf(stderr, "Errore nella lettura della password.\n");
        return false;
    }

    return true;
}