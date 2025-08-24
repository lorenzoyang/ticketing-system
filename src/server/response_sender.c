#include <stdlib.h>
#include <string.h>

#include "response_sender.h"
#include "request_handler.h"
#include "protocol.h"
#include "cJSON.h"

RVoid send_client_response(const int client_fd, const UserArray *users)
{
    RCharPtr request_result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(request_result))
        return RVoid_err(request_result.err_msg);

    char *request_json = request_result.value;

    cJSON *request_root = cJSON_Parse(request_json);
    free(request_json);
    if (!request_root)
        return RVoid_err("Failed to parse client request JSON");

    cJSON *jcommand = cJSON_GetObjectItemCaseSensitive(request_root, "command");
    if (!jcommand || !cJSON_IsString(jcommand))
    {
        cJSON_Delete(request_root);
        return RVoid_err("Malformed request: missing command");
    }

    if (strcmp(cJSON_GetStringValue(jcommand), LOGIN_COMMAND) == 0)
    {
        return send_login_response(client_fd, request_root, users);
    }
    if (strcmp(cJSON_GetStringValue(jcommand), CREATE_TICKET_COMMAND) == 0)
    {
        return send_create_ticket_response(client_fd, request_root);
    }
    // TODO
    // Implement response handling for invalid commands
    return RVoid_err("Unknown command");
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
    RUserPtr result = handle_login_request(request_root, users);

    cJSON *response_root = cJSON_CreateObject();
    if (!response_root)
        return RVoid_err("Failed to create response JSON");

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

        cJSON *data_obj = cJSON_CreateObject();
        if (!data_obj)
        {
            cJSON_Delete(response_root);
            return RVoid_err("Failed to create data object in response JSON");
        }

        cJSON_AddStringToObject(data_obj, USERNAME_FIELD, user->username);
        cJSON_AddStringToObject(data_obj, PASSWORD_FIELD, user->password);
        cJSON_AddNumberToObject(data_obj, USER_TYPE_FIELD, (int)user->type);
        cJSON_AddItemToObject(response_root, "data", data_obj);
    }

    char *response_json = cJSON_Print(response_root);
    cJSON_Delete(response_root);
    if (!response_json)
        return RVoid_err("Failed to serialize response JSON");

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
    RVoid result = handle_create_ticket_request(request_root);

    cJSON *response_root = cJSON_CreateObject();
    if (!response_root)
        return RVoid_err("Failed to create response JSON");

    if (RVoid_is_err(result))
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_ERROR);
        cJSON_AddStringToObject(response_root, "message", result.err_msg);
    }
    else
    {
        cJSON_AddStringToObject(response_root, "status", JSON_STATUS_SUCCESS);
        cJSON_AddStringToObject(response_root, "message", "Ticket created successfully");
    }

    char *response_json = cJSON_Print(response_root);
    cJSON_Delete(response_root);
    if (!response_json)
        return RVoid_err("Failed to serialize response JSON");

    RVoid send_result = send_with_size_prefix(client_fd, response_json);
    cJSON_free(response_json);
    return send_result;
}