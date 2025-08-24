#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "request_handler.h"
#include "cJSON.h"
#include "protocol.h"
#include "data_operator.h"
#include "data_manager.h"

RUserPtr handle_login_request(cJSON *request_root, const UserArray *users)
{
    cJSON *jcommand = cJSON_GetObjectItemCaseSensitive(request_root, "command");
    if (!jcommand || !cJSON_IsString(jcommand))
    {
        cJSON_Delete(request_root);
        return RUserPtr_err("Malformed request: missing command");
    }

    cJSON *jdata = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!jdata || !cJSON_IsObject(jdata))
    {
        cJSON_Delete(request_root);
        return RUserPtr_err("Malformed login request: missing data");
    }

    cJSON *jusername = cJSON_GetObjectItemCaseSensitive(jdata, USERNAME_FIELD);
    cJSON *jpassword = cJSON_GetObjectItemCaseSensitive(jdata, PASSWORD_FIELD);
    if (!jusername || !cJSON_IsString(jusername) || !jpassword || !cJSON_IsString(jpassword))
    {
        cJSON_Delete(request_root);
        return RUserPtr_err("Malformed login data");
    }

    const char *username = cJSON_GetStringValue(jusername);
    const char *password = cJSON_GetStringValue(jpassword);
    User *user = user_array_find_by_username(users, username);
    if (!user)
    {
        cJSON_Delete(request_root);
        return RUserPtr_err("User does not exist");
    }
    if (strcmp(user->password, password) != 0)
    {
        cJSON_Delete(request_root);
        return RUserPtr_err("Invalid password");
    }
    cJSON_Delete(request_root);

    return RUserPtr_ok(user);
}

RVoid handle_create_ticket_request(cJSON *request_root)
{
    cJSON *jcommand = cJSON_GetObjectItemCaseSensitive(request_root, "command");
    if (!jcommand || !cJSON_IsString(jcommand))
    {
        cJSON_Delete(request_root);
        return RVoid_err("Malformed request: missing command");
    }

    cJSON *jdata = cJSON_GetObjectItemCaseSensitive(request_root, "data");
    if (!jdata || !cJSON_IsObject(jdata))
    {
        cJSON_Delete(request_root);
        return RVoid_err("Malformed login request: missing data");
    }

    cJSON *jtitle = cJSON_GetObjectItemCaseSensitive(jdata, TITLE_FIELD);
    cJSON *jdesc = cJSON_GetObjectItemCaseSensitive(jdata, DESCRIPTION_FIELD);
    cJSON *jpriority = cJSON_GetObjectItemCaseSensitive(jdata, PRIORITY_FIELD);
    cJSON *jcreator = cJSON_GetObjectItemCaseSensitive(jdata, CREATOR_FIELD);
    if (!jtitle || !cJSON_IsString(jtitle) ||
        !jdesc || !cJSON_IsString(jdesc) ||
        !jpriority || !cJSON_IsNumber(jpriority) ||
        !jcreator || !cJSON_IsString(jcreator))
    {
        cJSON_Delete(request_root);
        return RVoid_err("Malformed create ticket data");
    }

    AddTicketContext add_ticket_context = {
        .title = jtitle->valuestring,
        .description = jdesc->valuestring,
        .priority = jpriority->valueint,
        .creator = jcreator->valuestring};

    return execute_ticket_list_operation(
        TICKETS_JSON,
        false,
        DEFAULT_PRIORITY_SORT_ORDER,
        add_ticket_operation,
        (const void *)&add_ticket_context);
}
