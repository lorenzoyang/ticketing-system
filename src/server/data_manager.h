#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include "user_array.h"
#include "ticket_list.h"

#define USERS_JSON "../data/users.json"
#define TICKETS_JSON "../data/tickets.json"

RVoid save_user_array_to_file(const UserArray *users, const char *filename);
RUserArrayPtr load_user_array_from_file(const char *filename);

RVoid save_ticket_list_to_fd(int fd, const TicketList *list);
RTicketListPtr load_ticket_list_from_fd(const int fd, PrioritySortOrder sort_order);

#endif // DATA_MANAGER_H