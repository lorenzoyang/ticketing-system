#ifndef TICKET_H
#define TICKET_H

#include <time.h>
#include <stdbool.h>

#include "user.h"

#define MAX_TITLE_LENGTH 100
#define MAX_DESCRIPTION_LENGTH 256

typedef enum
{
    STATUS_OPEN = 1,
    STATUS_IN_PROGRESS,
    STATUS_CLOSED
} TicketStatus;

typedef enum
{
    PRIORITY_LOW = 1,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH
} TicketPriority;

typedef struct
{
    int id; // identificatore univoco del ticket
    char title[MAX_TITLE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    time_t creation_date;
    TicketPriority priority;
    TicketStatus status;
    char assigned_agent_username[MAX_USERNAME_LENGTH];
    char creator_username[MAX_USERNAME_LENGTH];
} Ticket;

Ticket *ticket_create(const char *title, const char *description, const TicketPriority priority, const char *creator_username);

void ticket_destroy(Ticket *ticket);

void ticket_set_next_id(int next_id);

#endif // TICKET_H