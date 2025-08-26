#ifndef DATA_OPERATOR_H
#define DATA_OPERATOR_H

#include "ticket_list.h"

// Function pointer type per le operazioni sulla lista dei ticket
typedef RVoid (*TicketListOperationFunc)(TicketList *list, const void *context);

RVoid execute_ticket_list_operation(const char *filename, bool readonly, const PrioritySortOrder sort_order, const TicketListOperationFunc operation, const void *context);

// Add ticket operation
typedef struct
{
    const char *title;
    const char *description;
    int priority;
    const char *creator;
} AddTicketContext;

RVoid add_ticket_operation(TicketList *list, const void *context);

// Get all tickets operation
typedef struct
{
    const char *username;
    TicketList *filtered_list;
} GetUserTicketsContext;

RVoid get_user_tickets_operation(TicketList *list, const void *context);

// ...
typedef time_t (*ByCreationDateFunc)(const Ticket *);
typedef TicketPriority (*ByPriorityFunc)(const Ticket *);
typedef TicketStatus (*ByStatusFunc)(const Ticket *);
typedef const char *(*ByAssigneeFunc)(const Ticket *);

typedef struct
{
    const char *search_field;
    const char *search_value;

} SearchTicketsContext;

#endif // DATA_OPERATOR_H