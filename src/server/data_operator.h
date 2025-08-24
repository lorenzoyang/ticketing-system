#ifndef DATA_OPERATOR_H
#define DATA_OPERATOR_H

#include "ticket_list.h"

// Function pointer type per le operazioni sulla lista dei ticket
typedef RVoid (*TicketListOperation)(TicketList *list, const void *context);

RVoid execute_ticket_list_operation(const char *filename, const PrioritySortOrder sort_order, const TicketListOperation operation, const void *context);

typedef struct
{
    const char *title;
    const char *description;
    int priority;
    const char *creator;
} AddTicketContext;

RVoid add_ticket_operation(TicketList *list, const AddTicketContext *context);

#endif // DATA_OPERATOR_H