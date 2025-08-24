#ifndef DATA_OPERATOR_H
#define DATA_OPERATOR_H

#include "ticket_list.h"

// Function pointer type per le operazioni sulla lista dei ticket
typedef RVoid (*TicketListOperationFunc)(TicketList *list, const void *context);

RVoid execute_ticket_list_operation(const char *filename, bool readonly, const PrioritySortOrder sort_order, const TicketListOperationFunc operation, const void *context);

typedef struct
{
    const char *title;
    const char *description;
    int priority;
    const char *creator;
} AddTicketContext;

RVoid add_ticket_operation(TicketList *list, const void *context);

#endif // DATA_OPERATOR_H