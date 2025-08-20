#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "request_handler.h"
#include "cJSON.h"
#include "protocol.h"

RVoid handle_login_response(const int client_fd, const UserArray *users)
{
    RCharPtr result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(result))
        return RVoid_err(result.err_msg);
    CharPtr request = result.value;

    // debug
    printf("Received login request: %s\n", request);

    cJSON *request_root = cJSON_Parse(request);
    free(request);
    if (!request_root)
        return RVoid_err("Failed to parse login request JSON");

    cJSON *jcommand = cJSON_GetObjectItemCaseSensitive(request_root, "command");
    if (!jcommand || !cJSON_IsString(jcommand))
    {
        cJSON_Delete(request_root);
        return RVoid_err("Malformed request: missing command");
    }

    if (strcmp(jcommand->valuestring, "login") == 0)
    {
        cJSON *jdata = cJSON_GetObjectItemCaseSensitive(request_root, "data");
        if (!jdata || !cJSON_IsObject(jdata))
        {
            cJSON_Delete(request_root);
            return RVoid_err("Malformed login request: missing data");
        }

        cJSON *jusername = cJSON_GetObjectItemCaseSensitive(jdata, "username");
        cJSON *jpassword = cJSON_GetObjectItemCaseSensitive(jdata, "password");
        if (!jusername || !cJSON_IsString(jusername) || !jpassword || !cJSON_IsString(jpassword))
        {
            cJSON_Delete(request_root);
            return RVoid_err("Malformed login data");
        }

        const char *username = jusername->valuestring;
        const char *password = jpassword->valuestring;
        User *user = user_array_find_by_username(users, username);
        if (!user)
        {
            cJSON_Delete(request_root);
            return RVoid_err("User does not exist");
        }
        if (strcmp(user->password, password) != 0)
        {
            cJSON_Delete(request_root);
            return RVoid_err("Invalid password");
        }
        cJSON_Delete(request_root);

        return RVoid_ok();
    }
    else
    {
        return RVoid_err("Unknown command: login command expected");
    }
}