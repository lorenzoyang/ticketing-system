#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "response_handler.h"
#include "protocol.h"
#include "cJSON.h"
#include "user.h"

// funzione privata di supporto per gestire risposte con solo stato
static RVoid handle_status_only_response(const int client_fd)
{
    RCharPtr result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(result))
    {
        return RVoid_err(result.err_msg);
    }

    CharPtr response = result.value;

    cJSON *root = cJSON_Parse(response);
    free(response);
    if (!root)
    {
        return RVoid_err("Failed to parse response JSON");
    }

    cJSON *jstatus = cJSON_GetObjectItemCaseSensitive(root, "status");
    cJSON *jmessage = cJSON_GetObjectItemCaseSensitive(root, "message");

    if (!jstatus || !cJSON_IsString(jstatus))
    {
        cJSON_Delete(root);
        return RVoid_err("Malformed response: missing status");
    }
    if (!jmessage || !cJSON_IsString(jmessage))
    {
        cJSON_Delete(root);
        return RVoid_err("Malformed response: missing message");
    }

    if (strcmp(jstatus->valuestring, JSON_STATUS_SUCCESS) == 0)
    {
        cJSON_Delete(root);
        return RVoid_ok();
    }

    char *err_msg_copy = strdup(cJSON_GetStringValue(jmessage));
    cJSON_Delete(root);
    if (!err_msg_copy)
    {
        return RVoid_err("Failed to allocate memory for error message");
    }
    return RVoid_err(err_msg_copy);
}

RUser handle_login_response(const int client_fd)
{
    RCharPtr result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(result))
    {
        return RUser_err(result.err_msg);
    }

    CharPtr response = result.value;

    cJSON *root = cJSON_Parse(response);
    free(response);
    if (!root)
    {
        return RUser_err("Failed to parse response JSON");
    }

    cJSON *jstatus = cJSON_GetObjectItemCaseSensitive(root, "status");
    cJSON *jmessage = cJSON_GetObjectItemCaseSensitive(root, "message");

    if (!jstatus || !cJSON_IsString(jstatus))
    {
        cJSON_Delete(root);
        return RUser_err("Malformed response: missing status");
    }
    if (!jmessage || !cJSON_IsString(jmessage))
    {
        cJSON_Delete(root);
        return RUser_err("Malformed response: missing message");
    }

    if (strcmp(jstatus->valuestring, JSON_STATUS_SUCCESS) == 0)
    {
        cJSON *data = cJSON_GetObjectItemCaseSensitive(root, "data");
        if (!data || !cJSON_IsObject(data))
        {
            cJSON_Delete(root);
            return RUser_err("Malformed response: missing data");
        }

        cJSON *jusername = cJSON_GetObjectItemCaseSensitive(data, USERNAME_FIELD);
        cJSON *jpassword = cJSON_GetObjectItemCaseSensitive(data, PASSWORD_FIELD);
        cJSON *jtype = cJSON_GetObjectItemCaseSensitive(data, USER_TYPE_FIELD);

        if (!jusername || !cJSON_IsString(jusername) ||
            !jpassword || !cJSON_IsString(jpassword) ||
            !jtype || !cJSON_IsNumber(jtype))
        {
            cJSON_Delete(root);
            return RUser_err("Malformed response: invalid data");
        }

        User user;
        strncpy(user.username, cJSON_GetStringValue(jusername), MAX_USERNAME_LENGTH - 1);
        user.username[MAX_USERNAME_LENGTH - 1] = '\0';
        strncpy(user.password, cJSON_GetStringValue(jpassword), MAX_PASSWORD_LENGTH - 1);
        user.password[MAX_PASSWORD_LENGTH - 1] = '\0';
        user.type = (UserType)(int)cJSON_GetNumberValue(jtype);

        cJSON_Delete(root);
        return RUser_ok(user);
    }

    char *err_msg_copy = strdup(cJSON_GetStringValue(jmessage));
    cJSON_Delete(root);
    if (!err_msg_copy)
    {
        return RUser_err("Failed to allocate memory for error message");
    }
    return RUser_err(err_msg_copy);
}

RVoid handle_create_ticket_response(const int client_fd)
{
    return handle_status_only_response(client_fd);
}

RTicketListPtr handle_search_tickets_response(const int client_fd)
{
    RCharPtr result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(result))
    {
        return RTicketListPtr_err(result.err_msg);
    }

    CharPtr response = result.value;

    cJSON *root = cJSON_Parse(response);
    free(response);
    if (!root)
    {
        return RTicketListPtr_err("Failed to parse response JSON");
    }

    cJSON *jstatus = cJSON_GetObjectItemCaseSensitive(root, "status");
    cJSON *jmessage = cJSON_GetObjectItemCaseSensitive(root, "message");

    if (!jstatus || !cJSON_IsString(jstatus))
    {
        cJSON_Delete(root);
        return RTicketListPtr_err("Malformed response: missing status");
    }
    if (!jmessage || !cJSON_IsString(jmessage))
    {
        cJSON_Delete(root);
        return RTicketListPtr_err("Malformed response: missing message");
    }

    if (strcmp(cJSON_GetStringValue(jstatus), JSON_STATUS_SUCCESS) == 0)
    {
        cJSON *data = cJSON_GetObjectItemCaseSensitive(root, "data");
        if (!data)
        {
            cJSON_Delete(root);
            return RTicketListPtr_err("Malformed response: missing data");
        }

        cJSON *jtickets = cJSON_GetObjectItemCaseSensitive(data, TICKETS_FIELD);

        if (!jtickets || !cJSON_IsArray(jtickets))
        {
            cJSON_Delete(root);
            return RTicketListPtr_err("Malformed response: missing tickets or invalid format");
        }

        char *tickets_json = cJSON_Print(jtickets);
        if (!tickets_json)
        {
            cJSON_Delete(root);
            return RTicketListPtr_err("Failed to serialize tickets array");
        }

        RTicketListPtr list_result = ticket_list_from_json(tickets_json);
        cJSON_free(tickets_json);
        cJSON_Delete(root);
        return list_result;
    }

    char *err_msg_copy = strdup(cJSON_GetStringValue(jmessage));
    cJSON_Delete(root);
    if (!err_msg_copy)
    {
        return RTicketListPtr_err("Failed to allocate memory for error message");
    }
    return RTicketListPtr_err(err_msg_copy);
}

RTicketListPtr handle_get_all_tickets_response(const int client_fd)
{
    return handle_search_tickets_response(client_fd);
}

RUserArrayPtr handle_get_all_agents_response(const int client_fd)
{
    RCharPtr result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(result))
    {
        return RUserArrayPtr_err(result.err_msg);
    }

    CharPtr response = result.value;

    cJSON *root = cJSON_Parse(response);
    free(response);
    if (!root)
    {
        return RUserArrayPtr_err("Failed to parse response JSON");
    }

    cJSON *jstatus = cJSON_GetObjectItemCaseSensitive(root, "status");
    cJSON *jmessage = cJSON_GetObjectItemCaseSensitive(root, "message");

    if (!jstatus || !cJSON_IsString(jstatus))
    {
        cJSON_Delete(root);
        return RUserArrayPtr_err("Malformed response: missing status");
    }
    if (!jmessage || !cJSON_IsString(jmessage))
    {
        cJSON_Delete(root);
        return RUserArrayPtr_err("Malformed response: missing message");
    }

    if (strcmp(cJSON_GetStringValue(jstatus), JSON_STATUS_SUCCESS) == 0)
    {
        cJSON *data = cJSON_GetObjectItemCaseSensitive(root, "data");
        if (!data)
        {
            cJSON_Delete(root);
            return RUserArrayPtr_err("Malformed response: missing data");
        }

        cJSON *jagents = cJSON_GetObjectItemCaseSensitive(data, USERS_FIELD);

        if (!jagents || !cJSON_IsArray(jagents))
        {
            cJSON_Delete(root);
            return RUserArrayPtr_err("Malformed response: missing agents (users) or invalid format");
        }

        char *agents_json = cJSON_Print(jagents);
        if (!agents_json)
        {
            cJSON_Delete(root);
            return RUserArrayPtr_err("Failed to serialize agents array");
        }

        RUserArrayPtr list_result = user_array_from_json(agents_json);
        cJSON_free(agents_json);
        cJSON_Delete(root);
        return list_result;
    }

    char *err_msg_copy = strdup(cJSON_GetStringValue(jmessage));
    cJSON_Delete(root);
    if (!err_msg_copy)
    {
        return RUserArrayPtr_err("Failed to allocate memory for error message");
    }
    return RUserArrayPtr_err(err_msg_copy);
}

RVoid handle_assign_ticket_response(const int client_fd)
{
    return handle_status_only_response(client_fd);
}

RVoid handle_modify_ticket_status_response(const int client_fd)
{
    return handle_status_only_response(client_fd);
}

RVoid handle_modify_ticket_priority_response(const int client_fd)
{
    return handle_status_only_response(client_fd);
}