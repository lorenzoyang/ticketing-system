/**
 * Questo modulo definisce le funzioni responsabili dell'invio delle risposte ai client.
 *
 * Convenzione:
 * - Tutte le funzioni di invio delle risposte iniziano con il prefisso "send_".
 * - Il file server.c invoca unicamente la funzione 'send_client_response'.
 *   Quest’ultima, in base al comando ricevuto dal client, seleziona e chiama
 *   la funzione di invio specifica corrispondente.
 *
 * Gestione della memoria: Le funzioni specifiche di invio (quindi tutte tranne 'send_client_response')
 * hanno la responsabilità di liberare la memoria allocata per 'request_root'.
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "response_sender.h"
#include "request_handler.h"
#include "protocol.h"
#include "cJSON.h"

// Funzione privata di supporto per l'invio di risposte con solo stato
static RVoid send_status_only_response(const int client_fd, const RVoid result, const char *success_msg)
{
    if (!success_msg)
    {
        return RVoid_err("Invalid argument: success_msg is NULL");
    }

    cJSON *response_root = cJSON_CreateObject();
    if (!response_root)
    {
        return RVoid_err("Failed to create response JSON");
    }

    if (RVoid_is_err(result))
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_ERROR);
        cJSON_AddStringToObject(response_root, "message", result.err_msg);
    }
    else
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_SUCCESS);
        cJSON_AddStringToObject(response_root, "message", success_msg);
    }

    char *response_json = cJSON_Print(response_root);
    cJSON_Delete(response_root);

    if (!response_json)
    {
        return RVoid_err("Failed to serialize response JSON");
    }

    RVoid send_result = send_with_size_prefix(client_fd, response_json);
    cJSON_free(response_json);

    return send_result;
}

// Funzione principale per l'invio delle risposte ai client
// Si occupa di rilasciare la memoria di request_root
RVoid send_client_response(const int client_fd, const UserArray *users)
{
    RCharPtr request_result = recv_with_size_prefix(client_fd);
    PROPAGATE_ERR(request_result, RVoid);

    char *request_json = request_result.value;

    cJSON *request_root = cJSON_Parse(request_json);
    free(request_json);
    if (!request_root)
    {
        return RVoid_err("Failed to parse client request JSON");
    }

    cJSON *jcommand = cJSON_GetObjectItemCaseSensitive(request_root, "command");
    if (!jcommand || !cJSON_IsString(jcommand))
    {
        cJSON_Delete(request_root);
        return RVoid_err("Malformed request: missing command");
    }

    RVoid response_result;
    if (strcmp(cJSON_GetStringValue(jcommand), LOGIN_COMMAND) == 0)
    {
        response_result = send_login_response(client_fd, request_root, users);
    }
    else if (strcmp(cJSON_GetStringValue(jcommand), CREATE_TICKET_COMMAND) == 0)
    {
        response_result = send_create_ticket_response(client_fd, request_root);
    }
    else if (strcmp(cJSON_GetStringValue(jcommand), SEARCH_TICKETS_COMMAND) == 0)
    {
        response_result = send_search_tickets_response(client_fd, request_root);
    }
    else if (strcmp(cJSON_GetStringValue(jcommand), GET_ALL_TICKETS_COMMAND) == 0)
    {
        response_result = send_get_all_tickets_response(client_fd, request_root);
    }
    else if (strcmp(cJSON_GetStringValue(jcommand), GET_ALL_AGENTS_COMMAND) == 0)
    {
        response_result = send_get_all_agents_response(client_fd, request_root);
    }
    else if (strcmp(cJSON_GetStringValue(jcommand), ASSIGN_TICKET_COMMAND) == 0)
    {
        response_result = send_assign_ticket_response(client_fd, request_root);
    }
    else if (strcmp(cJSON_GetStringValue(jcommand), MODIFY_TICKET_STATUS_COMMAND) == 0)
    {
        response_result = send_modify_ticket_status_response(client_fd, request_root);
    }
    else if (strcmp(cJSON_GetStringValue(jcommand), MODIFY_TICKET_PRIORITY_COMMAND) == 0)
    {
        response_result = send_modify_ticket_priority_response(client_fd, request_root);
    }
    else
    {
        response_result = RVoid_err("Unknown command");
    }

    cJSON_Delete(request_root);
    return response_result;
}

/**
 * {
 *     "status": JSON_STATUS_SUCCESS,
 *     "message": "Login successful"
 *     "data": {
 *        USERNAME_FIELD: "<username>",
 *        PASSWORD_FIELD: "<password>",
 *        USER_TYPE_FIELD: "<type>"
 *     }
 * }
 *
 * {
 *     "status": JSON_STATUS_ERROR,
 *     "message": "Login failed"
 * }
 */
RVoid send_login_response(const int client_fd, cJSON *request_root, const UserArray *users)
{
    if (!request_root || !users)
    {
        return RVoid_err("Invalid arguments: request_root or users is NULL");
    }

    // user contenuto nel RUserPtr fa parte del UserArray (users)
    RUserPtr result = handle_login_request(request_root, users);

    cJSON *response_root = cJSON_CreateObject();
    if (!response_root)
    {
        return RVoid_err("Failed to create response JSON");
    }

    if (RUserPtr_is_err(result))
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_ERROR);
        cJSON_AddStringToObject(response_root, "message", result.err_msg);
    }
    else
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_SUCCESS);
        cJSON_AddStringToObject(response_root, "message", "Login successful");

        User *user = result.value;

        cJSON *data = cJSON_CreateObject();
        if (!data)
        {
            return RVoid_err("Failed to create data object in response JSON");
        }

        cJSON_AddStringToObject(data, USERNAME_FIELD, user->username);
        cJSON_AddStringToObject(data, PASSWORD_FIELD, user->password);
        cJSON_AddNumberToObject(data, USER_TYPE_FIELD, (int)user->type);
        cJSON_AddItemToObject(response_root, "data", data);
    }

    char *response_json = cJSON_Print(response_root);
    cJSON_Delete(response_root);
    if (!response_json)
    {
        return RVoid_err("Failed to serialize response JSON");
    }

    RVoid send_result = send_with_size_prefix(client_fd, response_json);
    cJSON_free(response_json);

    return send_result;
}

/**
 * {
 *      "status": JSON_STATUS_SUCCESS,
 *      "message": "Ticket created successfully"
 * }
 *
 * {
 *      "status": JSON_STATUS_ERROR,
 *      "message": "Ticket creation failed"
 * }
 */
RVoid send_create_ticket_response(const int client_fd, cJSON *request_root)
{
    if (!request_root)
    {
        return RVoid_err("Invalid argument: request_root is NULL");
    }

    RVoid result = handle_create_ticket_request(request_root);

    return send_status_only_response(client_fd, result, "Ticket created successfully");
}

/**
 * {
 *      "status": JSON_STATUS_SUCCESS,
 *      "message": "Tickets retrieved successfully",
 *      "data": {
 *          TICKETS_FIELD: [
 *              {
 *                  ID_FIELD: <id>,
 *                  TITLE_FIELD: "<title>",
 *                  DESCRIPTION_FIELD: "<description>",
 *                  CREATION_DATE_FIELD: <creation_date>,
 *                  PRIORITY_FIELD: <priority>,
 *                  STATUS_FIELD: <status>,
 *                  ASSIGNEE_FIELD: "<assignee>",
 *                  CREATOR_FIELD: "<creator>"
 *              },
 *              {
 *                  ...
 *              }
 *          ]
 *      }
 * }
 *
 * {
 *      "status": JSON_STATUS_ERROR,
 *      "message": "Failed to retrieve user tickets"
 * }
 */
RVoid send_search_tickets_response(const int client_fd, cJSON *request_root)
{
    if (!request_root)
    {
        return RVoid_err("Invalid argument: request_root is NULL");
    }

    RTicketListPtr filtered_list_result = handle_search_tickets_request(request_root);

    cJSON *response_root = cJSON_CreateObject();
    if (!response_root)
    {
        if (!RTicketListPtr_is_err(filtered_list_result))
        {
            ticket_list_destroy(filtered_list_result.value);
        }
        return RVoid_err("Failed to create response JSON");
    }

    if (RTicketListPtr_is_err(filtered_list_result))
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_ERROR);
        cJSON_AddStringToObject(response_root, "message", filtered_list_result.err_msg);
    }
    else
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_SUCCESS);
        cJSON_AddStringToObject(response_root, "message", "Tickets retrieved successfully");

        TicketList *filtered_list = filtered_list_result.value;

        cJSON *data = cJSON_CreateObject();
        if (!data)
        {
            ticket_list_destroy(filtered_list);
            cJSON_Delete(response_root);
            return RVoid_err("Failed to create data object in response JSON");
        }

        cJSON *tickets_json_root = ticket_list_to_json(filtered_list);
        ticket_list_destroy(filtered_list);

        if (tickets_json_root == NULL)
        {
            cJSON_Delete(data);
            cJSON_Delete(response_root);
            return RVoid_err("Failed to create tickets JSON array");
        }

        cJSON_AddItemToObject(data, TICKETS_FIELD, tickets_json_root);
        cJSON_AddItemToObject(response_root, "data", data);
    }

    char *response_json = cJSON_Print(response_root);
    cJSON_Delete(response_root);

    if (!response_json)
    {
        return RVoid_err("Failed to serialize response JSON");
    }

    RVoid send_result = send_with_size_prefix(client_fd, response_json);
    cJSON_free(response_json);

    return send_result;
}

/**
 * {
 *      "status": JSON_STATUS_SUCCESS,
 *      "message": "All tickets retrieved successfully",
 *      "data": {
 *          TICKETS_FIELD: [
 *              {
 *                  ID_FIELD: <id>,
 *                  TITLE_FIELD: "<title>",
 *                  DESCRIPTION_FIELD: "<description>",
 *                  CREATION_DATE_FIELD: <creation_date>,
 *                  PRIORITY_FIELD: <priority>,
 *                  STATUS_FIELD: <status>,
 *                  ASSIGNEE_FIELD: "<assignee>",
 *                  CREATOR_FIELD: "<creator>"
 *              },
 *              {
 *                  ...
 *              }
 *          ]
 *      }
 * }
 *
 * {
 *      "status": JSON_STATUS_ERROR,
 *      "message": "Failed to retrieve all tickets"
 * }
 */
RVoid send_get_all_tickets_response(const int client_fd, cJSON *request_root)
{
    if (!request_root)
    {
        return RVoid_err("Invalid argument: request_root is NULL");
    }

    RTicketListPtr all_tickets_result = handle_get_all_tickets_request(request_root);

    cJSON *response_root = cJSON_CreateObject();
    if (!response_root)
    {
        if (!RTicketListPtr_is_err(all_tickets_result))
        {
            ticket_list_destroy(all_tickets_result.value);
        }
        return RVoid_err("Failed to create response JSON");
    }

    if (RTicketListPtr_is_err(all_tickets_result))
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_ERROR);
        cJSON_AddStringToObject(response_root, "message", all_tickets_result.err_msg);
    }
    else
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_SUCCESS);
        cJSON_AddStringToObject(response_root, "message", "All tickets retrieved successfully");

        TicketList *all_tickets = all_tickets_result.value;

        cJSON *data = cJSON_CreateObject();
        if (!data)
        {
            ticket_list_destroy(all_tickets);
            cJSON_Delete(response_root);
            return RVoid_err("Failed to create data object in response JSON");
        }

        cJSON *tickets_json_root = ticket_list_to_json(all_tickets);
        ticket_list_destroy(all_tickets);

        if (tickets_json_root == NULL)
        {
            cJSON_Delete(data);
            cJSON_Delete(response_root);
            return RVoid_err("Failed to create tickets JSON array");
        }

        cJSON_AddItemToObject(data, TICKETS_FIELD, tickets_json_root);
        cJSON_AddItemToObject(response_root, "data", data);
    }

    char *response_json = cJSON_Print(response_root);
    cJSON_Delete(response_root);

    if (!response_json)
    {
        return RVoid_err("Failed to serialize response JSON");
    }

    RVoid send_result = send_with_size_prefix(client_fd, response_json);
    cJSON_free(response_json);

    return send_result;
}

/**
 * {
 *      "status": JSON_STATUS_SUCCESS,
 *      "message": "All agents retrieved successfully",
 *      "data": {
 *          USERS_FIELD: [
 *              {
 *                  USERNAME_FIELD: "<username>",
 *                  PASSWORD_FIELD: "<password>",
 *                  USER_TYPE_FIELD: "<type>"
 *              },
 *              {
 *                  ...
 *              }
 *          ]
 *      }
 * }
 *
 * {
 *      "status": JSON_STATUS_ERROR,
 *      "message": "Failed to retrieve all agents"
 * }
 */
RVoid send_get_all_agents_response(const int client_fd, cJSON *request_root)
{
    if (!request_root)
    {
        return RVoid_err("Invalid argument: request_root is NULL");
    }

    RUserArrayPtr all_agents_result = handle_get_all_agents_request(request_root);

    cJSON *response_root = cJSON_CreateObject();
    if (!response_root)
    {
        if (!RUserArrayPtr_is_err(all_agents_result))
        {
            user_array_destroy(all_agents_result.value);
        }
        return RVoid_err("Failed to create response JSON");
    }

    if (RUserArrayPtr_is_err(all_agents_result))
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_ERROR);
        cJSON_AddStringToObject(response_root, "message", all_agents_result.err_msg);
    }
    else
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_SUCCESS);
        cJSON_AddStringToObject(response_root, "message", "All agents retrieved successfully");

        UserArray *all_agents = all_agents_result.value;

        cJSON *data = cJSON_CreateObject();
        if (!data)
        {
            user_array_destroy(all_agents);
            cJSON_Delete(response_root);
            return RVoid_err("Failed to create data object in response JSON");
        }

        cJSON *agents_json_root = user_array_to_json(all_agents);
        user_array_destroy(all_agents);

        if (agents_json_root == NULL)
        {
            cJSON_Delete(data);
            cJSON_Delete(response_root);
            return RVoid_err("Failed to create agents JSON array");
        }

        cJSON_AddItemToObject(data, USERS_FIELD, agents_json_root);
        cJSON_AddItemToObject(response_root, "data", data);
    }

    char *response_json = cJSON_Print(response_root);
    cJSON_Delete(response_root);

    if (!response_json)
    {
        return RVoid_err("Failed to serialize response JSON");
    }

    RVoid send_result = send_with_size_prefix(client_fd, response_json);
    cJSON_free(response_json);

    return send_result;
}

/**
 * {
 *      "status": JSON_STATUS_SUCCESS,
 *      "message": "Ticket assigned successfully"
 * }
 *
 * {
 *      "status": JSON_STATUS_ERROR,
 *      "message": "Failed to assign ticket"
 * }
 */
RVoid send_assign_ticket_response(const int client_fd, cJSON *request_root)
{
    if (!request_root)
    {
        return RVoid_err("Invalid argument: request_root is NULL");
    }

    RVoid result = handle_assign_ticket_request(request_root);

    return send_status_only_response(client_fd, result, "Ticket assigned successfully");
}

/**
 * {
 *      "status": JSON_STATUS_SUCCESS,
 *      "message": "Ticket status modified successfully"
 * }
 *
 * {
 *      "status": JSON_STATUS_ERROR,
 *      "message": ""
 * }
 */
RVoid send_modify_ticket_status_response(const int client_fd, cJSON *request_root)
{
    if (!request_root)
    {
        return RVoid_err("Invalid argument: request_root is NULL");
    }

    RVoid result = handle_modify_ticket_status_request(request_root);

    return send_status_only_response(client_fd, result, "Ticket status modified successfully");
}

/**
 * {
 *      "status": JSON_STATUS_SUCCESS,
 *      "message": "Ticket priority modified successfully"
 * }
 *
 * {
 *      "status": JSON_STATUS_ERROR,
 *      "message": ""
 * }
 */
RVoid send_modify_ticket_priority_response(const int client_fd, cJSON *request_root)
{
    if (!request_root)
    {
        return RVoid_err("Invalid argument: request_root is NULL");
    }

    RVoid result = handle_modify_ticket_priority_request(request_root);

    return send_status_only_response(client_fd, result, "Ticket priority modified successfully");
}
