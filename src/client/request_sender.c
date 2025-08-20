#include <arpa/inet.h>
#include <string.h>

#include "request_sender.h"
#include "cJSON.h"
#include "protocol.h"

/**
 * {
 *      "command": "login",
 *      "data": {
 *          "username": "<username>",
 *          "password": "<password>"
 *      }
 * }
 */
RVoid send_login_request(const int client_fd, const User *user)
{
    cJSON *request_root = cJSON_CreateObject();
    cJSON_AddStringToObject(request_root, "command", "login");

    cJSON *data = cJSON_CreateObject();
    cJSON_AddStringToObject(data, "username", user->username);
    cJSON_AddStringToObject(data, "password", user->password);

    cJSON_AddItemToObject(request_root, "data", data);
    char *request_json = cJSON_Print(request_root);
    cJSON_Delete(request_root);

    RVoid send_result = send_with_size_prefix(client_fd, request_json);
    cJSON_free(request_json);

    return send_result;
}