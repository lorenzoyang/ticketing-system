#ifndef REQUEST_HANDLER_H
#define REQUEST_HANDLER_H

#include "user_array.h"
#include "ticket_list.h"
#include "cJSON.h"

RUserPtr handle_login_request(cJSON *request_root, const UserArray *users);

RVoid handle_create_ticket_request(cJSON *request_root);

RTicketListPtr handle_get_user_tickets_request(cJSON *request_root);

#endif // REQUEST_HANDLER_H