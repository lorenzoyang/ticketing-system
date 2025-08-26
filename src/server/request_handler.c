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

RTicketListPtr handle_get_user_tickets_request(cJSON *request_root)
{
    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!data || !cJSON_IsObject(data))
    {
        return RTicketListPtr_err("Malformed get user tickets request: missing data");
    }

    cJSON *jusername = cJSON_GetObjectItemCaseSensitive(data, USERNAME_FIELD);
    if (!jusername || !cJSON_IsString(jusername))
    {
        return RTicketListPtr_err("Malformed get user tickets data: missing username");
    }

    const char *username = cJSON_GetStringValue(jusername);

    GetUserTicketsContext get_user_tickets_context = {
        .username = username,
        .filtered_list = NULL};

    RVoid result = execute_ticket_list_operation(
        TICKETS_JSON,
        true,
        DEFAULT_PRIORITY_SORT_ORDER,
        get_user_tickets_operation,
        (const void *)&get_user_tickets_context);

    if (RVoid_is_err(result))
        return RTicketListPtr_err(result.err_msg);

    return RTicketListPtr_ok(get_user_tickets_context.filtered_list);
}

// RTicketListPtr handle_search_tickets_request(cJSON *request_root)
// {
//     cJSON *jdata = cJSON_GetObjectItemCaseSensitive(request_root, "data");
//     if (!jdata || !cJSON_IsObject(jdata))
//     {
//         cJSON_Delete(request_root);
//         return RTicketListPtr_err("Malformed search tickets request: missing data");
//     }

//     cJSON *jsearch_field = cJSON_GetObjectItemCaseSensitive(jdata, SEARCH_FIELD);
//     cJSON *jsearch_value = cJSON_GetObjectItemCaseSensitive(jdata, SEARCH_VALUE);
//     if (!jsearch_field || !cJSON_IsString(jsearch_field) ||
//         !jsearch_value || !cJSON_IsString(jsearch_value))
//     {
//         cJSON_Delete(request_root);
//         return RTicketListPtr_err("Malformed search tickets data");
//     }

//     const char *search_field = cJSON_GetStringValue(jsearch_field);
//     const char *search_value = cJSON_GetStringValue(jsearch_value);
// }
