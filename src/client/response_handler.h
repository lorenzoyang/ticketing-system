#ifndef RESPONSE_HANDLER_H
#define RESPONSE_HANDLER_H

#include "result.h"
#include "user.h"
#include "ticket_list.h"

RUser handle_login_response(const int client_fd);

RVoid handle_create_ticket_response(const int client_fd);

RTicketListPtr handle_get_user_tickets_response(const int client_fd);

#endif // RESPONSE_HANDLER_H