#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "ticket.h"
#include "cJSON.h"

// variabile privata (static), per tenere traccia del prossimo ID ticket disponibile
static int next_ticket_id = 1;

RTicketPtr ticket_create(const char *title, const char *description, const TicketPriority priority, const char *creator_username)
{
    if (!title || !description || !creator_username)
    {
        return RTicketPtr_err("Invalid argument: title, description, or creator_username is NULL");
    }

    if (strlen(title) >= MAX_TITLE_LENGTH)
    {
        return RTicketPtr_err("Title exceeds maximum length");
    }
    if (strlen(description) >= MAX_DESCRIPTION_LENGTH)
    {
        return RTicketPtr_err("Description exceeds maximum length");
    }
    if (strlen(creator_username) >= MAX_USERNAME_LENGTH)
    {
        return RTicketPtr_err("Creator username exceeds maximum length");
    }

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

    strncpy(ticket->creator, creator_username, MAX_USERNAME_LENGTH - 1);
    ticket->creator[MAX_USERNAME_LENGTH - 1] = '\0';

    ticket->creation_date = time(NULL);
    ticket->priority = priority;
    ticket->status = INITIAL_TICKET_STATUS; // Imposta lo stato iniziale del ticket
    ticket->assignee[0] = '\0';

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

const char *ticket_status_to_string(TicketStatus status)
{
    switch (status)
    {
    case STATUS_OPEN:
        return "Aperto";
    case STATUS_IN_PROGRESS:
        return "In Lavorazione";
    case STATUS_CLOSED:
        return "Chiuso";
    default:
        return "Sconosciuto";
    }
}

RVoid validate_ticket_status(int status)
{
    if (status < STATUS_OPEN || status > STATUS_CLOSED)
    {
        return RVoid_err("Invalid status value");
    }
    return RVoid_ok();
}

const char *ticket_priority_to_string(TicketPriority priority)
{
    switch (priority)
    {
    case PRIORITY_LOW:
        return "Bassa";
    case PRIORITY_MEDIUM:
        return "Media";
    case PRIORITY_HIGH:
        return "Alta";
    default:
        return "Sconosciuta";
    }
}

RVoid validate_ticket_priority(int priority)
{
    if (priority < PRIORITY_LOW || priority > PRIORITY_HIGH)
    {
        return RVoid_err("Invalid priority value");
    }
    return RVoid_ok();
}

const char *format_datetime(time_t timestamp)
{
    static char buffer[64];
    struct tm *tm_info = localtime(&timestamp);

    if (tm_info)
    {
        if (strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info) == 0)
            snprintf(buffer, sizeof(buffer), "unknown");
    }
    else
    {
        snprintf(buffer, sizeof(buffer), "unknown");
    }

    return buffer;
}

RVoid ticket_print(const Ticket *ticket, int display_number)
{
    if (!ticket)
    {
        return RVoid_err("Invalid argument: ticket is NULL");
    }

    printf("\n[TICKET #%d]\n", display_number);
    printf("-------------------------------------------------------------\n");
    printf(" ID: %d\n", ticket->id);
    printf(" Titolo: %s\n", ticket->title);
    printf(" Descrizione: %s\n", ticket->description);
    printf(" Data creazione: %s\n", format_datetime(ticket->creation_date));
    printf(" Priorita: %s\n", ticket_priority_to_string(ticket->priority));
    printf(" Stato: %s\n", ticket_status_to_string(ticket->status));
    printf(" Agente assegnato: %s\n", ticket->assignee[0] ? ticket->assignee : "(nessuno)");
    printf(" Creatore: %s\n", ticket->creator);
    printf("-------------------------------------------------------------\n");

    return RVoid_ok();
}

RVoid ticket_update_status(Ticket *ticket, const TicketStatus new_status)
{
    if (!ticket)
    {
        return RVoid_err("Invalid argument: ticket is NULL");
    }

    if (new_status < STATUS_OPEN || new_status > STATUS_CLOSED)
    {
        return RVoid_err("Invalid status value");
    }

    ticket->status = new_status;
    return RVoid_ok();
}

RVoid ticket_update_priority(Ticket *ticket, const TicketPriority new_priority)
{
    if (!ticket)
    {
        return RVoid_err("Invalid argument: ticket is NULL");
    }

    if (new_priority < PRIORITY_LOW || new_priority > PRIORITY_HIGH)
    {
        return RVoid_err("Invalid priority value");
    }

    ticket->priority = new_priority;
    return RVoid_ok();
}
