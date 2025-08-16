#ifndef TICKET_LIST_H
#define TICKET_LIST_H

#include <stdbool.h>
#include <stdlib.h>

#include "ticket.h"

typedef struct TicketNode
{
    Ticket ticket;
    struct TicketNode *next;
} TicketNode;

typedef enum
{
    PRIORITY_ASC = 0, // Smallest to largest (LOW -> MEDIUM -> HIGH)
    PRIORITY_DESC = 1 // Largest to smallest (HIGH -> MEDIUM -> LOW)
} PrioritySortOrder;

typedef struct
{
    TicketNode *head;
    PrioritySortOrder sort_order;
    size_t size;
} TicketList;

TicketList *ticket_list_create(PrioritySortOrder sort_order);

void ticket_list_destroy(TicketList *list);

bool ticket_list_insert(TicketList *list, const Ticket *ticket);

bool ticket_list_remove_by_title(TicketList *list, const char *title);

Ticket *ticket_list_find_by_title(TicketList *list, const char *title);

void ticket_list_print(const TicketList *list);

bool ticket_list_is_empty(const TicketList *list);

size_t ticket_list_size(const TicketList *list);

void ticket_list_clear(TicketList *list);

#endif // TICKET_LIST_H