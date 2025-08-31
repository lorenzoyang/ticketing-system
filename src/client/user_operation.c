#include <stdio.h>
#include "user_operation.h"
#include "ticket.h"
#include "request_sender.h"
#include "response_handler.h"
#include "user_input.h"
#include "menu.h"

/**
 * Funzioni private di supporto
 */
static void standard_user_create_ticket_option(const int client_fd, const User *user);
static void standard_user_view_tickets_option(const int client_fd, const User *user);

void standard_user_option_operation(const int client_fd, const int option, const User *user)
{
    switch (option)
    {
    case EXIT_OPTION:
        break;
    case 1:
        standard_user_create_ticket_option(client_fd, user);
        break;
    case 2:
        standard_user_view_tickets_option(client_fd, user);
        break;
    }
}

static void standard_user_create_ticket_option(const int client_fd, const User *user)
{
    char title[MAX_TITLE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    TicketPriority priority;

    RVoid result = ticket_data_from_client(title, MAX_TITLE_LENGTH, description, MAX_DESCRIPTION_LENGTH, &priority);
    if (RVoid_is_err(result))
    {
        printf("\n❌ Impossibile leggere i dati del ticket: %s\n", result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    printf("\nInvio richiesta di creazione ticket...\n");

    RVoid send_result = send_create_ticket_request(client_fd, title, description, priority, user->username);
    if (RVoid_is_err(send_result))
    {
        printf("\n❌ Impossibile inviare la richiesta di creazione del ticket: %s\n", send_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    RVoid response_result = handle_create_ticket_response(client_fd);
    if (RVoid_is_err(response_result))
    {
        printf("\n❌ Errore nella creazione del ticket: %s\n", response_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    printf("\n");
    printf("=============================================================\n");
    printf("                     TICKET CREATO!                        \n");
    printf("=============================================================\n");
    printf("\n");
    printf("Dettagli del ticket:\n");
    printf("-------------------------------------------------------------\n");
    printf("   Titolo: %s\n", title);
    printf("   Descrizione: %s\n", description);
    printf("   Priorita: %s\n", ticket_priority_to_string(priority));
    printf("   Stato: %s\n", ticket_status_to_string(INITIAL_TICKET_STATUS));
    printf("-------------------------------------------------------------\n");
    printf("\nIl tuo ticket e stato creato con successo!\n");
    printf("Premi Invio per continuare...");
    getchar();
    clear_screen();
}

static RVoid handle_ticket_search(const int client_fd, const int search_field);

static void standard_user_view_tickets_option(const int client_fd, const User *user)
{
    printf("\nRecupero dei tuoi ticket...\n");

    RVoid send_result = send_search_tickets_request(client_fd, CREATOR_FIELD, FIELD_TYPE_STR, user->username);
    if (RVoid_is_err(send_result))
    {
        printf("\n❌ Impossibile inviare la richiesta di recupero ticket: %s\n", send_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    RTicketListPtr response_result = handle_search_tickets_response(client_fd);
    if (RTicketListPtr_is_err(response_result))
    {
        printf("\n❌ Errore nel recupero dei ticket: %s\n", response_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    TicketList *ticket_list = response_result.value;

    printf("\n");
    printf("=============================================================\n");
    printf("                       I TUOI TICKET                       \n");
    printf("=============================================================\n");

    ticket_list_print(ticket_list);
    ticket_list_destroy(ticket_list);

    printf("\nVuoi effettuare una ricerca specifica?\n");

    int search_field = ticket_search_field_menu();
    if (search_field == 0)
    {
        return;
    }

    RVoid search_result = handle_ticket_search(client_fd, search_field);
    if (RVoid_is_err(search_result))
    {
        printf("\n❌ Errore durante la ricerca: %s\n", search_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
    }
}

static RVoid handle_ticket_search(const int client_fd, const int search_field)
{
    RVoid send_result;
    RTicketListPtr response_result;
    TicketList *ticket_list;

    switch (search_field)
    {
    case 1: // titolo
    {
        char search_value[MAX_TITLE_LENGTH];
        RVoid input_result = str_search_value_from_client("Titolo", search_value, MAX_TITLE_LENGTH);
        if (RVoid_is_err(input_result))
        {
            return RVoid_err("Impossibile leggere il valore di ricerca per il titolo");
        }

        send_result = send_search_tickets_request(client_fd, TITLE_FIELD, FIELD_TYPE_STR, search_value);
        break;
    }
    case 2: // priorità
    {
        TicketPriority priority;
        RVoid input_result = ticket_priority_from_client(&priority, "Seleziona la priorita del ticket:");
        if (RVoid_is_err(input_result))
        {
            return RVoid_err("Impossibile leggere il valore di ricerca per la priorità");
        }

        send_result = send_search_tickets_request(client_fd, PRIORITY_FIELD, FIELD_TYPE_INT, (int *)&priority);
        break;
    }
    case 3: // stato
    {
        TicketStatus status;
        RVoid input_result = ticket_status_from_client(&status, "Seleziona lo stato del ticket:");
        if (RVoid_is_err(input_result))
        {
            return RVoid_err("Impossibile leggere il valore di ricerca per lo stato");
        }

        send_result = send_search_tickets_request(client_fd, STATUS_FIELD, FIELD_TYPE_INT, (int *)&status);
        break;
    }
    case 4: // agente assegnato
    {
        char search_value[MAX_USERNAME_LENGTH];
        RVoid input_result = str_search_value_from_client("Agente Assegnato", search_value, MAX_USERNAME_LENGTH);
        if (RVoid_is_err(input_result))
        {
            return RVoid_err("Impossibile leggere il valore di ricerca per l'agente assegnato");
        }

        send_result = send_search_tickets_request(client_fd, ASSIGNEE_FIELD, FIELD_TYPE_STR, search_value);
        break;
    }
    default:
        return RVoid_err("Campo di ricerca non valido");
    }

    if (RVoid_is_err(send_result))
    {
        return RVoid_err("Impossibile inviare la richiesta di ricerca ticket");
    }

    printf("\nRicerca in corso...\n");

    response_result = handle_search_tickets_response(client_fd);
    if (RTicketListPtr_is_err(response_result))
    {
        return RVoid_err("Errore nella ricerca dei ticket");
    }

    ticket_list = response_result.value;

    printf("\n");
    printf("=============================================================\n");
    printf("                   RISULTATI RICERCA                       \n");
    printf("=============================================================\n");

    ticket_list_print(ticket_list);
    ticket_list_destroy(ticket_list);

    printf("\nPremi Invio per continuare...");
    getchar();
    clear_screen();

    return RVoid_ok();
}

static void agent_user_assign_ticket_option(const int client_fd, const User *user);
static void agent_user_modify_ticket_option(const int client_fd, const User *user);

void agent_user_option_operation(const int client_fd, const int option, const User *user)
{
    switch (option)
    {
    case EXIT_OPTION:
        break;
    case 1:
        agent_user_assign_ticket_option(client_fd, user);
        break;
    case 2:
        agent_user_modify_ticket_option(client_fd, user);
        break;
    }
}

static void agent_user_assign_ticket_option(const int client_fd, const User *user)
{
    printf("...\n");

    RVoid send_all_tickets_result = send_get_all_tickets_request(client_fd);
    if (RVoid_is_err(send_all_tickets_result))
    {
        printf("\n❌ Impossibile inviare la richiesta di recupero ticket: %s\n", send_all_tickets_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    RTicketListPtr all_tickets_result = handle_get_all_tickets_response(client_fd);
    if (RTicketListPtr_is_err(all_tickets_result))
    {
        printf("\n❌ Impossibile recuperare la lista dei ticket: %s\n", all_tickets_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    TicketList *ticket_list = all_tickets_result.value;

    // Mostra i ticket disponibili per l'assegnazione
    printf("\nSeleziona un ticket da assegnare:\n");
    ticket_list_print(ticket_list);
    ticket_list_destroy(ticket_list);

    int selected_ticket_id;
    ticket_id_from_client(&selected_ticket_id, "Seleziona l'ID del ticket da assegnare:");

    printf("...\n");

    RVoid send_all_agents_result = send_get_all_agents_request(client_fd);
    if (RVoid_is_err(send_all_agents_result))
    {
        printf("\n❌ Impossibile inviare la richiesta di recupero agenti: %s\n", send_all_agents_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    RUserArrayPtr all_agents_result = handle_get_all_agents_response(client_fd);
    if (RUserArrayPtr_is_err(all_agents_result))
    {
        printf("\n❌ Impossibile recuperare la lista degli agenti: %s\n", all_agents_result.err_msg);
        printf("Premi Invio per continuare...");
        getchar();
        return;
    }

    UserArray *all_agents = all_agents_result.value;

    // Mostra gli agenti disponibili per l'assegnazione
    printf("\nSeleziona un agente da assegnare al ticket:\n");
    user_array_print(all_agents);
    user_array_destroy(all_agents);

    printf("\nPremi Invio per continuare...");
    getchar();
}

static void agent_user_modify_ticket_option(const int client_fd, const User *user)
{
}
