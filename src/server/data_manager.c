#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_manager.h"
#include "cJSON.h"

RVoid save_user_array_to_file(const UserArray *users, const char *filename)
{
    if (!users || !filename)
        return RVoid_err("Invalid arguments: users or filename is NULL");

    cJSON *root = cJSON_CreateArray();
    if (!root)
        return RVoid_err("Failed to create JSON array");

    size_t n = user_array_size(users);
    for (size_t i = 0; i < n; ++i)
    {
        RUserPtr r = user_array_get(users, i);
        if (RUserPtr_is_err(r))
        {
            cJSON_Delete(root);
            return RVoid_err(r.err_msg);
        }

        User *u = r.value;

        cJSON *obj = cJSON_CreateObject();
        if (!obj)
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to create JSON object");
        }

        if (!cJSON_AddStringToObject(obj, "username", u->username))
            return RVoid_err("Failed to add username to JSON object");
        if (!cJSON_AddStringToObject(obj, "password", u->password))
            return RVoid_err("Failed to add password to JSON object");
        if (!cJSON_AddNumberToObject(obj, "type", (int)u->type))
            return RVoid_err("Failed to add type to JSON object");

        cJSON_AddItemToArray(root, obj);
    }

    char *json = cJSON_Print(root);
    cJSON_Delete(root);
    if (!json)
        return RVoid_err("Failed to convert JSON to string");

    FILE *f = fopen(filename, "wb");
    if (!f)
    {
        cJSON_free(json);
        return RVoid_err("Failed to open file for writing");
    }
    if (!fputs(json, f))
    {
        fclose(f);
        cJSON_free(json);
        return RVoid_err("Failed to write JSON to file");
    }

    fclose(f);
    cJSON_free(json);
    return RVoid_ok();
}

RUserArrayPtr load_user_array_from_file(const char *filename)
{
    if (!filename)
        return RUserArrayPtr_err("Invalid argument: filename is NULL");

    FILE *f = fopen(filename, "rb");
    if (!f)
        return RUserArrayPtr_err("Failed to open file for reading");

    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    rewind(f);

    if (file_size <= 0)
    {
        fclose(f);
        return RUserArrayPtr_err("File is empty or invalid");
    }

    char *buffer = malloc((size_t)file_size + 1);
    if (!buffer)
    {
        fclose(f);
        return RUserArrayPtr_err("Failed to allocate memory for file buffer");
    }

    size_t read_size = fread(buffer, 1, (size_t)file_size, f);
    fclose(f);

    if (read_size != (size_t)file_size)
    {
        free(buffer);
        return RUserArrayPtr_err("Failed to read file completely");
    }
    buffer[read_size] = '\0';

    cJSON *root = cJSON_Parse(buffer);
    free(buffer);
    if (!root)
        return RUserArrayPtr_err("Failed to parse JSON");

    if (!cJSON_IsArray(root))
    {
        cJSON_Delete(root);
        return RUserArrayPtr_err("JSON root is not an array");
    }

    RUserArrayPtr result_arr = user_array_create();
    if (RUserArrayPtr_is_err(result_arr))
    {
        cJSON_Delete(root);
        return result_arr;
    }

    UserArray *arr = result_arr.value;

    int count = cJSON_GetArraySize(root);
    for (int i = 0; i < count; ++i)
    {
        cJSON *item = cJSON_GetArrayItem(root, i);
        if (!item || !cJSON_IsObject(item))
        {
            user_array_destroy(arr);
            cJSON_Delete(root);
            return RUserArrayPtr_err("Invalid JSON object for User");
        }

        cJSON *jusername = cJSON_GetObjectItem(item, "username");
        cJSON *jpassword = cJSON_GetObjectItem(item, "password");
        cJSON *jtype = cJSON_GetObjectItem(item, "type");

        if (!jusername || !cJSON_IsString(jusername) || !jpassword || !cJSON_IsString(jpassword) || !jtype || !cJSON_IsNumber(jtype))
        {
            user_array_destroy(arr);
            cJSON_Delete(root);
            return RUserArrayPtr_err("Malformed user object");
        }

        User u;
        memset(&u, 0, sizeof(u));
        snprintf(u.username, MAX_USERNAME_LENGTH, "%s", cJSON_GetStringValue(jusername));
        snprintf(u.password, MAX_PASSWORD_LENGTH, "%s", cJSON_GetStringValue(jpassword));
        u.type = (UserType)(int)cJSON_GetNumberValue(jtype);

        RVoid result_push = user_array_push(arr, &u);
        if (RVoid_is_err(result_push))
        {
            user_array_destroy(arr);
            cJSON_Delete(root);
            return RUserArrayPtr_err(result_push.err_msg);
        }
    }

    cJSON_Delete(root);
    return RUserArrayPtr_ok(arr);
}

RVoid save_ticket_list_to_file(const TicketList *list, const char *filename)
{
    if (!list || !filename)
        return RVoid_err("Invalid arguments: list or filename is NULL");

    cJSON *root = cJSON_CreateArray();
    if (!root)
        return RVoid_err("Failed to create JSON array");

    TicketNode *current = list->head;
    while (current)
    {
        const Ticket *t = &current->ticket;
        cJSON *obj = cJSON_CreateObject();
        if (!obj)
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to create JSON object");
        }

        if (!cJSON_AddNumberToObject(obj, "id", t->id))
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to add id to JSON object");
        }
        if (!cJSON_AddStringToObject(obj, "title", t->title))
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to add title to JSON object");
        }
        if (!cJSON_AddStringToObject(obj, "description", t->description))
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to add description to JSON object");
        }
        if (!cJSON_AddNumberToObject(obj, "creation_date", (double)t->creation_date))
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to add creation_date to JSON object");
        }
        if (!cJSON_AddNumberToObject(obj, "priority", (int)t->priority))
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to add priority to JSON object");
        }
        if (!cJSON_AddNumberToObject(obj, "status", (int)t->status))
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to add status to JSON object");
        }
        if (!cJSON_AddStringToObject(obj, "assigned_agent_username", t->assigned_agent_username))
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to add assigned_agent_username to JSON object");
        }
        if (!cJSON_AddStringToObject(obj, "creator_username", t->creator_username))
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to add creator_username to JSON object");
        }

        cJSON_AddItemToArray(root, obj);
        current = current->next;
    }

    char *json = cJSON_Print(root);
    cJSON_Delete(root);
    if (!json)
        return RVoid_err("Failed to convert JSON to string");

    FILE *f = fopen(filename, "wb");
    if (!f)
    {
        cJSON_free(json);
        return RVoid_err("Failed to open file for writing");
    }
    if (!fputs(json, f))
    {
        fclose(f);
        cJSON_free(json);
        return RVoid_err("Failed to write JSON to file");
    }

    fclose(f);
    cJSON_free(json);
    return RVoid_ok();
}

RTicketListPtr load_ticket_list_from_file(const char *filename, PrioritySortOrder sort_order)
{
    if (!filename)
        return RTicketListPtr_err("Invalid argument: filename is NULL");

    FILE *f = fopen(filename, "rb");
    if (!f)
        return RTicketListPtr_err("Failed to open file for reading");

    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    rewind(f);

    if (file_size < 0)
    {
        fclose(f);
        return RTicketListPtr_err("Failed to get file size");
    }

    if (file_size == 0)
    {
        fclose(f);
        RTicketListPtr result = ticket_list_create(sort_order);
        return result;
    }

    char *buffer = malloc((size_t)file_size + 1);
    if (!buffer)
    {
        fclose(f);
        return RTicketListPtr_err("Failed to allocate memory for file buffer");
    }

    size_t read_size = fread(buffer, 1, (size_t)file_size, f);
    fclose(f);

    if (read_size != (size_t)file_size)
    {
        free(buffer);
        return RTicketListPtr_err("Failed to read file completely");
    }
    buffer[read_size] = '\0';

    cJSON *root = cJSON_Parse(buffer);
    free(buffer);
    if (!root)
        return RTicketListPtr_err("Failed to parse JSON");

    if (!cJSON_IsArray(root))
    {
        cJSON_Delete(root);
        return RTicketListPtr_err("JSON root is not an array");
    }

    RTicketListPtr result_list = ticket_list_create(sort_order);
    if (RTicketListPtr_is_err(result_list))
    {
        cJSON_Delete(root);
        return result_list;
    }
    TicketList *list = result_list.value;

    int count = cJSON_GetArraySize(root);
    int max_id = 0;
    for (int i = 0; i < count; ++i)
    {
        cJSON *item = cJSON_GetArrayItem(root, i);
        if (!item || !cJSON_IsObject(item))
        {
            ticket_list_destroy(list);
            cJSON_Delete(root);
            return RTicketListPtr_err("Invalid JSON object for Ticket");
        }

        cJSON *jid = cJSON_GetObjectItem(item, "id");
        cJSON *jtitle = cJSON_GetObjectItem(item, "title");
        cJSON *jdesc = cJSON_GetObjectItem(item, "description");
        cJSON *jcreation = cJSON_GetObjectItem(item, "creation_date");
        cJSON *jpriority = cJSON_GetObjectItem(item, "priority");
        cJSON *jstatus = cJSON_GetObjectItem(item, "status");
        cJSON *jassigned = cJSON_GetObjectItem(item, "assigned_agent_username");
        cJSON *jcreator = cJSON_GetObjectItem(item, "creator_username");

        if (!jid || !cJSON_IsNumber(jid) ||
            !jtitle || !cJSON_IsString(jtitle) ||
            !jdesc || !cJSON_IsString(jdesc) ||
            !jcreation || !cJSON_IsNumber(jcreation) ||
            !jpriority || !cJSON_IsNumber(jpriority) ||
            !jstatus || !cJSON_IsNumber(jstatus) ||
            !jassigned || !cJSON_IsString(jassigned) ||
            !jcreator || !cJSON_IsString(jcreator))
        {
            ticket_list_destroy(list);
            cJSON_Delete(root);
            return RTicketListPtr_err("Malformed ticket object");
        }

        Ticket t;
        memset(&t, 0, sizeof(t));
        t.id = (int)cJSON_GetNumberValue(jid);
        if (t.id > max_id)
            max_id = t.id;
        snprintf(t.title, MAX_TITLE_LENGTH, "%s", cJSON_GetStringValue(jtitle));
        snprintf(t.description, MAX_DESCRIPTION_LENGTH, "%s", cJSON_GetStringValue(jdesc));
        t.creation_date = (time_t)(long)cJSON_GetNumberValue(jcreation);
        t.priority = (TicketPriority)(int)cJSON_GetNumberValue(jpriority);
        t.status = (TicketStatus)(int)cJSON_GetNumberValue(jstatus);
        snprintf(t.assigned_agent_username, MAX_USERNAME_LENGTH, "%s", cJSON_GetStringValue(jassigned));
        snprintf(t.creator_username, MAX_USERNAME_LENGTH, "%s", cJSON_GetStringValue(jcreator));

        RVoid r = ticket_list_insert(list, &t);
        if (RVoid_is_err(r))
        {
            ticket_list_destroy(list);
            cJSON_Delete(root);
            return RTicketListPtr_err(r.err_msg);
        }
    }

    // imposta l'ID del prossimo ticket a max_id + 1 per evitare collisioni
    if (max_id > 0)
    {
        ticket_set_next_id(max_id + 1);
    }

    cJSON_Delete(root);
    return RTicketListPtr_ok(list);
}