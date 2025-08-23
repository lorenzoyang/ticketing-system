#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include "user_array.h"
#include "ticket_list.h"

#define USERS_JSON "../data/users.json"
#define TICKETS_JSON "../data/tickets.json"

typedef struct
{
    const char *title;
    const char *description;
    int priority;
    int status;
    const char *creator;
} CreateTicketContext;

// Function pointer type per le operazioni sulla lista dei ticket
typedef RVoid (*TicketListOperation)(TicketList *list, const CreateTicketContext *context);

RVoid save_user_array_to_file(const UserArray *users, const char *filename);
RUserArrayPtr load_user_array_from_file(const char *filename);

#endif // DATA_MANAGER_H