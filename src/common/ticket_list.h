#ifndef TICKET_LIST_H
#define TICKET_LIST_H

#include "ticket.h"

typedef struct TicketNode
{
    Ticket ticket;
    struct TicketNode *next;
} TicketNode;

#endif // TICKET_LIST_H