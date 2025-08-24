#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "menu.h"
#include "response_handler.h"
#include "request_sender.h"
#include "user_input.h"

// funzione privata di supporto
static int show_menu(const char *title, const char *options[], int option_count);

RUser login_menu(const int client_fd)
{
    User user;

    printf("========================================\n");
    printf("        SISTEMA DI TICKETING            \n");
    printf("            Accesso Utente              \n");
    printf("========================================\n");
    printf("Inserisci le tue credenziali per accedere.\n");
    printf("(Premi Ctrl+C per annullare in qualsiasi momento)\n\n");

    printf("Nome utente: ");
    RVoid read_result = read_line(user.username, MAX_USERNAME_LENGTH);
    if (RVoid_is_err(read_result))
        return RUser_err(read_result.err_msg);
    if (user.username[0] == '\0')
        return RUser_err("Username cannot be empty");

    printf("Password: ");
    read_result = read_line(user.password, MAX_PASSWORD_LENGTH);
    if (RVoid_is_err(read_result))
        return RUser_err(read_result.err_msg);

    if (user.password[0] == '\0')
        return RUser_err("Password cannot be empty");

    printf("\nInvio delle credenziali... attendere...\n");

    RVoid login_result = send_login_request(client_fd, &user);
    if (RVoid_is_err(login_result))
        return RUser_err(login_result.err_msg);

    return handle_login_response(client_fd);
}

int standard_user_menu()
{
    const char *options[] = {
        "Esci",
        "Invia un nuovo ticket",
        "Visualizza lo stato dei tuoi ticket"};
    return show_menu("MENU UTENTE STANDARD", options, 3);
}

int agent_user_menu()
{
    const char *options[] = {
        "Esci",
        "Visualizza tutti i ticket",
        "Modifica un ticket (stato, priorità, assegnazione)"};
    return show_menu("MENU AGENTE DI SUPPORTO", options, 3);
}

int ticket_search_field_menu()
{
    const char *options[] = {
        "Annulla",
        "Titolo",
        "Creatore",
        "Priorità",
        "Stato",
        "Agente assegnato"};
    return show_menu("RICERCA TICKET - Seleziona campo", options, 6);
}

static int show_menu(const char *title, const char *options[], int option_count)
{
    int choice;

    while (1)
    {
        printf("========================================\n");
        printf("           %s\n", title);
        printf("========================================\n");

        for (int i = 0; i < option_count; i++)
        {
            printf("  %d. %s\n", i, options[i]);
        }
        printf("----------------------------------------\n");

        choice = read_int("Scegli un'opzione: ");

        if (choice >= 0 && choice < option_count)
        {
            return choice;
        }
        printf("Opzione non valida. Riprova.\n\n");
    }
}
