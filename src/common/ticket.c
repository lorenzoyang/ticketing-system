#include "ticket.h"

// variabile privata
static int next_ticket_id = 1;

Ticket *ticket_create(const char *title, const char *description, const TicketPriority priority, const char *creator_username)
{
    if (!title || !description || !creator_username)
    {
        return NULL;
    }

    if (strlen(title) >= MAX_TITLE_LENGTH ||
        strlen(description) >= MAX_DESCRIPTION_LENGTH ||
        strlen(creator_username) >= MAX_USERNAME_LENGTH)
    {
        return NULL;
    }

    Ticket *ticket = malloc(sizeof(Ticket));
    if (!ticket)
    {
        return NULL;
    }

    // Auto-generate unique ID
    ticket->id = next_ticket_id++;

    // Copy strings safely
    strncpy(ticket->title, title, MAX_TITLE_LENGTH - 1);
    ticket->title[MAX_TITLE_LENGTH - 1] = '\0';

    strncpy(ticket->description, description, MAX_DESCRIPTION_LENGTH - 1);
    ticket->description[MAX_DESCRIPTION_LENGTH - 1] = '\0';

    strncpy(ticket->creator_username, creator_username, MAX_USERNAME_LENGTH - 1);
    ticket->creator_username[MAX_USERNAME_LENGTH - 1] = '\0';

    // Set default values
    ticket->creation_date = time(NULL);
    ticket->priority = priority;
    ticket->status = STATUS_OPEN;
    ticket->assigned_agent_username[0] = '\0'; // Empty string

    return ticket;
}

void ticket_destroy(Ticket *ticket)
{
    if (ticket)
    {
        free(ticket);
    }
}

bool ticket_set_title(Ticket *ticket, const char *title)
{
    if (!ticket || !title || strlen(title) >= MAX_TITLE_LENGTH)
    {
        return false;
    }

    strncpy(ticket->title, title, MAX_TITLE_LENGTH - 1);
    ticket->title[MAX_TITLE_LENGTH - 1] = '\0';
    return true;
}

bool ticket_set_description(Ticket *ticket, const char *description)
{
    if (!ticket || !description || strlen(description) >= MAX_DESCRIPTION_LENGTH)
    {
        return false;
    }

    strncpy(ticket->description, description, MAX_DESCRIPTION_LENGTH - 1);
    ticket->description[MAX_DESCRIPTION_LENGTH - 1] = '\0';
    return true;
}

bool ticket_set_priority(Ticket *ticket, TicketPriority priority)
{
    if (!ticket || priority < PRIORITY_LOW || priority > PRIORITY_HIGH)
    {
        return false;
    }

    ticket->priority = priority;
    return true;
}

bool ticket_set_status(Ticket *ticket, TicketStatus status)
{
    if (!ticket || status < STATUS_OPEN || status > STATUS_CLOSED)
    {
        return false;
    }

    ticket->status = status;
    return true;
}

bool ticket_assign_agent(Ticket *ticket, const char *agent_username)
{
    if (!ticket || !agent_username || strlen(agent_username) >= MAX_USERNAME_LENGTH)
    {
        return false;
    }

    strncpy(ticket->assigned_agent_username, agent_username, MAX_USERNAME_LENGTH - 1);
    ticket->assigned_agent_username[MAX_USERNAME_LENGTH - 1] = '\0';
    return true;
}

bool ticket_unassign_agent(Ticket *ticket)
{
    if (!ticket)
    {
        return false;
    }

    ticket->assigned_agent_username[0] = '\0';
    return true;
}

void ticket_set_next_id(int next_id)
{
    if (next_id > 0)
    {
        next_ticket_id = next_id;
    }
}
