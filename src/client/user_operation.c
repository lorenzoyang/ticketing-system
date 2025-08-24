#include <stdio.h>
#include "user_operation.h"
#include "ticket.h"
#include "request_sender.h"
#include "response_handler.h"
#include "user_input.h"
#include "menu.h"

void standard_user_option_operation(const int client_fd, const int option, const User *user)
{
    switch (option)
    {
    case EXIT_OPTION:
        break;
    case 1:
        char title[MAX_TITLE_LENGTH];
        char description[MAX_DESCRIPTION_LENGTH];
        TicketPriority priority;

        RVoid result = ticket_data_from_client(title, MAX_TITLE_LENGTH, description, MAX_DESCRIPTION_LENGTH, &priority);
        if (RVoid_is_err(result))
        {
            fprintf(stderr, "Impossibile leggere i dati del ticket: %s\n", result.err_msg);
            break;
        }
        RVoid send_result = send_create_ticket_request(client_fd, title, description, priority, user->username);
        if (RVoid_is_err(send_result))
        {
            fprintf(stderr, "Impossibile inviare la richiesta di creazione del ticket: %s\n", send_result.err_msg);
            break;
        }
        RVoid response_result = handle_create_ticket_response(client_fd);
        if (RVoid_is_err(response_result))
        {
            fprintf(stderr, "Errore nella creazione del ticket: %s\n", response_result.err_msg);
            break;
        }
        printf("Ticket creato con successo:\n");
        printf("    Titolo: %s\n", title);
        printf("    Descrizione: %s\n", description);
        printf("    Priorità: %d\n", (int)priority);
        printf("    Stato: %s\n", ticket_status_to_string(INITIAL_TICKET_STATUS));
        break;
    case 2:
        break;
    }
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