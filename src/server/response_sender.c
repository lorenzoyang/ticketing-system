#include "response_sender.h"
#include "request_handler.h"
#include "protocol.h"
#include "cJSON.h"

/**
 * {
 *     "status": JSON_STATUS_SUCCESS,
 *     "message": "Login successful"
 * }
 *
 * {
 *     "status": JSON_STATUS_ERROR,
 *     "message": "Login failed"
 * }
 */
RVoid send_login_response(const int client_fd, const UserArray *users)
{
    RVoid result = handle_login_request(client_fd, users);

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
        cJSON_AddStringToObject(response_root, "message", "Login successful");
    }

    char *response_json = cJSON_Print(response_root);
    cJSON_Delete(response_root);
    if (!response_json)
        return RVoid_err("Failed to serialize response JSON");

    RVoid send_result = send_with_size_prefix(client_fd, response_json);
    cJSON_free(response_json);
    return send_result;
}