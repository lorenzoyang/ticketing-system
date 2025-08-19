#include <string.h>
#include <stdlib.h>

#include "ticket.h"

// variabile privata (static), per tenere traccia del prossimo ID ticket disponibile
static int next_ticket_id = 1;

RTicketPtr ticket_create(const char *title, const char *description, const TicketPriority priority, const char *creator_username)
{
    if (!title || !description || !creator_username)
    {
        return RTicketPtr_err("Invalid argument: title, description, or creator_username is NULL");
    }

    if (strlen(title) >= MAX_TITLE_LENGTH)
        return RTicketPtr_err("Title exceeds maximum length");
    if (strlen(description) >= MAX_DESCRIPTION_LENGTH)
        return RTicketPtr_err("Description exceeds maximum length");
    if (strlen(creator_username) >= MAX_USERNAME_LENGTH)
        return RTicketPtr_err("Creator username exceeds maximum length");

    Ticket *ticket = malloc(sizeof(Ticket));
    if (!ticket)
    {
        return RTicketPtr_err("Failed to allocate memory for ticket");
    }

    ticket->id = next_ticket_id++;

    strncpy(ticket->title, title, MAX_TITLE_LENGTH - 1);
    ticket->title[MAX_TITLE_LENGTH - 1] = '\0';

    strncpy(ticket->description, description, MAX_DESCRIPTION_LENGTH - 1);
    ticket->description[MAX_DESCRIPTION_LENGTH - 1] = '\0';

    strncpy(ticket->creator_username, creator_username, MAX_USERNAME_LENGTH - 1);
    ticket->creator_username[MAX_USERNAME_LENGTH - 1] = '\0';

    ticket->creation_date = time(NULL);
    ticket->priority = priority;
    ticket->status = STATUS_OPEN;
    ticket->assigned_agent_username[0] = '\0';

    return RTicketPtr_ok(ticket);
}

void ticket_destroy(const Ticket *ticket)
{
    if (ticket)
    {
        free((void *)ticket);
    }
}

void ticket_set_next_id(const int next_id)
{
    if (next_id > 0)
    {
        next_ticket_id = next_id;
    }
}
