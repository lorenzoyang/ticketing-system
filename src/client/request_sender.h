#ifndef REQUEST_SENDER_H
#define REQUEST_SENDER_H

#include "result.h"
#include "user.h"
#include "ticket.h"

RVoid send_login_request(const int client_fd, const User *user);

RVoid send_create_ticket_request(const int client_fd, const char *title, const char *description, const TicketPriority priority, const char *creator);

RVoid send_search_tickets_request(const int client_fd, const char *search_field, const char *search_value);

RVoid send_get_user_tickets_request(const int client_fd, const char *username);

#endif // REQUEST_SENDER_H