#ifndef TICKET_H
#define TICKET_H

#include <time.h>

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
    // Titolo del ticket deve essere univoco che funge da identificatore
    char title[MAX_TITLE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    time_t creation_date;
    TicketPriority priority;
    TicketStatus status;
    User *assigned_user_agent;
} Ticket;



#endif // TICKET_H