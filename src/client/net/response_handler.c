#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <string.h>

#include "response_handler.h"
#include "protocol.h"
#include "cJSON.h"

// funzione privata di supporto per estrarre "status" e "message" da una risposta JSON
static bool get_status_message(cJSON *root, cJSON **jstatus, cJSON **jmessage, const char **err_msg)
{
    *jstatus = cJSON_GetObjectItemCaseSensitive(root, "status");
    *jmessage = cJSON_GetObjectItemCaseSensitive(root, "message");

    if (!*jstatus || !cJSON_IsString(*jstatus))
    {
        *err_msg = "Malformed response: missing status";
        return false;
    }
    if (!*jmessage || !cJSON_IsString(*jmessage))
    {
        *err_msg = "Malformed response: missing message";
        return false;
    }
    return true;
}

// funzione privata di supporto per duplicare il messaggio di errore da un oggetto JSON
static char *dup_json_message(const cJSON *jmessage)
{
    const char *msg = cJSON_GetStringValue(jmessage);
    return msg ? strdup(msg) : NULL;
}

// funzione privata di supporto per leggere e validare la risposta JSON
static RVoid parse_response_root(const int client_fd, cJSON **root, cJSON **jstatus, cJSON **jmessage)
{
    if (!root || !jstatus || !jmessage)
    {
        return RVoid_err("Invalid argument: output pointers are NULL");
    }

    RCharPtr result = recv_with_size_prefix(client_fd);
    PROPAGATE_ERR(result, RVoid);

    CharPtr response = result.value;

    *root = cJSON_Parse(response);
    free(response);
    if (!*root)
    {
        return RVoid_err("Failed to parse response JSON");
    }

    const char *err_msg = NULL;
    if (!get_status_message(*root, jstatus, jmessage, &err_msg))
    {
        cJSON_Delete(*root);
        *root = NULL;
        return RVoid_err(err_msg);
    }

    return RVoid_ok();
}

// funzione privata di supporto per ottenere l'array dati come JSON string
static RCharPtr read_array_response(const int client_fd, const char *array_field,
                                    const char *missing_data_msg, const char *missing_array_msg,
                                    const char *serialize_msg)
{
    cJSON *root = NULL;
    cJSON *jstatus = NULL;
    cJSON *jmessage = NULL;

    RVoid parse_result = parse_response_root(client_fd, &root, &jstatus, &jmessage);
    PROPAGATE_ERR(parse_result, RCharPtr);

    if (strcmp(cJSON_GetStringValue(jstatus), JSON_STATUS_SUCCESS) == 0)
    {
        cJSON *data = cJSON_GetObjectItemCaseSensitive(root, "data");
        if (!data || !cJSON_IsObject(data))
        {
            cJSON_Delete(root);
            return RCharPtr_err(missing_data_msg);
        }

        cJSON *jarray = cJSON_GetObjectItemCaseSensitive(data, array_field);
        if (!jarray || !cJSON_IsArray(jarray))
        {
            cJSON_Delete(root);
            return RCharPtr_err(missing_array_msg);
        }

        char *array_json = cJSON_Print(jarray);
        cJSON_Delete(root);
        if (!array_json)
        {
            return RCharPtr_err(serialize_msg);
        }

        return RCharPtr_ok(array_json);
    }

    char *err_msg_copy = dup_json_message(jmessage);
    cJSON_Delete(root);
    if (!err_msg_copy)
    {
        return RCharPtr_err("Failed to allocate memory for error message");
    }
    return RCharPtr_err(err_msg_copy);
}

// funzione privata di supporto per gestire risposte con solo stato
static RVoid handle_status_only_response(const int client_fd)
{
    cJSON *root = NULL;
    cJSON *jstatus = NULL;
    cJSON *jmessage = NULL;

    RVoid parse_result = parse_response_root(client_fd, &root, &jstatus, &jmessage);
    PROPAGATE_ERR(parse_result, RVoid);

    if (strcmp(cJSON_GetStringValue(jstatus), JSON_STATUS_SUCCESS) == 0)
    {
        cJSON_Delete(root);
        return RVoid_ok();
    }

    char *err_msg_copy = dup_json_message(jmessage);
    cJSON_Delete(root);
    if (!err_msg_copy)
    {
        return RVoid_err("Failed to allocate memory for error message");
    }
    return RVoid_err(err_msg_copy);
}

RUser handle_login_response(const int client_fd)
{
    cJSON *root = NULL;
    cJSON *jstatus = NULL;
    cJSON *jmessage = NULL;

    RVoid parse_result = parse_response_root(client_fd, &root, &jstatus, &jmessage);
    PROPAGATE_ERR(parse_result, RUser);

    if (strcmp(cJSON_GetStringValue(jstatus), JSON_STATUS_SUCCESS) == 0)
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

    char *err_msg_copy = dup_json_message(jmessage);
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
    RCharPtr result = read_array_response(
        client_fd,
        TICKETS_FIELD,
        "Malformed response: missing data",
        "Malformed response: missing tickets or invalid format",
        "Failed to serialize tickets array");
    PROPAGATE_ERR(result, RTicketListPtr);

    RTicketListPtr list_result = ticket_list_from_json(result.value);
    cJSON_free(result.value);
    return list_result;
}

RTicketListPtr handle_get_all_tickets_response(const int client_fd)
{
    return handle_search_tickets_response(client_fd);
}

RUserArrayPtr handle_get_all_agents_response(const int client_fd)
{
    RCharPtr result = read_array_response(
        client_fd,
        USERS_FIELD,
        "Malformed response: missing data",
        "Malformed response: missing agents (users) or invalid format",
        "Failed to serialize agents array");
    PROPAGATE_ERR(result, RUserArrayPtr);

    RUserArrayPtr list_result = user_array_from_json(result.value);
    cJSON_free(result.value);
    return list_result;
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
