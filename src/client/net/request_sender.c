#include <arpa/inet.h>
#include <string.h>
#include <stdio.h>

#include "request_sender.h"
#include "cJSON.h"
#include "protocol.h"

// funzione privata di supporto per l'invio di richieste
static RVoid send_json_request(const int client_fd, cJSON *request_root)
{
    if (!request_root)
    {
        return RVoid_err("Failed to create JSON object");
    }

    char *request_json = cJSON_Print(request_root);
    cJSON_Delete(request_root);
    if (!request_json)
    {
        return RVoid_err("Failed to serialize JSON request");
    }

    RVoid send_result = send_with_size_prefix(client_fd, request_json);
    cJSON_free(request_json);
    return send_result;
}

// funzione privata di supporto per creare una richiesta con comando e oggetto dati vuoto
static cJSON *create_request_with_data(const char *command)
{
    if (!command)
    {
        return NULL;
    }

    cJSON *request_root = cJSON_CreateObject();
    if (!request_root)
    {
        return NULL;
    }

    cJSON_AddStringToObject(request_root, "command", command);

    cJSON *data = cJSON_CreateObject();
    if (!data)
    {
        cJSON_Delete(request_root);
        return NULL;
    }
    cJSON_AddItemToObject(request_root, "data", data);
    return request_root;
}

// funzione privata di supporto per l'invio di richieste con solo il comando e dati vuoti
static RVoid send_command_only_request(const int client_fd, const char *command)
{
    if (!command)
    {
        return RVoid_err("Invalid argument: command is NULL");
    }

    cJSON *request_root = create_request_with_data(command);
    if (!request_root)
    {
        return RVoid_err("Failed to create JSON object");
    }

    return send_json_request(client_fd, request_root);
}

/**
 * {
 *      "command": LOGIN_COMMAND,
 *      "data": {
 *          USERNAME_FIELD: "<username>",
 *          PASSWORD_FIELD: "<password>"
 *      }
 * }
 */
RVoid send_login_request(const int client_fd, const User *user)
{
    if (!user)
    {
        return RVoid_err("Invalid argument: user is NULL");
    }

    cJSON *request_root = create_request_with_data(LOGIN_COMMAND);
    if (!request_root)
    {
        return RVoid_err("Failed to create JSON object");
    }

    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    cJSON_AddStringToObject(data, USERNAME_FIELD, user->username);
    cJSON_AddStringToObject(data, PASSWORD_FIELD, user->password);

    return send_json_request(client_fd, request_root);
}

/**
 * {
 *      "command": CREATE_TICKET_COMMAND,
 *      "data": {
 *          TITLE_FIELD: "<ticket_title>",
 *          DESCRIPTION_FIELD: "<ticket_description>",
 *          PRIORITY_FIELD: "<ticket_priority>",
 *          CREATOR_FIELD: "<ticket_creator>"
 *      }
 * }
 */
RVoid send_create_ticket_request(const int client_fd, const char *title, const char *description, const TicketPriority priority, const char *creator)
{
    if (!title || !description || !creator)
    {
        return RVoid_err("Invalid arguments: title, description, or creator is NULL");
    }

    cJSON *request_root = create_request_with_data(CREATE_TICKET_COMMAND);
    if (!request_root)
    {
        return RVoid_err("Failed to create JSON object");
    }

    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    cJSON_AddStringToObject(data, TITLE_FIELD, title);
    cJSON_AddStringToObject(data, DESCRIPTION_FIELD, description);
    cJSON_AddNumberToObject(data, PRIORITY_FIELD, (int)priority);
    cJSON_AddStringToObject(data, CREATOR_FIELD, creator);

    return send_json_request(client_fd, request_root);
}

/**
 * {
 *     "command": SEARCH_TICKETS_COMMAND,
 *     "data": {
 *         SEARCH_FIELD: "<search_field>",
 *         FIELD_TYPE: "<field_type>",
 *         SEARCH_VALUE: "<search_value>",
 *     }
 * }
 */
RVoid send_search_tickets_request(const int client_fd, const char *search_field, const FieldType field_type, const void *search_value)
{
    if (!search_field || !search_value)
    {
        return RVoid_err("Invalid argument: search_field or search_value is NULL");
    }

    cJSON *request_root = create_request_with_data(SEARCH_TICKETS_COMMAND);
    if (!request_root)
    {
        return RVoid_err("Failed to create JSON object");
    }

    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    cJSON_AddStringToObject(data, SEARCH_FIELD, search_field);
    cJSON_AddNumberToObject(data, FIELD_TYPE, (int)field_type);
    switch (field_type)
    {
    case FIELD_TYPE_STR:
        cJSON_AddStringToObject(data, SEARCH_VALUE, (const char *)search_value);
        break;
    case FIELD_TYPE_INT:
        cJSON_AddNumberToObject(data, SEARCH_VALUE, *(const int *)search_value);
        break;
    default:
        cJSON_Delete(request_root);
        return RVoid_err("Unsupported field type");
    }

    return send_json_request(client_fd, request_root);
}

/**
 * {
 *     "command": GET_ALL_TICKETS_COMMAND
 * }
 */
RVoid send_get_all_tickets_request(const int client_fd)
{
    return send_command_only_request(client_fd, GET_ALL_TICKETS_COMMAND);
}

/**
 * {
 *     "command": GET_ALL_AGENTS_COMMAND
 * }
 */
RVoid send_get_all_agents_request(const int client_fd)
{
    return send_command_only_request(client_fd, GET_ALL_AGENTS_COMMAND);
}

/**
 * {
 *     "command": ASSIGN_TICKET_COMMAND,
 *     "data": {
 *         "ticket_id": <ticket_id>,
 *         "agent_username": "<agent_username>"
 *     }
 * }
 */
RVoid send_assign_ticket_request(const int client_fd, const int ticket_id, const char *agent_username)
{
    if (!agent_username)
    {
        return RVoid_err("Invalid argument: agent_username is NULL");
    }

    cJSON *request_root = create_request_with_data(ASSIGN_TICKET_COMMAND);
    if (!request_root)
    {
        return RVoid_err("Failed to create JSON object");
    }

    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    cJSON_AddNumberToObject(data, ID_FIELD, ticket_id);
    cJSON_AddStringToObject(data, USERNAME_FIELD, agent_username);

    return send_json_request(client_fd, request_root);
}

/**
 * {
 *     "command": MODIFY_TICKET_STATUS_COMMAND,
 *     "data": {
 *         ID_FIELD: <ticket_id>,
 *         NEW_STATUS: <new_status>
 *     }
 * }
 */
RVoid send_modify_ticket_status_request(const int client_fd, const int ticket_id, const TicketStatus new_status)
{
    cJSON *request_root = create_request_with_data(MODIFY_TICKET_STATUS_COMMAND);
    if (!request_root)
    {
        return RVoid_err("Failed to create JSON object");
    }

    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    cJSON_AddNumberToObject(data, ID_FIELD, ticket_id);
    cJSON_AddNumberToObject(data, NEW_STATUS, (int)new_status);

    return send_json_request(client_fd, request_root);
}

/**
 * {
 *     "command": MODIFY_TICKET_PRIORITY_COMMAND,
 *     "data": {
 *         ID_FIELD: <ticket_id>,
 *         NEW_PRIORITY: <new_priority>
 *     }
 * }
 */
RVoid send_modify_ticket_priority_request(const int client_fd, const int ticket_id, const TicketPriority new_priority)
{
    cJSON *request_root = create_request_with_data(MODIFY_TICKET_PRIORITY_COMMAND);
    if (!request_root)
    {
        return RVoid_err("Failed to create JSON object");
    }

    cJSON *data = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    cJSON_AddNumberToObject(data, ID_FIELD, ticket_id);
    cJSON_AddNumberToObject(data, NEW_PRIORITY, (int)new_priority);

    return send_json_request(client_fd, request_root);
}
