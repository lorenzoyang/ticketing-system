#ifndef RPC_CLIENT_H
#define RPC_CLIENT_H

#include "result.h"
#include "user.h"
#include "ticket.h"
#include "ticket_list.h"
#include "user_array.h"

RUser rpc_login(const int client_fd, const User *user);

RVoid rpc_create_ticket(const int client_fd, char *title, char *description, TicketPriority *priority, const char *creator);

RTicketListPtr rpc_search_tickets(const int client_fd, const char *search_field, const FieldType field_type, const void *search_value);

RTicketListPtr rpc_get_all_tickets(const int client_fd);

RUserArrayPtr rpc_get_all_agents(const int client_fd);

RVoid rpc_assign_ticket(const int client_fd, const int ticket_id, const char *assignee);

RVoid rpc_modify_ticket_status(const int client_fd, const int ticket_id, const TicketStatus new_status);

RVoid rpc_modify_ticket_priority(const int client_fd, const int ticket_id, const TicketPriority new_priority);

#endif // RPC_CLIENT_H