/**
 * Questo modulo definisce le funzioni che gestiscono le richieste provenienti dagli utenti.
 *
 * Convenzione: tutte le funzioni di gestione delle richieste hanno il prefisso "handle_".
 *
 * ATTENZIONE:
 * Nessuna di queste funzioni deve liberare la memoria associata a 'request_root'.
 * Tale struttura sarà utilizzata successivamente: è responsabilità del chiamante
 * occuparsi della sua deallocazione.
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "request_handler.h"
#include "cJSON.h"
#include "protocol.h"
#include "data_operator.h"
#include "data_manager.h"

RUserPtr handle_login_request(cJSON *request_root, const UserArray *users)
{
    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!data || !cJSON_IsObject(data))
    {
        return RUserPtr_err("Malformed login request: missing data");
    }

    cJSON *jusername = cJSON_GetObjectItemCaseSensitive(data, USERNAME_FIELD);
    cJSON *jpassword = cJSON_GetObjectItemCaseSensitive(data, PASSWORD_FIELD);
    if (!jusername || !cJSON_IsString(jusername) || !jpassword || !cJSON_IsString(jpassword))
    {
        return RUserPtr_err("Malformed login data");
    }

    const char *username = cJSON_GetStringValue(jusername);
    const char *password = cJSON_GetStringValue(jpassword);
    User *user = user_array_find_by_username(users, username);
    if (!user)
    {
        return RUserPtr_err("User does not exist");
    }
    if (strcmp(user->password, password) != 0)
    {
        return RUserPtr_err("Invalid password");
    }

    return RUserPtr_ok(user);
}

RVoid handle_create_ticket_request(cJSON *request_root)
{
    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!data || !cJSON_IsObject(data))
    {
        return RVoid_err("Malformed login request: missing data");
    }

    cJSON *jtitle = cJSON_GetObjectItemCaseSensitive(data, TITLE_FIELD);
    cJSON *jdesc = cJSON_GetObjectItemCaseSensitive(data, DESCRIPTION_FIELD);
    cJSON *jpriority = cJSON_GetObjectItemCaseSensitive(data, PRIORITY_FIELD);
    cJSON *jcreator = cJSON_GetObjectItemCaseSensitive(data, CREATOR_FIELD);
    if (!jtitle || !cJSON_IsString(jtitle) ||
        !jdesc || !cJSON_IsString(jdesc) ||
        !jpriority || !cJSON_IsNumber(jpriority) ||
        !jcreator || !cJSON_IsString(jcreator))
    {
        return RVoid_err("Malformed create ticket data");
    }

    AddTicketContext add_ticket_context = {
        .title = cJSON_GetStringValue(jtitle),
        .description = cJSON_GetStringValue(jdesc),
        .priority = cJSON_GetNumberValue(jpriority),
        .creator = cJSON_GetStringValue(jcreator)};

    return execute_ticket_list_operation(
        TICKETS_JSON,
        false,
        DEFAULT_PRIORITY_SORT_ORDER,
        add_ticket_operation,
        (const void *)&add_ticket_context);
}

RTicketListPtr handle_search_tickets_request(cJSON *request_root)
{
    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!data || !cJSON_IsObject(data))
    {
        return RTicketListPtr_err("Malformed search tickets request: missing data");
    }

    cJSON *jsearch_field = cJSON_GetObjectItemCaseSensitive(data, SEARCH_FIELD);
    cJSON *jfield_type = cJSON_GetObjectItemCaseSensitive(data, FIELD_TYPE);
    if (!jsearch_field || !cJSON_IsString(jsearch_field) ||
        !jfield_type || !cJSON_IsNumber(jfield_type))
    {
        return RTicketListPtr_err("Malformed search tickets data");
    }

    const char *search_field = cJSON_GetStringValue(jsearch_field);
    FieldType field_type = (FieldType)(int)cJSON_GetNumberValue(jfield_type);
    const void *search_value = NULL;

    int search_value_int;
    cJSON *jsearch_value = cJSON_GetObjectItemCaseSensitive(data, SEARCH_VALUE);
    switch (field_type)
    {
    case FIELD_TYPE_STR:
        if (!jsearch_value || !cJSON_IsString(jsearch_value))
        {
            return RTicketListPtr_err("Malformed search tickets data");
        }
        search_value = cJSON_GetStringValue(jsearch_value);
        break;
    case FIELD_TYPE_INT:
        if (!jsearch_value || !cJSON_IsNumber(jsearch_value))
        {
            return RTicketListPtr_err("Malformed search tickets data");
        }
        search_value_int = (int)cJSON_GetNumberValue(jsearch_value);
        search_value = (const void *)&search_value_int;
        break;
    default:
        return RTicketListPtr_err("Malformed search tickets data: invalid field_type");
        break;
    }

    SearchTicketsContext search_tickets_context = {
        .search_field = search_field,
        .search_value = search_value,
        .filtered_list = NULL};

    RVoid result = execute_ticket_list_operation(
        TICKETS_JSON,
        true,
        DEFAULT_PRIORITY_SORT_ORDER,
        search_tickets_operation,
        (const void *)&search_tickets_context);

    if (RVoid_is_err(result))
    {
        return RTicketListPtr_err(result.err_msg);
    }

    return RTicketListPtr_ok(search_tickets_context.filtered_list);
}

RTicketListPtr handle_get_all_tickets_request(cJSON *)
{
    GetAllTicketsContext get_all_tickets_context = {
        .all_tickets = NULL};

    RVoid result = execute_ticket_list_operation(
        TICKETS_JSON,
        true,
        DEFAULT_PRIORITY_SORT_ORDER,
        get_all_tickets_operation,
        (const void *)&get_all_tickets_context);

    if (RVoid_is_err(result))
    {
        return RTicketListPtr_err(result.err_msg);
    }

    return RTicketListPtr_ok(get_all_tickets_context.all_tickets);
}

RUserArrayPtr handle_get_all_agents_request(cJSON *)
{
    RUserArrayPtr all_users_result = load_user_array_from_file(USERS_JSON);
    if (RUserArrayPtr_is_err(all_users_result))
    {
        return all_users_result;
    }

    UserArray *all_users = all_users_result.value;

    RUserArrayPtr agents_result = user_array_all_agents(all_users);
    user_array_destroy(all_users);
    return agents_result;
}

RVoid handle_assign_ticket_request(cJSON *request_root)
{
    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!data || !cJSON_IsObject(data))
    {
        return RVoid_err("Malformed assign ticket request: missing data");
    }

    cJSON *jticket_id = cJSON_GetObjectItemCaseSensitive(data, ID_FIELD);
    cJSON *jagent_username = cJSON_GetObjectItemCaseSensitive(data, USERNAME_FIELD);
    if (!jticket_id || !cJSON_IsNumber(jticket_id) ||
        !jagent_username || !cJSON_IsString(jagent_username))
    {
        return RVoid_err("Malformed assign ticket data");
    }

    int ticket_id = (int)cJSON_GetNumberValue(jticket_id);
    const char *agent_username = cJSON_GetStringValue(jagent_username);

    AssignTicketContext assign_ticket_context = {
        .ticket_id = ticket_id,
        .agent_username = agent_username};

    return execute_ticket_list_operation(
        TICKETS_JSON,
        false,
        DEFAULT_PRIORITY_SORT_ORDER,
        assign_ticket_operation,
        (const void *)&assign_ticket_context);
}

RVoid handle_modify_ticket_status_request(cJSON *request_root)
{
    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!data || !cJSON_IsObject(data))
    {
        return RVoid_err("Malformed modify ticket status request: missing data");
    }

    cJSON *jticket_id = cJSON_GetObjectItemCaseSensitive(data, ID_FIELD);
    cJSON *jnew_status = cJSON_GetObjectItemCaseSensitive(data, NEW_STATUS);
    if (!jticket_id || !cJSON_IsNumber(jticket_id) ||
        !jnew_status || !cJSON_IsNumber(jnew_status))
    {
        return RVoid_err("Malformed modify ticket status data");
    }

    int ticket_id = (int)cJSON_GetNumberValue(jticket_id);
    TicketStatus new_status = (TicketStatus)(int)cJSON_GetNumberValue(jnew_status);

    RVoid status_validation = validate_ticket_status((int)new_status);
    if (RVoid_is_err(status_validation))
    {
        return status_validation;
    }

    ModifyTicketStatusContext modify_ticket_status_context = {
        .ticket_id = ticket_id,
        .new_status = new_status};

    return execute_ticket_list_operation(
        TICKETS_JSON,
        false,
        DEFAULT_PRIORITY_SORT_ORDER,
        modify_ticket_status_operation,
        (const void *)&modify_ticket_status_context);
}

RVoid handle_modify_ticket_priority_request(cJSON *request_root)
{
    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!data || !cJSON_IsObject(data))
    {
        return RVoid_err("Malformed modify ticket priority request: missing data");
    }

    cJSON *jticket_id = cJSON_GetObjectItemCaseSensitive(data, ID_FIELD);
    cJSON *jnew_priority = cJSON_GetObjectItemCaseSensitive(data, NEW_PRIORITY);
    if (!jticket_id || !cJSON_IsNumber(jticket_id) ||
        !jnew_priority || !cJSON_IsNumber(jnew_priority))
    {
        return RVoid_err("Malformed modify ticket priority data");
    }

    int ticket_id = (int)cJSON_GetNumberValue(jticket_id);
    TicketPriority new_priority = (TicketPriority)(int)cJSON_GetNumberValue(jnew_priority);

    RVoid priority_validation = validate_ticket_priority((int)new_priority);
    if (RVoid_is_err(priority_validation))
    {
        return priority_validation;
    }

    ModifyTicketPriorityContext modify_ticket_priority_context = {
        .ticket_id = ticket_id,
        .new_priority = new_priority};

    return execute_ticket_list_operation(
        TICKETS_JSON,
        false,
        DEFAULT_PRIORITY_SORT_ORDER,
        modify_ticket_priority_operation,
        (const void *)&modify_ticket_priority_context);
}
