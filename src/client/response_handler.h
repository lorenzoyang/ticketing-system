#ifndef RESPONSE_HANDLER_H
#define RESPONSE_HANDLER_H

#include "result.h"
#include "user_array.h"
#include "ticket_list.h"

RUser handle_login_response(const int client_fd);

RVoid handle_create_ticket_response(const int client_fd);

RTicketListPtr handle_search_tickets_response(const int client_fd);

RTicketListPtr handle_get_all_tickets_response(const int client_fd);

RUserArrayPtr handle_get_all_agents_response(const int client_fd);

RVoid handle_assign_ticket_response(const int client_fd);

RVoid handle_modify_ticket_status_response(const int client_fd);

RVoid handle_modify_ticket_priority_response(const int client_fd);

#endif // RESPONSE_HANDLER_H