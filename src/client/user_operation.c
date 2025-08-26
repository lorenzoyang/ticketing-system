#include <stdio.h>
#include "user_operation.h"
#include "ticket.h"
#include "request_sender.h"
#include "response_handler.h"
#include "user_input.h"
#include "menu.h"

static void standard_user_create_ticket_option();
static void standard_user_view_tickets_option();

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
        fprintf(stderr, "Impossibile leggere i dati del ticket: %s\n", result.err_msg);
        return;
    }
    RVoid send_result = send_create_ticket_request(client_fd, title, description, priority, user->username);
    if (RVoid_is_err(send_result))
    {
        fprintf(stderr, "Impossibile inviare la richiesta di creazione del ticket: %s\n", send_result.err_msg);
        return;
    }
    RVoid response_result = handle_create_ticket_response(client_fd);
    if (RVoid_is_err(response_result))
    {
        fprintf(stderr, "Errore nella creazione del ticket: %s\n", response_result.err_msg);
        return;
    }
    printf("Ticket creato con successo:\n");
    printf("    Titolo: %s\n", title);
    printf("    Descrizione: %s\n", description);
    printf("    Priorità: %d\n", (int)priority);
    printf("    Stato: %s\n", ticket_status_to_string(INITIAL_TICKET_STATUS));
}

static void standard_user_view_tickets_option(const int client_fd, const User *user)
{
    RVoid send_result = send_get_user_tickets_request(client_fd, user->username);
    if (RVoid_is_err(send_result))
    {
        fprintf(stderr, "Impossibile inviare la richiesta di recupero ticket: %s\n", send_result.err_msg);
        return;
    }
    RTicketListPtr response_result = handle_get_user_tickets_response(client_fd);
    if (RTicketListPtr_is_err(response_result))
    {
        fprintf(stderr, "Errore nel recupero dei ticket: %s\n", response_result.err_msg);
        return;
    }
    TicketList *ticket_list = response_result.value;
    ticket_list_print(ticket_list);
    ticket_list_destroy(ticket_list);
}

void agent_user_option_operation(const int client_fd, const int option, const User *user)
{
    switch (option)
    {
    case EXIT_OPTION:
        break;
    case 1:
        break;
    case 2:
        break;
    }
}