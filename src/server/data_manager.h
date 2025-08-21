#ifndef USER_DATA_MANAGER_H
#define USER_DATA_MANAGER_H

#include "user_array.h"
#include "ticket_list.h"

#define USERS_JSON "../data/users.json"
#define TICKETS_JSON "../data/tickets.json"

RVoid save_user_array_to_file(const UserArray *users, const char *filename);
RUserArrayPtr load_user_array_from_file(const char *filename);



#endif // USER_DATA_MANAGER_H