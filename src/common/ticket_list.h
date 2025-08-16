#ifndef TICKET_LIST_H
#define TICKET_LIST_H

#include <stdbool.h>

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

bool ticket_list_remove_by_id(TicketList *list, int ticket_id);

Ticket *ticket_list_find_by_id(TicketList *list, int ticket_id);

bool ticket_list_update_ticket(TicketList *list, const Ticket *updated_ticket);

size_t ticket_list_size(const TicketList *list);

bool ticket_list_is_empty(const TicketList *list);

TicketList *ticket_list_filter_by_status(const TicketList *list, TicketStatus status);

TicketList *ticket_list_filter_by_agent(const TicketList *list, const char *agent_username);

TicketList *ticket_list_filter_by_creator(const TicketList *list, const char *creator_username);

#endif // TICKET_LIST_H