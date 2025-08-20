#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "request_handler.h"
#include "protocol.h"
#include "cJSON.h"

RVoid handle_login_response(const int client_fd)
{
    RCharPtr result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(result))
        return RVoid_err(result.err_msg);

    CharPtr response = result.value;

    // Debug
    printf("Received login response: %s\n", response);

    cJSON *root = cJSON_Parse(response);
    free(response);
    if (!root)
        return RVoid_err("Failed to parse response JSON");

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

    if (strcmp(jstatus->valuestring, "success") == 0)
    {
        cJSON_Delete(root);
        return RVoid_ok();
    }

    RVoid err = RVoid_err(jmessage->valuestring);
    cJSON_Delete(root);
    return err;
}