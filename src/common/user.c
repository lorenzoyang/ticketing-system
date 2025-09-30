#include <stdio.h>

#include "user.h"

const char *user_type_to_string(UserType type)
{
    switch (type)
    {
    case USER_STANDARD:
        return "Cliente";
    case USER_AGENT:
        return "Agente";
    default:
        return "Sconosciuto";
    }
}

RVoid user_print(const User *user, int display_number)
{
    if (!user)
    {
        return RVoid_err("Invalid argument: user is NULL");
    }

    printf("\n[UTENTE #%d]\n", display_number);
    printf("-------------------------------------------------------------\n");
    printf(" Username: %s\n", user->username);
    printf(" Tipo: %s\n", user_type_to_string(user->type));
    printf(" Password: %s\n", user->password[0] ? "********" : "(non impostata)");
    printf("-------------------------------------------------------------\n");

    return RVoid_ok();
}
