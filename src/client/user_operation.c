#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "user_operation.h"
#include "ticket.h"
#include "./net/request_sender.h"
#include "./net/response_handler.h"
#include "user_operation.h"
#include "menu.h"
#include "rpc_client.h"
#include "user_input.h"

// ***********************************
// le operazioni degli utenti standard
// ***********************************

static void standard_user_create_ticket_option(const int client_fd, const User *user)
{
    char title[MAX_TITLE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    TicketPriority priority;

    RVoid result = rpc_create_ticket(client_fd, title, description, &priority, user->username);

    if (RVoid_is_err(result))
    {
        printf("\n❌ Errore nella creazione del ticket: %s\n", result.err_msg);
        user_pause();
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
    printf("\n✅ Il tuo ticket e' stato creato con successo!\n");
    user_pause_then_clear();
}

static RVoid handle_ticket_search(const int client_fd, const int search_field)
{
    RTicketListPtr search_result;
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

        search_result = rpc_search_tickets(client_fd, TITLE_FIELD, FIELD_TYPE_STR, search_value);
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

        search_result = rpc_search_tickets(client_fd, PRIORITY_FIELD, FIELD_TYPE_INT, (int *)&priority);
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

        search_result = rpc_search_tickets(client_fd, STATUS_FIELD, FIELD_TYPE_INT, (int *)&status);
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

        search_result = rpc_search_tickets(client_fd, ASSIGNEE_FIELD, FIELD_TYPE_STR, search_value);
        break;
    }
    default:
        return RVoid_err("Campo di ricerca non valido");
    }

    PROPAGATE_ERR(search_result, RVoid);

    printf("\nRicerca in corso...\n");

    ticket_list = search_result.value;

    printf("\n");
    printf("=============================================================\n");
    printf("                   RISULTATI RICERCA                       \n");
    printf("=============================================================\n");

    ticket_list_print(ticket_list);
    ticket_list_destroy(ticket_list);

    user_pause_then_clear();

    return RVoid_ok();
}

static void standard_user_view_tickets_option(const int client_fd, const User *user)
{
    RTicketListPtr result;

    printf("\nRecupero dei tuoi ticket...\n");

    result = rpc_search_tickets(client_fd, CREATOR_FIELD, FIELD_TYPE_STR, user->username);
    if (RTicketListPtr_is_err(result))
    {
        printf("\n❌ Errore nel recupero dei tuoi ticket: %s\n", result.err_msg);
        user_pause();
        return;
    }

    TicketList *ticket_list = result.value;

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
        user_pause();
    }
}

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

// **************************
// le operazioni degli agenti
// **************************

static void agent_user_assign_ticket_option(const int client_fd)
{
    RTicketListPtr all_tickets_result = rpc_get_all_tickets(client_fd);
    if (RTicketListPtr_is_err(all_tickets_result))
    {
        printf("\n❌ Impossibile recuperare la lista dei ticket: %s\n", all_tickets_result.err_msg);
        user_pause();
        return;
    }

    TicketList *ticket_list = all_tickets_result.value;

    // mostra i ticket disponibili per l'assegnazione
    printf("\nSeleziona un ticket da assegnare:\n");
    ticket_list_print(ticket_list);
    ticket_list_destroy(ticket_list);

    int selected_ticket_id;
    ticket_id_from_client(&selected_ticket_id, "Seleziona l'ID del ticket da assegnare:");

    RUserArrayPtr all_agents_result = rpc_get_all_agents(client_fd);
    if (RUserArrayPtr_is_err(all_agents_result))
    {
        printf("\n❌ Impossibile recuperare la lista degli agenti: %s\n", all_agents_result.err_msg);
        user_pause();
        return;
    }

    UserArray *all_agents = all_agents_result.value;

    // mostra gli agenti disponibili per l'assegnazione
    printf("\nSeleziona un agente da assegnare al ticket:\n");
    user_array_print(all_agents);
    user_array_destroy(all_agents);

    char selected_agent[MAX_USERNAME_LENGTH];
    username_from_client(selected_agent, MAX_USERNAME_LENGTH, "Inserisci l'username dell'agente da assegnare:");

    RVoid assign_result = rpc_assign_ticket(client_fd, selected_ticket_id, selected_agent);
    if (RVoid_is_err(assign_result))
    {
        printf("\n❌ Errore durante l'assegnazione del ticket: %s\n", assign_result.err_msg);
        user_pause();
        return;
    }
    printf("\n✅ Ticket con ID %d assegnato con successo all'agente '%s'.\n", selected_ticket_id, selected_agent);

    user_pause_then_clear();
}

static void agent_user_modify_ticket_option(const int client_fd)
{
    RTicketListPtr all_tickets_result = rpc_get_all_tickets(client_fd);
    if (RTicketListPtr_is_err(all_tickets_result))
    {
        printf("\n❌ Impossibile recuperare la lista dei ticket: %s\n", all_tickets_result.err_msg);
        user_pause();
        return;
    }

    TicketList *ticket_list = all_tickets_result.value;

    // mostra i ticket disponibili per la modifica
    printf("\nSeleziona un ticket da modificare:\n");
    ticket_list_print(ticket_list);
    ticket_list_destroy(ticket_list);

    int selected_ticket_id;
    ticket_id_from_client(&selected_ticket_id, "Seleziona l'ID del ticket da modificare:");

    int field_to_modify = modify_ticket_field_menu();

    RVoid modify_result;
    switch (field_to_modify)
    {
    case 0: // annulla
        return;
    case 1: // modifica stato
        TicketStatus new_status;
        RVoid status_result = ticket_status_from_client(&new_status, "Seleziona il nuovo stato del ticket:");
        if (RVoid_is_err(status_result))
        {
            printf("\n❌ Impossibile leggere il nuovo stato del ticket: %s\n", status_result.err_msg);
            user_pause();
            return;
        }

        modify_result = rpc_modify_ticket_status(client_fd, selected_ticket_id, new_status);
        if (RVoid_is_err(modify_result))
        {
            printf("\n❌ Errore durante la modifica dello stato del ticket: %s\n", modify_result.err_msg);
            user_pause();
            return;
        }

        printf("\n✅ Stato del ticket con ID %d modificato con successo in '%s'.\n", selected_ticket_id, ticket_status_to_string(new_status));
        user_pause_then_clear();
        break;
    case 2: // modifica priorità
        TicketPriority new_priority;
        RVoid priority_result = ticket_priority_from_client(&new_priority, "Seleziona la nuova priorita' del ticket:");
        if (RVoid_is_err(priority_result))
        {
            printf("\n❌ Impossibile leggere la nuova priorita' del ticket: %s\n", priority_result.err_msg);
            user_pause();
            return;
        }

        modify_result = rpc_modify_ticket_priority(client_fd, selected_ticket_id, new_priority);
        if (RVoid_is_err(modify_result))
        {
            printf("\n❌ Errore durante la modifica della priorita' del ticket: %s\n", modify_result.err_msg);
            user_pause();
            return;
        }

        printf("\n✅ Priorita' del ticket con ID %d modificata con successo in '%s'.\n", selected_ticket_id, ticket_priority_to_string(new_priority));
        user_pause_then_clear();
        break;
    }
}

void agent_user_option_operation(const int client_fd, const int option, const User *)
{
    switch (option)
    {
    case EXIT_OPTION:
        break;
    case 1:
        agent_user_assign_ticket_option(client_fd);
        break;
    case 2:
        agent_user_modify_ticket_option(client_fd);
        break;
    }
}
