#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "menu.h"
#include "response_handler.h"
#include "request_sender.h"
#include "user_input.h"

/**
 * Funzioni private di supporto
 */
static int show_menu(const char *title, const char *options[], int option_count);
static void print_header(const char *title);
static void print_separator();

RUser login_menu(const int client_fd)
{
    User user;

    clear_screen();
    printf("\n");
    printf("=============================================================\n");
    printf("                   SISTEMA DI TICKETING                    \n");
    printf("                     Accesso Utente                       \n");
    printf("=============================================================\n");
    printf("\n");
    printf("Inserisci le tue credenziali per accedere\n");
    printf("Suggerimento: Premi Ctrl+C per annullare in qualsiasi momento\n");
    printf("\n");
    print_separator();

    printf("Nome utente: ");
    RVoid read_result = read_line(user.username, MAX_USERNAME_LENGTH);
    if (RVoid_is_err(read_result))
    {
        return RUser_err(read_result.err_msg);
    }
    if (user.username[0] == '\0')
    {
        return RUser_err("Username cannot be empty");
    }

    printf("Password: ");
    read_result = read_line(user.password, MAX_PASSWORD_LENGTH);
    if (RVoid_is_err(read_result))
    {
        return RUser_err(read_result.err_msg);
    }

    if (user.password[0] == '\0')
    {
        return RUser_err("Password cannot be empty");
    }

    printf("\nInvio delle credenziali... attendere...\n");

    RVoid login_result = send_login_request(client_fd, &user);
    if (RVoid_is_err(login_result))
    {
        return RUser_err(login_result.err_msg);
    }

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
        "Assegna/Riassegna un ticket",
        "Modifica un ticket (stato, priorita)"};
    return show_menu("MENU AGENTE DI SUPPORTO", options, 3);
}

int ticket_search_field_menu()
{
    const char *options[] = {
        "Annulla",
        "Titolo",
        "Priorita",
        "Stato",
        "Agente assegnato"};
    return show_menu("RICERCA TICKET - Seleziona campo", options, 5);
}

static int show_menu(const char *title, const char *options[], int option_count)
{
    int choice;

    while (1)
    {
        print_header(title);

        for (int i = 0; i < option_count; i++)
        {
            if (i == 0)
            {
                printf("  %d. ❌ %s\n", i, options[i]);
            }
            else
            {
                printf("  %d. %s\n", i, options[i]);
            }
        }

        print_separator();

        choice = read_int("Scegli un'opzione: ");

        if (choice >= 0 && choice < option_count)
        {
            return choice;
        }
        printf("\n❌ Opzione non valida. Riprova.\n");
        printf("Premi Invio per continuare...");
        getchar();
    }
}

static void print_header(const char *title)
{
    printf("\n");
    printf("=============================================================\n");
    printf("%*s%s%*s\n", (int)(32 - strlen(title) / 2), "", title, (int)(32 - strlen(title) / 2), "");
    printf("=============================================================\n");
    printf("\n");
}

static void print_separator()
{
    printf("-------------------------------------------------------------\n");
}