#ifndef REQUEST_HANDLER_H
#define REQUEST_HANDLER_H

#include "user_array.h"
#include "ticket_list.h"

RVoid handle_login_request(const int client_fd, const UserArray *users);

RVoid handle_create_ticket_request(const int client_fd);

#endif // REQUEST_HANDLER_H