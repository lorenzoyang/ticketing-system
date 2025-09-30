#ifndef REQUEST_SENDER_H
#define REQUEST_SENDER_H

#include "result.h"
#include "user.h"
#include "ticket.h"
#include "protocol.h"

RVoid send_login_request(const int client_fd, const User *user);

RVoid send_create_ticket_request(const int client_fd, const char *title, const char *description, const TicketPriority priority, const char *creator);

RVoid send_search_tickets_request(const int client_fd, const char *search_field, const FieldType field_type, const void *search_value);

RVoid send_get_all_tickets_request(const int client_fd);

RVoid send_get_all_agents_request(const int client_fd);

RVoid send_assign_ticket_request(const int client_fd, const int ticket_id, const char *agent_username);

RVoid send_modify_ticket_status_request(const int client_fd, const int ticket_id, const TicketStatus new_status);

RVoid send_modify_ticket_priority_request(const int client_fd, const int ticket_id, const TicketPriority new_priority);

#endif // REQUEST_SENDER_H