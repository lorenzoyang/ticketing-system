#include "rpc_client.h"
#include "ticket.h"
#include "user_operation.h"
#include "request_sender.h"
#include "response_handler.h"
#include "user_input.h"

RVoid rpc_create_ticket(const int client_fd, char *title, char *description, TicketPriority *priority, const char *creator)
{
    if (!title || !description || !priority || !creator)
    {
        return RVoid_err("Invalid arguments: title, description, priority, or creator is NULL");
    }

    RVoid result;

    result = ticket_data_from_client(title, MAX_TITLE_LENGTH, description, MAX_DESCRIPTION_LENGTH, priority);
    if (RVoid_is_err(result))
    {
        return result;
    }

    result = send_create_ticket_request(client_fd, title, description, *priority, creator);
    if (RVoid_is_err(result))
    {
        return result;
    }

    result = handle_create_ticket_response(client_fd);
    if (RVoid_is_err(result))
    {
        return result;
    }

    return RVoid_ok();
}

RTicketListPtr rpc_search_tickets(const int client_fd, const char *search_field, const FieldType field_type, const void *search_value)
{
    if (!search_field || !search_value)
    {
        return RTicketListPtr_err("Invalid arguments: search_field or search_value is NULL");
    }

    RVoid send_result = send_search_tickets_request(client_fd, search_field, field_type, search_value);
    if (RVoid_is_err(send_result))
    {
        return RTicketListPtr_err(send_result.err_msg);
    }

    RTicketListPtr response_result = handle_search_tickets_response(client_fd);

    return response_result;
}

RTicketListPtr rpc_get_all_tickets(const int client_fd)
{
    RVoid send_result = send_get_all_tickets_request(client_fd);
    if (RVoid_is_err(send_result))
    {
        return RTicketListPtr_err(send_result.err_msg);
    }

    RTicketListPtr response_result = handle_get_all_tickets_response(client_fd);

    return response_result;
}

RUserArrayPtr rpc_get_all_agents(const int client_fd)
{
    RVoid send_result = send_get_all_agents_request(client_fd);
    if (RVoid_is_err(send_result))
    {
        return RUserArrayPtr_err(send_result.err_msg);
    }

    RUserArrayPtr response_result = handle_get_all_agents_response(client_fd);

    return response_result;
}

RVoid rpc_assign_ticket(const int client_fd, const int ticket_id, const char *assignee)
{
    if (ticket_id <= 0 || !assignee)
    {
        return RVoid_err("Invalid arguments: ticket_id must be positive and assignee cannot be NULL");
    }

    RVoid send_result = send_assign_ticket_request(client_fd, ticket_id, assignee);
    if (RVoid_is_err(send_result))
    {
        return send_result;
    }

    RVoid response_result = handle_assign_ticket_response(client_fd);

    return response_result;
}

RVoid rpc_modify_ticket_status(const int client_fd, const int ticket_id, const TicketStatus new_status)
{
    if (ticket_id <= 0)
    {
        return RVoid_err("Invalid argument: ticket_id must be positive");
    }

    RVoid send_result = send_modify_ticket_status_request(client_fd, ticket_id, new_status);
    if (RVoid_is_err(send_result))
    {
        return send_result;
    }

    RVoid response_result = handle_modify_ticket_status_response(client_fd);

    return response_result;
}

RVoid rpc_modify_ticket_priority(const int client_fd, const int ticket_id, const TicketPriority new_priority)
{
    if (ticket_id <= 0)
    {
        return RVoid_err("Invalid argument: ticket_id must be positive");
    }

    RVoid send_result = send_modify_ticket_priority_request(client_fd, ticket_id, new_priority);
    if (RVoid_is_err(send_result))
    {
        return send_result;
    }

    RVoid response_result = handle_modify_ticket_priority_response(client_fd);

    return response_result;
}
