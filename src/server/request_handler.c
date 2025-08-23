#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "request_handler.h"
#include "cJSON.h"
#include "protocol.h"
#include "data_manager.h"

RVoid handle_login_request(const int client_fd, const UserArray *users)
{
    RCharPtr result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(result))
        return RVoid_err(result.err_msg);
    CharPtr request = result.value;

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

    if (strcmp(jcommand->valuestring, LOGIN_COMMAND) == 0)
    {
        cJSON *jdata = cJSON_GetObjectItemCaseSensitive(request_root, "data");
        if (!jdata || !cJSON_IsObject(jdata))
        {
            cJSON_Delete(request_root);
            return RVoid_err("Malformed login request: missing data");
        }

        cJSON *jusername = cJSON_GetObjectItemCaseSensitive(jdata, USERNAME_FIELD);
        cJSON *jpassword = cJSON_GetObjectItemCaseSensitive(jdata, PASSWORD_FIELD);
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

RVoid handle_create_ticket_request(const int client_fd)
{
    // 1. 上锁
    // 2. 从文件中加载TicketList
    // 3. 操作：
    RCharPtr result = recv_with_size_prefix(client_fd);
    if (RCharPtr_is_err(result))
        return RVoid_err(result.err_msg);
    CharPtr request = result.value;

    cJSON *request_root = cJSON_Parse(request);
    free(request);
    if (!request_root)
        return RVoid_err("Failed to parse create ticket request JSON");

    cJSON *jcommand = cJSON_GetObjectItemCaseSensitive(request_root, "command");
    if (!jcommand || !cJSON_IsString(jcommand))
    {
        cJSON_Delete(request_root);
        return RVoid_err("Malformed request: missing command");
    }

    if (strcmp(jcommand->valuestring, CREATE_TICKET_COMMAND) == 0)
    {
        cJSON *jdata = cJSON_GetObjectItemCaseSensitive(request_root, "data");
        if (!jdata || !cJSON_IsObject(jdata))
        {
            cJSON_Delete(request_root);
            return RVoid_err("Malformed login request: missing data");
        }

        cJSON *jtitle = cJSON_GetObjectItemCaseSensitive(jdata, TITLE_FIELD);
        cJSON *jdesc = cJSON_GetObjectItemCaseSensitive(jdata, DESCRIPTION_FIELD);
        cJSON *jpriority = cJSON_GetObjectItemCaseSensitive(jdata, PRIORITY_FIELD);
        cJSON *jstatus = cJSON_GetObjectItemCaseSensitive(jdata, STATUS_FIELD);
        cJSON *jcreator = cJSON_GetObjectItemCaseSensitive(jdata, CREATOR_FIELD);
        if (!jtitle || !cJSON_IsString(jtitle) ||
            !jdesc || !cJSON_IsString(jdesc) ||
            !jpriority || !cJSON_IsNumber(jpriority) ||
            !jstatus || !cJSON_IsNumber(jstatus) ||
            !jcreator || !cJSON_IsString(jcreator))
        {
            cJSON_Delete(request_root);
            return RVoid_err("Malformed create ticket data");
        }

        CreateTicketContext create_ticket_context = {
            .title = jtitle->valuestring,
            .description = jdesc->valuestring,
            .priority = jpriority->valueint,
            .status = jstatus->valueint,
            .creator = jcreator->valuestring};
    }
    else
    {
        return RVoid_err("Unknown command: create ticket command expected");
    }

    // 4. 将TicketList重新写入文件
    // 5. 解锁
}